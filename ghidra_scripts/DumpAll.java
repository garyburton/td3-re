// Dump all functions (index + decompiled C) to a directory
//@category TD3
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import java.io.*;
import java.util.*;

public class DumpAll extends GhidraScript {
    public void run() throws Exception {
        String outDir = System.getenv("TD3_OUT");
        if (outDir == null) outDir = "/workspace/td3-re/ghidra_out";
        new File(outDir).mkdirs();
        File fnDir = new File(outDir, "funcs"); fnDir.mkdirs();
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter idx = new PrintWriter(new FileWriter(new File(outDir, "functions.tsv")));
        int n = 0, ok = 0;
        for (Function f : fm.getFunctions(true)) {
            String entry = f.getEntryPoint().toString();
            long sz = f.getBody().getNumAddresses();
            idx.println(entry + "\t" + f.getName() + "\t" + sz + "\t" + (f.isThunk() ? "thunk" : ""));
            n++;
            if (sz > 20000) continue;
            DecompileResults res = di.decompileFunction(f, 60, monitor);
            if (res != null && res.decompileCompleted()) {
                String c = res.getDecompiledFunction().getC();
                String name = String.format("%s_%s.c", entry.replace("0x", ""), f.getName().replaceAll("[^A-Za-z0-9_.-]", "_"));
                try (PrintWriter w = new PrintWriter(new FileWriter(new File(fnDir, name)))) { w.println("// " + entry + " " + f.getName()); w.println(c); }
                ok++;
            }
        }
        idx.close();
        println("TD3 dump: " + n + " functions, " + ok + " decompiled");
    }
}
