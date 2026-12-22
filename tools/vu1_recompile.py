#!/usr/bin/env python3
"""Recompila os microprogramas VU1 embutidos no ELF para C++.

Uso: vu1_recompile.py ELF SAIDA.cpp

Cada bloco e gerado uma vez por estado de pipeline com que pode ser alcancado, entao
esperas, atraso das flags e latencia de Q/P sao resolvidos aqui e nao em tempo de execucao.
A saida contem dados do jogo (os microprogramas): nao deve entrar no repositorio.
"""
import struct
import sys

LAT = 4
MASK = 0x3FFF


class Unsupported(Exception):
    pass


def field(w, s, n):
    return (w >> s) & ((1 << n) - 1)


def sext(v, n):
    return v - (1 << n) if v >> (n - 1) & 1 else v


def lanes(dest):
    """Mascara VU (bit 3 = x) -> indices de componente."""
    return [c for c in range(4) if dest >> (3 - c) & 1]


def blend_imm(dest):
    return sum(1 << c for c in lanes(dest))


# --------------------------------------------------------------------------- decodificacao
BC = 'xyzw'
ARITH = {}
for _base, _name in ((0x00, 'add'), (0x04, 'sub'), (0x08, 'madd'), (0x0C, 'msub'), (0x18, 'mul')):
    for _i in range(4):
        ARITH[_base + _i] = (_name, _i)
ARITH.update({0x1C: ('mul', 'q'), 0x1E: ('mul', 'i'), 0x20: ('add', 'q'), 0x21: ('madd', 'q'),
              0x22: ('add', 'i'), 0x23: ('madd', 'i'), 0x24: ('sub', 'q'), 0x25: ('msub', 'q'),
              0x26: ('sub', 'i'), 0x27: ('msub', 'i'), 0x28: ('add', 'v'), 0x29: ('madd', 'v'),
              0x2A: ('mul', 'v'), 0x2C: ('sub', 'v'), 0x2D: ('msub', 'v')})
ITOF = {0x10: 0, 0x11: 4, 0x12: 12, 0x13: 15}
FTOI = {0x14: 0, 0x15: 4, 0x16: 12, 0x17: 15}


class Upper:
    def __init__(self, w):
        self.dest, self.ft, self.fs, self.fd = field(w, 21, 4), field(w, 16, 5), field(w, 11, 5), field(w, 6, 5)
        self.kind, self.op, self.src = None, None, None
        self.acc = False
        self.reads = []
        self.write = 0
        op = w & 0x3F
        if op < 0x3C:
            self.write = self.fd
            if op in ARITH:
                self.kind = 'fmac'
                self.op, self.src = ARITH[op]
            elif op == 0x2E:
                self.kind, self.op, self.src = 'fmac', 'opmsub', 'v'
            elif 0x10 <= op <= 0x13:
                self.kind, self.op, self.src = 'minmax', 'max', op & 3
            elif 0x14 <= op <= 0x17:
                self.kind, self.op, self.src = 'minmax', 'min', op & 3
            elif op in (0x1D, 0x1F):
                self.kind, self.op, self.src = 'minmax', 'max' if op == 0x1D else 'min', 'i'
            elif op in (0x2B, 0x2F):
                self.kind, self.op, self.src = 'minmax', 'max' if op == 0x2B else 'min', 'v'
            else:
                raise Unsupported('upper %02x' % op)
        else:
            sp = (w & 3) | ((w >> 4) & 0x7C)
            if sp in (0x2F, 0x30):
                self.kind = 'nop'
                return
            if sp in ARITH:
                self.kind, self.acc = 'fmac', True
                self.op, self.src = ARITH[sp]
            elif sp == 0x2E:
                self.kind, self.acc, self.op, self.src = 'fmac', True, 'opmula', 'v'
            elif sp in ITOF or sp in FTOI or sp == 0x1D:
                self.kind = 'conv'
                self.op = 'abs' if sp == 0x1D else ('itof' if sp in ITOF else 'ftoi')
                self.src = ITOF.get(sp, FTOI.get(sp))
                self.write = self.ft
            elif sp == 0x1F:
                self.kind = 'clip'
                self.reads = [(self.fs, 0xE), (self.ft, 0x1)]
                return
            else:
                raise Unsupported('upper special %02x' % sp)
        self.reads = [(self.fs, self.dest)]
        if self.kind in ('fmac', 'minmax'):
            if isinstance(self.src, int):
                self.reads.append((self.ft, 8 >> self.src))
            elif self.src == 'v':
                self.reads.append((self.ft, 0xE if self.op in ('opmsub', 'opmula') else self.dest))
        if self.dest == 0:
            self.write = 0


class Lower:
    """name, leituras/escritas e latencias; espelha VU1Interpreter::decodeLowerUsage."""

    def __init__(self, w, pc):
        self.w = w
        self.dest, self.ft, self.fs = field(w, 21, 4), field(w, 16, 5), field(w, 11, 5)
        self.it, self.is_, self.id = field(w, 16, 4), field(w, 11, 4), field(w, 6, 4)
        self.imm11 = sext(w & 0x7FF, 11)
        self.imm15 = (w & 0x7FF) | (w >> 10 & 0x7800)
        self.fsf, self.ftf = field(w, 21, 2), field(w, 23, 2)
        self.vf_reads, self.vf_write = [], 0
        self.vi_reads, self.vi_write, self.vi_lat = [], 0, 1
        self.delays = False
        self.branch = False
        self.target = (pc + 8 + self.imm11 * 8) & MASK
        self.name = self._decode()
        self.vi_reads = [r for r in self.vi_reads if r]
        if self.dest == 0 and self.vf_write:
            self.vf_write = 0

    def _decode(self):
        w = self.w
        if w in (0, 0x8000033C):
            return 'nop'
        op = w >> 25
        if op == 0x00:
            self.vi_reads, self.vf_write = [self.is_], self.ft
            return 'lq'
        if op == 0x01:
            self.vi_reads, self.vf_reads = [self.it], [(self.fs, self.dest)]
            return 'sq'
        if op == 0x04:
            self.vi_reads, self.vi_write, self.vi_lat = [self.is_], self.it, 4
            return 'ilw'
        if op == 0x05:
            self.vi_reads = [self.is_, self.it]
            return 'isw'
        if op in (0x08, 0x09):
            self.vi_reads, self.vi_write, self.delays = [self.is_], self.it, True
            return 'iaddiu' if op == 8 else 'isubiu'
        if op in (0x10, 0x12, 0x13):
            self.vi_write = 1
            return {0x10: 'fceq', 0x12: 'fcand', 0x13: 'fcor'}[op]
        if op == 0x11:
            return 'fcset'
        if op in (0x18, 0x1A, 0x1B):
            self.vi_reads, self.vi_write = [self.is_], self.it
            return {0x18: 'fmeq', 0x1A: 'fmand', 0x1B: 'fmor'}[op]
        if op == 0x1C:
            self.vi_write = self.it
            return 'fcget'
        if 0x20 <= op < 0x30:
            self.branch = True
            if op == 0x20:
                return 'b'
            if op == 0x21:
                self.vi_write = self.it
                return 'bal'
            if op == 0x24:
                self.vi_reads = [self.is_]
                return 'jr'
            if op in (0x28, 0x29):
                self.vi_reads = [self.is_, self.it]
                return 'ibeq' if op == 0x28 else 'ibne'
            if op in (0x2C, 0x2D, 0x2E, 0x2F):
                self.vi_reads = [self.is_]
                return {0x2C: 'ibltz', 0x2D: 'ibgtz', 0x2E: 'iblez', 0x2F: 'ibgez'}[op]
            raise Unsupported('branch %02x' % op)
        if op != 0x40:
            raise Unsupported('lower %02x' % op)
        fn = w & 0x3F
        if fn in (0x30, 0x31, 0x34, 0x35):
            self.vi_reads, self.vi_write, self.delays = [self.is_, self.it], self.id, True
            return {0x30: 'iadd', 0x31: 'isub', 0x34: 'iand', 0x35: 'ior'}[fn]
        if fn == 0x32:
            self.vi_reads, self.vi_write, self.delays = [self.is_], self.it, True
            return 'iaddi'
        if fn < 0x3C:
            raise Unsupported('lower direct %02x' % fn)
        sp = (w & 3) | ((w >> 4) & 0x7C)
        one_s, one_t = (self.fs, 8 >> self.fsf), (self.ft, 8 >> self.ftf)
        if sp in (0x30, 0x31):
            self.vf_reads, self.vf_write = [(self.fs, 0xF if sp == 0x31 else self.dest)], self.ft
            return 'move' if sp == 0x30 else 'mr32'
        if sp in (0x34, 0x36):
            self.vi_reads, self.vi_write, self.delays, self.vf_write = [self.is_], self.is_, True, self.ft
            return 'lqi' if sp == 0x34 else 'lqd'
        if sp in (0x35, 0x37):
            self.vi_reads, self.vi_write, self.delays = [self.it], self.it, True
            self.vf_reads = [(self.fs, self.dest)]
            return 'sqi' if sp == 0x35 else 'sqd'
        if sp in (0x38, 0x3A):
            self.vf_reads = [one_s, one_t]
            return 'div' if sp == 0x38 else 'rsqrt'
        if sp == 0x39:
            self.vf_reads = [one_t]
            return 'sqrt'
        if sp == 0x3B:
            return 'waitq'
        if sp == 0x3C:
            self.vf_reads, self.vi_write, self.delays = [one_s], self.it, True
            return 'mtir'
        if sp == 0x3D:
            self.vi_reads, self.vf_write = [self.is_], self.ft
            return 'mfir'
        if sp == 0x3E:
            self.vi_reads, self.vi_write, self.vi_lat = [self.is_], self.it, 4
            return 'ilwr'
        if sp == 0x3F:
            self.vi_reads = [self.is_, self.it]
            return 'iswr'
        if sp == 0x64:
            self.vf_write = self.ft
            return 'mfp'
        if sp in (0x68, 0x69):
            self.vi_write = self.it
            return 'xtop' if sp == 0x68 else 'xitop'
        if sp == 0x6C:
            self.vi_reads = [self.is_]
            return 'xgkick'
        if sp in (0x70, 0x72, 0x73):
            self.vf_reads = [(self.fs, 0xE)]
            return {0x70: 'esadd', 0x72: 'eleng', 0x73: 'erleng'}[sp]
        if sp in (0x78, 0x79, 0x7A):
            self.vf_reads = [one_s]
            return {0x78: 'esqrt', 0x79: 'ersqrt', 0x7A: 'ercpr'}[sp]
        if sp == 0x7B:
            return 'waitp'
        raise Unsupported('lower special %02x' % sp)


FDIV_LAT = {'div': 7, 'sqrt': 7, 'rsqrt': 13}
EFU_LAT = {'esadd': 11, 'eleng': 18, 'erleng': 24, 'esqrt': 12, 'ersqrt': 18, 'ercpr': 12}
CLIP_READERS = ('fceq', 'fcand', 'fcor', 'fcget')
MAC_READERS = ('fmeq', 'fmand', 'fmor')


class Pair:
    def __init__(self, lo, up, pc):
        self.pc, self.lo_word, self.up_word = pc, lo, up
        if up >> 27 & 3:
            raise Unsupported('bit D/T')
        self.ibit, self.ebit = bool(up >> 31), bool(up >> 30 & 1)
        self.u = Upper(up)
        self.l = Lower(0 if self.ibit else lo, pc)


class State:
    """Pipeline relativo ao ciclo em que o proximo par seria emitido."""

    def __init__(self):
        self.vf = {}        # (reg, comp) -> ciclos que faltam
        self.vi = {}        # reg -> ciclos que faltam
        self.flags = []     # (ciclos, 'mac'|'clip', slot)
        self.q = None       # ciclos ate Q ficar visivel
        self.p = []         # (ciclos, slot)
        self.efu = 0        # ciclos ate a EFU aceitar outra operacao
        self.tail = 0       # ciclos ate a ultima escrita que so conta para o fim do programa
        self.backup = 0     # VI cujo valor antigo o proximo desvio ainda le
        self.ending = False
        self.jump = None    # ('taken', alvo) | ('cond', alvo) | ('jr', pc)

    def key(self):
        return (tuple(sorted(self.vf.items())), tuple(sorted(self.vi.items())), tuple(self.flags), self.q,
                tuple(self.p), self.efu, self.tail, self.backup, self.ending, self.jump)

    def copy(self):
        o = State()
        o.vf, o.vi, o.flags, o.q, o.p = dict(self.vf), dict(self.vi), list(self.flags), self.q, list(self.p)
        o.efu, o.tail, o.backup, o.ending, o.jump = self.efu, self.tail, self.backup, self.ending, self.jump
        return o

    def commits(self, n):
        """Avanca n ciclos; devolve o C++ do que se tornou visivel, em ordem."""
        out = []
        due = [(t, '%s = %s%d;' % (k, k, s)) for t, k, s in self.flags if t <= n]
        if self.q is not None and self.q <= n:
            due.append((self.q, 'q = qn;'))
        due += [(t, 'p = p%d;' % s) for t, s in self.p if t <= n]
        for _, code in sorted(due, key=lambda e: e[0]):
            out.append(code)
        self.flags = [(t - n, k, s) for t, k, s in self.flags if t > n]
        self.q = None if self.q is None or self.q <= n else self.q - n
        self.p = [(t - n, s) for t, s in self.p if t > n]
        self.vf = {k: t - n for k, t in self.vf.items() if t > n}
        self.vi = {k: t - n for k, t in self.vi.items() if t > n}
        self.efu = max(0, self.efu - n)
        self.tail = max(0, self.tail - n)
        return out

    def longest(self):
        t = list(self.vf.values()) + list(self.vi.values()) + [f[0] for f in self.flags] + [e[0] for e in self.p]
        return max(t + [self.q or 0, self.efu, self.tail])

    def flush_cycles(self):
        t = list(self.vf.values()) + list(self.vi.values()) + [f[0] for f in self.flags] + [e[0] for e in self.p]
        return max(t + [self.q or 0, self.tail])

    def slot(self, kind):
        used = {s for _, k, s in self.flags if k == kind}
        return next(s for s in range(8) if s not in used)


class Program:
    def __init__(self, code, index):
        self.code, self.index = code, index
        self.count = len(code) // 8
        self.pairs, self.bad = {}, {}
        for i in range(self.count):
            lo, up = struct.unpack_from('<II', code, i * 8)
            try:
                self.pairs[i * 8] = Pair(lo, up, i * 8)
            except Unsupported as e:
                self.bad[i * 8] = str(e)
        self.find_entries()
        self.find_returns()
        self.find_mac_regions()

    # ---- estrutura
    def successors(self, pc):
        """Sucessores de fluxo por par, tratando o desvio no fim do delay slot."""
        prev = self.pairs.get(pc - 8)
        out = []
        if prev and prev.l.branch and not prev.ibit:
            n = prev.l.name
            if n in ('b', 'bal'):
                return [prev.l.target]
            if n == 'jr':
                return [None]
            out.append(prev.l.target)
        out.append(pc + 8)
        return out

    def find_entries(self):
        entries = {0}
        for pc, pair in self.pairs.items():
            after = pc + 16
            if pair.ebit:
                entries.add(after)
                slot = self.pairs.get(pc + 8)
                if pair.l.branch and pair.l.name != 'jr':
                    entries.add(pair.l.target)
                if slot is None:
                    entries.discard(after)
            elif pair.l.name in ('b', 'jr'):
                entries.add(after)  # so se chega aqui por MSCAL ou desvio
                if pair.l.name == 'b':
                    entries.add(pc)  # o jogo tambem entra por estes saltos (0x17f8, 0x2798)
        # Um desvio logo na entrada leria o valor antigo de um VI escrito no ultimo par do programa anterior.
        stale = {slot.l.vi_write for pc, pair in self.pairs.items() if pair.ebit
                 for slot in [self.pairs.get(pc + 8)] if slot and slot.l.delays}
        self.entries = sorted(
            e for e in entries
            if e in self.pairs and not (self.pairs[e].l.branch and stale & set(self.pairs[e].l.vi_reads)))

    def find_returns(self):
        """JR -> pares seguintes aos BAL cuja sub-rotina chega nele."""
        self.returns = {}
        small = {}  # VI -> constantes pequenas carregadas nele em algum ponto do programa
        for pair in self.pairs.values():
            if pair.l.name == 'iaddiu' and pair.l.is_ == 0 and 0 < pair.l.imm15 <= 16:
                small.setdefault(pair.l.it, set()).add(pair.l.imm15)
        for pc, pair in self.pairs.items():
            if pair.l.name != 'bal':
                continue
            seen, work, skips = set(), [pair.l.target], {0}
            while work:
                at = work.pop()
                if at in seen or at not in self.pairs:
                    continue
                seen.add(at)
                l = self.pairs[at].l
                if l.name == 'iadd' and l.id == l.is_ == pair.l.it:
                    skips |= small.get(l.it, set())  # a sub-rotina adianta o proprio retorno
                prev = self.pairs.get(at - 8)
                if prev and prev.ebit:
                    continue
                if prev and prev.l.name == 'bal' and at - 8 in seen:
                    work.append(at + 8)  # volta da chamada interna
                work += [s for s in self.successors(at) if s is not None]
            for at in seen:
                if self.pairs[at].l.name == 'jr':
                    self.returns.setdefault(at, set()).update(
                        pc + 16 + 8 * n for n in skips if pc + 16 + 8 * n in self.pairs)

    def find_mac_regions(self):
        """Pares a partir dos quais uma leitura de MAC ainda pode ocorrer por perto."""
        near = {pc for pc, p in self.pairs.items() if p.l.name in MAC_READERS}
        self.mac_near = set(near)
        preds = {}
        for pc in self.pairs:
            for s in self.successors(pc):
                preds.setdefault(s, []).append(pc)
        frontier = near
        for _ in range(48):
            frontier = {p for s in frontier for p in preds.get(s, [])} - self.mac_near
            self.mac_near |= frontier

    # ---- exploracao
    def leaders(self):
        lead = set(self.entries)
        for pc, pair in self.pairs.items():
            if pair.l.branch:
                lead.add(pc + 16)
                if pair.l.name != 'jr':
                    lead.add(pair.l.target)
        for s in self.returns.values():
            lead |= s
        return lead


class Emitter:
    def __init__(self, prog):
        self.p = prog
        self.blocks = {}   # (pc, waited, key) -> id
        self.order = []
        self.lead = prog.leaders()
        self.clean_in = {}
        self.body = {}
        self.stats = {'pairs': 0}

    def block(self, pc, waited, state):
        k = (pc, waited, state.key())
        if k not in self.blocks:
            self.blocks[k] = len(self.order)
            self.order.append((pc, waited, state.copy()))
        return self.blocks[k]

    def canonical(self, pc, st):
        """Descarta estado que nenhuma instrucao seguinte consegue observar."""
        nxt = self.p.pairs.get(pc)
        if st.backup and not (nxt and nxt.l.branch and st.backup in nxt.l.vi_reads):
            st.backup = 0
        if pc not in self.p.mac_near:
            st.flags = [f for f in st.flags if f[1] != 'mac']
        return st

    def run(self):
        entry = {pc: self.block(pc, False, State()) for pc in self.p.entries}
        for b in entry.values():
            self.clean_in[b] = frozenset()
        # 1a passada: descobre blocos e propaga quais lanes nunca sao Inf/NaN.
        work = list(entry.values())
        while work:
            b = work.pop()
            _, succs, clean = self.emit(b)
            for s in succs:
                old = self.clean_in.get(s)
                new = clean if old is None else old & clean
                if new != old:
                    self.clean_in[s] = new
                    work.append(s)
        for b in range(len(self.order)):
            if b in self.clean_in:
                code, _, _ = self.emit(b)
                self.body[b] = code
        return entry

    @staticmethod
    def drained(st):
        """Resultados pendentes ficam visiveis ja na entrega ao interpretador."""
        s = st.copy()
        return s.commits(s.flush_cycles())

    # ---- um bloco
    def emit(self, b):
        pc, waited, st = self.order[b]
        st = st.copy()
        clean = set(self.clean_in.get(b, frozenset()))
        out, succs = [], []
        cyc = 0  # ciclos desde o inicio do bloco
        first = True

        def goto(target, state):
            t = self.block(target, False, self.canonical(target, state.copy()))
            succs.append(t)
            return 'goto B%d;' % t

        while True:
            pair = self.p.pairs.get(pc)
            if pair is None:
                out += self.drained(st)
                out.append('cy += %d; x_pc = 0x%x; goto bail;' % (cyc, pc))
                break
            if not first and pc in self.lead and st.jump is None and not st.ending:
                out.append('cy += %d; %s' % (cyc, goto(pc, st)))
                break
            u, l = pair.u, pair.l
            # Esperas
            wait = 0
            for reg, d in u.reads + l.vf_reads:
                for c in lanes(d):
                    wait = max(wait, st.vf.get((reg, c), 0))
            for r in l.vi_reads:
                wait = max(wait, st.vi.get(r, 0))
            if l.name in FDIV_LAT or l.name == 'waitq':
                wait = max(wait, st.q or 0)
            if l.name in EFU_LAT:
                wait = max(wait, st.efu)
            if l.name == 'waitp':
                wait = max([wait] + [t for t, _ in st.p])
            if not (waited and first):
                out += st.commits(wait)
                cyc += wait
                if l.name == 'xgkick':
                    # A espera pelo PATH1 so e conhecida em execucao: um sucessor por duracao distinta.
                    longest = st.longest()
                    out.append('cy += %d; cy += k.wait(cy);' % cyc if longest == 0 else
                               'cy += %d; { const uint32_t d = k.wait(cy); cy += d; switch (d) {' % cyc)
                    if longest:
                        for d in range(longest):
                            s2 = st.copy()
                            c2 = s2.commits(d)
                            t = self.block(pc, True, s2)
                            succs.append(t)
                            out.append('case %d: %s goto B%d;' % (d, ' '.join(c2), t))
                    s2 = st.copy()
                    c2 = s2.commits(longest)
                    t = self.block(pc, True, s2)
                    succs.append(t)
                    out.append(('default: %s goto B%d; } }' if longest else '%s goto B%d;') % (' '.join(c2), t))
                    break
            first = False
            self.stats['pairs'] += 1
            self.pair_code(pair, st, clean, out, cyc)

            # Controle
            jump, ending = st.jump, st.ending
            st.jump = None
            if l.branch:
                if jump is not None:
                    raise Unsupported('desvio em delay slot em %x' % pc)
                if ending:
                    raise Unsupported('desvio no delay slot do bit E em %x' % pc)
                if l.name in ('b', 'bal'):
                    st.jump = ('taken', l.target)
                elif l.name == 'jr':
                    st.jump = ('jr', pc)
                else:
                    st.jump = ('cond', l.target)
            if pair.ebit and not ending:
                st.ending = True
            out += st.commits(1)
            cyc += 1

            if ending:
                nxt = '0x%x' % ((pc + 8) & MASK)
                if jump and jump[0] == 'taken':
                    nxt = '0x%x' % jump[1]
                elif jump and jump[0] == 'cond':
                    nxt = 'tk ? 0x%xu : %su' % (jump[1], nxt)
                elif jump:
                    nxt = 'jt'
                n = st.flush_cycles()
                out += st.commits(n)
                out.append('cy += %d; x_pc = %s; goto done;' % (cyc + n, nxt))
                break
            if jump is not None:
                out.append('cy += %d;' % cyc)
                if jump[0] == 'jr':
                    out.append('switch (jt) {')
                    for r in sorted(self.p.returns.get(jump[1], ())):
                        out.append('case 0x%x: %s' % (r, goto(r, st)))
                    out.append('default: %s x_pc = jt; goto bail; }' % ' '.join(self.drained(st)))
                    break
                back = jump[1] <= pc
                hop = goto(jump[1], st)
                if back:
                    hop = 'if (cy >= limit) [[unlikely]] { %s x_pc = 0x%x; goto bail; } %s' % (' '.join(self.drained(st)), jump[1], hop)
                if jump[0] == 'taken':
                    out.append(hop)
                else:
                    out.append('if (tk) { %s }' % hop)
                    out.append(goto(pc + 8, st))
                break
            pc = (pc + 8) & MASK
        return out, succs, frozenset(clean)

    # ---- instrucoes
    @staticmethod
    def operand(reg, need, clean):
        """Valor de VF com Inf/NaN limitados a +-FLT_MAX, se puderem ocorrer nas lanes usadas."""
        if reg == 0 or all((reg, c) in clean for c in need):
            return 'v%d' % reg
        return 'finite(v%d)' % reg

    def source(self, u, clean):
        s = u.src
        if s == 'q':
            return '_mm_set1_ps(q)'
        if s == 'i':
            return '_mm_set1_ps(i)'
        if s == 'v':
            return self.operand(u.ft, range(3) if u.op in ('opmsub', 'opmula') else lanes(u.dest), clean)
        return 'splat<%d>(%s)' % (s, self.operand(u.ft, [s], clean))

    def pair_code(self, pair, st, clean, out, cyc):
        u, l = pair.u, pair.l
        pc = pair.pc
        out.append('// %04x' % pc)
        assign, upper_clean = [], None
        writes_flags = False
        if u.kind == 'fmac':
            a = self.operand(u.fs, range(3) if u.op in ('opmsub', 'opmula') else lanes(u.dest), clean)
            bsrc = self.source(u, clean)
            need_acc = u.op in ('madd', 'msub', 'opmsub')
            acc = 'acc'
            if need_acc and not all(('acc', c) in clean for c in lanes(u.dest)):
                acc = 'finite(acc)'
            if u.dest:
                call = '%s(%s%s, %s)' % (u.op, acc + ', ' if need_acc else '', a, bsrc)
                want_mac = pc in self.p.mac_near
                if want_mac:
                    s = st.slot('mac')
                    out.append('mac%d = mac_%s<%d>(%s%s, %s);' % (s, u.op, u.dest, acc + ', ' if need_acc else '', a, bsrc))
                    st.flags.append((LAT, 'mac', s))
                st.tail = LAT  # as flags contam mesmo quando ninguem as le
                if u.acc or u.write:
                    out.append('const __m128 u%d = %s;' % (cyc, call))
                    dst = 'acc' if u.acc else 'v%d' % u.write
                    assign.append(self.blend(dst, 'u%d' % cyc, u.dest))
                    upper_clean = (('acc' if u.acc else u.write), lanes(u.dest), True)
        elif u.kind == 'minmax':
            if u.write:
                a = self.operand(u.fs, lanes(u.dest), clean)
                out.append('const __m128 u%d = _mm_%s_ps(%s, %s);' % (cyc, u.op, a, self.source(u, clean)))
                assign.append(self.blend('v%d' % u.write, 'u%d' % cyc, u.dest))
                upper_clean = (u.write, lanes(u.dest), True)
        elif u.kind == 'conv':
            if u.write:
                if u.op == 'itof':
                    e = 'itof<%d>(v%d)' % (u.src, u.fs)
                elif u.op == 'ftoi':
                    e = 'ftoi<%d>(%s)' % (u.src, self.operand(u.fs, lanes(u.dest), clean))
                else:
                    e = '_mm_mul_ps(_mm_set1_ps(1.0f), _mm_andnot_ps(_mm_set1_ps(-0.0f), %s))' % self.operand(u.fs, lanes(u.dest), clean)
                out.append('const __m128 u%d = %s;' % (cyc, e))
                assign.append(self.blend('v%d' % u.write, 'u%d' % cyc, u.dest))
                upper_clean = (u.write, lanes(u.dest), u.op != 'ftoi')
        elif u.kind == 'clip':
            s = st.slot('clip')
            out.append('wc = ((wc << 6) | clipFlags(v%d, v%d)) & 0xFFFFFFu; clip%d = wc;' % (u.fs, u.ft, s))
            st.flags.append((LAT, 'clip', s))

        self.lower_code(pair, st, clean, out, cyc)

        out += assign
        if upper_clean:
            reg, cs, ok = upper_clean
            for c in cs:
                (clean.add if ok else clean.discard)((reg, c))
        if u.write:
            for c in lanes(u.dest):
                st.vf[(u.write, c)] = LAT
        if pair.ibit:
            f = struct.unpack('<f', struct.pack('<I', pair.lo_word))[0]
            out.append('i = finite1(std::bit_cast<float>(0x%08xu)); // %g' % (pair.lo_word, f))

    @staticmethod
    def blend(dst, value, dest):
        if dest == 0xF:
            return '%s = %s;' % (dst, value)
        return '%s = _mm_blend_ps(%s, %s, %d);' % (dst, dst, value, blend_imm(dest))

    def lower_code(self, pair, st, clean, out, cyc):
        l, u = pair.l, pair.u
        n = l.name
        backup, st.backup = st.backup, 0

        def vi(r):
            return 'i%d' % r if r else '0'

        old = lambda r: 'bk' if r and r == backup else vi(r)  # leitura feita por desvios
        # A escrita do upper vence por inteiro quando os dois usam o mesmo registrador.
        wreg = 0 if l.vf_write == u.write else l.vf_write
        new_vi = None
        value = None        # novo valor de VF
        ok = None           # lanes limpas do novo valor (funcao de componente) ou bool
        imm = l.imm11
        addr = lambda base, off=0: 'qaddr(%s%s)' % (base, ' + (%d)' % off if off else '')
        t = 't%d' % cyc
        now = 'cy + %d' % cyc

        if n in ('nop', 'waitq', 'waitp'):
            pass
        elif n == 'lq':
            value, ok = 'load(D, %s)' % addr(vi(l.is_), imm), False
        elif n in ('sq', 'isw', 'iswr', 'sqi', 'sqd'):
            base, off = {'sq': (l.it, imm), 'isw': (l.is_, imm), 'iswr': (l.is_, 0),
                         'sqi': (l.it, 0), 'sqd': (l.it, -1 if l.it else 0)}[n]
            src = 'v%d' % l.fs if n in ('sq', 'sqi', 'sqd') else \
                '_mm_castsi128_ps(_mm_set1_epi32(%s & 0xFFFF))' % vi(l.it)
            out.append('{ const uint32_t a = %s; k.beforeStore(a, %s); store<%d>(D, a, %s); }' %
                       (addr(vi(base), off), now, blend_imm(l.dest), src))
            if n in ('sqi', 'sqd') and l.it:
                new_vi = '%s %s 1' % (vi(l.it), '+' if n == 'sqi' else '-')
        elif n in ('ilw', 'ilwr'):
            comp = lanes(l.dest)[0] if l.dest else 3
            new_vi = 'loadInt(D, %s + %d)' % (addr(vi(l.is_), imm if n == 'ilw' else 0), comp * 4)
        elif n == 'iaddiu':
            new_vi = '%s + %d' % (vi(l.is_), l.imm15)
        elif n == 'isubiu':
            new_vi = '%s - %d' % (vi(l.is_), l.imm15)
        elif n == 'iaddi':
            new_vi = '%s + (%d)' % (vi(l.is_), sext(field(l.w, 6, 5), 5))
        elif n in ('iadd', 'isub', 'iand', 'ior'):
            new_vi = '%s %s %s' % (vi(l.is_), {'iadd': '+', 'isub': '-', 'iand': '&', 'ior': '|'}[n], vi(l.it))
        elif n in CLIP_READERS:
            m = l.w & 0xFFFFFF
            new_vi = {'fceq': '(clip == 0x%xu)' % m, 'fcand': '((clip & 0x%xu) != 0u)' % m,
                      'fcor': '((clip | 0x%xu) == 0xFFFFFFu)' % m, 'fcget': 'int32_t(clip & 0xFFFu)'}[n]
        elif n == 'fcset':
            out.append('wc = 0x%xu;' % (l.w & 0xFFFFFF))
            st.flags = [f for f in st.flags if not (f[1] == 'clip' and f[0] == LAT)]
            s = st.slot('clip')
            out.append('clip%d = wc;' % s)
            st.flags.append((LAT, 'clip', s))
        elif n in MAC_READERS:
            r = 'uint32_t(uint16_t(%s))' % vi(l.is_)
            new_vi = {'fmeq': '((mac & 0xFFFFu) == %s)' % r, 'fmand': 'int32_t(mac & %s)' % r,
                      'fmor': 'int32_t(mac | %s)' % r}[n]
        elif n == 'b':
            pass
        elif n == 'bal':
            new_vi = '%d' % ((pair.pc + 16) // 8)
        elif n == 'jr':
            out.append('jt = (uint32_t(uint16_t(%s)) * 8u) & 0x%xu;' % (old(l.is_), MASK))
        elif n in ('ibeq', 'ibne'):
            out.append('tk = int16_t(%s) %s int16_t(%s);' % (old(l.is_), '==' if n == 'ibeq' else '!=', old(l.it)))
        elif l.branch:
            out.append('tk = int16_t(%s) %s 0;' % (old(l.is_), {'ibltz': '<', 'ibgtz': '>', 'iblez': '<=', 'ibgez': '>='}[n]))
        elif n == 'move':
            value = 'v%d' % l.fs
            ok = lambda c: (l.fs, c) in clean or l.fs == 0
        elif n == 'mr32':
            value = '_mm_shuffle_ps(v%d, v%d, _MM_SHUFFLE(0, 3, 2, 1))' % (l.fs, l.fs)
            ok = lambda c: (l.fs, (c + 1) & 3) in clean or l.fs == 0
        elif n in ('lqi', 'lqd'):
            value, ok = 'load(D, %s)' % addr(vi(l.is_), -1 if n == 'lqd' and l.is_ else 0), False
            if l.is_:
                new_vi = '%s %s 1' % (vi(l.is_), '+' if n == 'lqi' else '-')
        elif n in FDIV_LAT:
            args = ['lane<%d>(v%d)' % (l.fsf, l.fs), 'lane<%d>(v%d)' % (l.ftf, l.ft)]
            out.append('qn = %s(%s);' % ({'div': 'vdiv', 'sqrt': 'vsqrt', 'rsqrt': 'vrsqrt'}[n],
                                         ', '.join(args[1:] if n == 'sqrt' else args)))
            st.q = FDIV_LAT[n]
        elif n in EFU_LAT:
            used = {s for _, s in st.p}
            s = 0 if 0 not in used else 1
            arg = 'v%d' % l.fs if n in ('esadd', 'eleng', 'erleng') else 'lane<%d>(v%d)' % (l.fsf, l.fs)
            out.append('p%d = %s(%s);' % (s, n, arg))
            st.p.append((EFU_LAT[n], s))
            st.efu = EFU_LAT[n] - 1
        elif n == 'mtir':
            new_vi = '_mm_extract_epi16(_mm_castps_si128(v%d), %d)' % (l.fs, l.fsf * 2)
        elif n == 'mfir':
            value, ok = '_mm_castsi128_ps(_mm_set1_epi32(%s))' % vi(l.is_), False
        elif n == 'mfp':
            value, ok = '_mm_set1_ps(p)', True
        elif n == 'xtop':
            new_vi = 'int32_t(top & 0x3FFu)'
        elif n == 'xitop':
            new_vi = 'int32_t(itop & 0x3FFu)'
        elif n == 'xgkick':
            out.append('k.start(uint32_t(uint16_t(%s)), %s);' % (vi(l.is_), now))
        else:
            raise Unsupported(n)

        if value is not None and wreg:
            out.append('const __m128 %s = %s;' % (t, value))
            out.append(self.blend('v%d' % wreg, t, l.dest))
            fixed = [c for c in lanes(l.dest) if (ok(c) if callable(ok) else ok)]
            for c in lanes(l.dest):
                (clean.add if c in fixed else clean.discard)((wreg, c))
                st.vf[(wreg, c)] = LAT
        if l.vi_write and new_vi is not None:
            if l.delays:
                out.append('bk = %s;' % vi(l.vi_write))
                st.backup = l.vi_write
            out.append('%s = int16_t(%s);' % (vi(l.vi_write), new_vi))
            st.tail = max(st.tail, st.vi.get(l.vi_write, 0))  # a escrita anterior ainda termina
            st.vi[l.vi_write] = l.vi_lat


def generate(prog):
    em = Emitter(prog)
    entry = em.run()
    n = prog.index
    out = ['alignas(8) const uint32_t kCode%d[] = {' % n]
    words = struct.unpack('<%dI' % (len(prog.code) // 4), prog.code)
    for i in range(0, len(words), 8):
        out.append('    ' + ' '.join('0x%08xu,' % w for w in words[i:i + 8]))
    out += ['};', '', 'bool runProgram%d(VU1Recompiled::Run &r)' % n, '{', '    VU1_RECOMPILED_ENTER(r);',
            '    switch (x_pc)', '    {']
    for pc, b in sorted(entry.items()):
        out.append('    case 0x%x: goto B%d;' % (pc, b))
    out += ['    default: return false;', '    }']
    for b in sorted(em.body):
        pc, waited, _ = em.order[b]
        out.append('B%d: // %04x%s' % (b, pc, ' (PATH1 livre)' if waited else ''))
        out.append('{')
        out += ['    ' + c for c in em.body[b]]
        out.append('}')
    out += ['bail:', '    r.incomplete = true;', 'done:', '    VU1_RECOMPILED_LEAVE(r);', '    return true;', '}', '']
    size = sum(len(c) for c in em.body.values())
    print('programa %d: %d pares, %d entradas, %d blocos, %d linhas' % (n, prog.count, len(entry), len(em.body), size))
    for pc, why in prog.bad.items():
        print('  sem suporte em %04x: %s' % (pc, why))
    return out


def extract_programs(elf):
    """Imagens de microcodigo montadas a partir dos comandos VIF MPG do ELF."""
    parts, off = [], 0xD0000
    while off + 4 <= len(elf):
        w = struct.unpack_from('<I', elf, off)[0]
        num, imm = (w >> 16 & 0xFF) or 256, w & 0xFFFF
        if (w >> 24) & 0x7F == 0x4A and off % 8 == 4 and imm < 0x800 and off + 4 + num * 8 <= len(elf):
            parts.append((imm * 8, elf[off + 4:off + 4 + num * 8]))
            off += 4 + num * 8
        else:
            off += 4
    images = []
    for at, data in parts:
        if at == 0:
            images.append(b'')
        if not images or at != len(images[-1]):
            raise SystemExit('MPG fora de sequencia em %x' % at)
        images[-1] += data
    return images


def main():
    elf = open(sys.argv[1], 'rb').read()
    images = extract_programs(elf)
    out = ['// Gerado por tools/vu1_recompile.py. Nao editar.', '#include "runtime/ps2_vu1_recompiled.h"', '',
           'using namespace VU1Recompiled;', '', 'namespace', '{']
    for n, code in enumerate(images):
        out += generate(Program(code, n))
    out += ['const Program kPrograms[] = {'] + \
           ['    {reinterpret_cast<const uint8_t *>(kCode%d), sizeof(kCode%d), &runProgram%d},' % (n, n, n) for n in range(len(images))] + \
           ['};', 'const bool kRegistered = registerPrograms(kPrograms, %d);' % len(images), '}', '']
    with open(sys.argv[2], 'w', newline='\n') as f:
        f.write('\n'.join(out))


if __name__ == '__main__':
    main()
