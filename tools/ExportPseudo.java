// Exporta o pseudocodigo de todas as funcoes do jogo para <saida>/0xENDERECO.c. Argumentos: saida inicio fim
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import java.io.File;
import java.io.PrintWriter;

public class ExportPseudo extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        File dir = new File(args[0]);
        dir.mkdirs();
        Address start = toAddr(args[1]);
        Address end = toAddr(args[2]);
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        int ok = 0;
        int failed = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(start, true)) {
            if (f.getEntryPoint().compareTo(end) >= 0) {
                break;
            }
            DecompileResults r = dec.decompileFunction(f, 120, monitor);
            if (!r.decompileCompleted()) {
                failed++;
                println("FALHOU " + f.getEntryPoint() + ": " + r.getErrorMessage());
                continue;
            }
            String name = "0x" + Long.toHexString(f.getEntryPoint().getOffset()) + ".c";
            try (PrintWriter out = new PrintWriter(new File(dir, name))) {
                out.print(r.getDecompiledFunction().getC());
            }
            ok++;
        }
        println("EXPORTADAS " + ok + " FALHAS " + failed);
    }
}
