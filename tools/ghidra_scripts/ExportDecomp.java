//Export decompiled C code for all functions to a file
//@category Export

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        
        String progName = currentProgram.getName().replace(".bin", "");
        File outFile = new File(System.getenv("DS_DUMP_DIR") + "/" + progName + "_decomp.c");
        PrintWriter pw = new PrintWriter(new FileWriter(outFile));

        FunctionManager fm = currentProgram.getFunctionManager();
        FunctionIterator funcs = fm.getFunctions(true);
        int count = 0;

        String baseAddr = currentProgram.getImageBase().toString();
        pw.println("/* " + progName + " decompiled functions */");
        pw.println("/* Base address: " + baseAddr + " */\n");
        
        while (funcs.hasNext() && !monitor.isCancelled()) {
            Function func = funcs.next();
            DecompileResults res = decomp.decompileFunction(func, 30, monitor);
            
            if (res.decompileCompleted()) {
                String code = res.getDecompiledFunction().getC();
                pw.println("/* " + func.getName() + " @ " + func.getEntryPoint() + " */");
                pw.println(code);
                pw.println();
            }
            count++;
        }
        
        pw.close();
        decomp.dispose();
        println("Exported " + count + " functions to " + outFile.getAbsolutePath());
    }
}
