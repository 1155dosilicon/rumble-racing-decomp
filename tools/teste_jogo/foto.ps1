param($out)
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System;using System.Runtime.InteropServices;
public struct RC{public int L,T,R,B;}
public class W{[DllImport("user32.dll")]public static extern bool GetWindowRect(IntPtr h,out RC r);
[DllImport("user32.dll")]public static extern bool PrintWindow(IntPtr h,IntPtr dc,uint f);}
"@
$p=Get-Process rumble_teste -ErrorAction SilentlyContinue|?{$_.MainWindowHandle -ne 0}|select -First 1
if(!$p){"sem janela";exit}
$r=New-Object RC;[void][W]::GetWindowRect($p.MainWindowHandle,[ref]$r)
$b=New-Object Drawing.Bitmap ($r.R-$r.L),($r.B-$r.T);$g=[Drawing.Graphics]::FromImage($b);$dc=$g.GetHdc()
[void][W]::PrintWindow($p.MainWindowHandle,$dc,2);$g.ReleaseHdc($dc);$b.Save($out);"ok"
