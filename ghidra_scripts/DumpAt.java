//@category TD3
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import java.io.*;

public class DumpAt extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        String outDir = "/workspace/td3-re/ghidra_out/funcs";
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        for (String s : a) {
            long off = Long.decode(s) & ~1L;
            Address ad = toAddr(off);
            disassemble(ad);
            Function f = getFunctionAt(ad);
            if (f == null) {
                try { f = createFunction(ad, null); } catch (Exception e) { println("create failed " + s + ": " + e); }
            }
            if (f == null) { println("no function at " + s); continue; }
            DecompileResults res = di.decompileFunction(f, 60, monitor);
            if (res != null && res.decompileCompleted()) {
                String name = String.format("%s_%s.c", f.getEntryPoint().toString().replace("0x", ""), f.getName().replaceAll("[^A-Za-z0-9_.-]", "_"));
                try (PrintWriter w = new PrintWriter(new FileWriter(new File(outDir, name)))) {
                    w.println("// " + f.getEntryPoint() + " " + f.getName());
                    w.println(res.getDecompiledFunction().getC());
                }
                println("dumped " + name);
            } else println("decompile failed " + s);
        }
    }
}
