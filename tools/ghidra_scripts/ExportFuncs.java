// Export every function of the current program as TSV:
//   addr \t name \t size \t arm|thumb \t thunk? \t plate comment (single line)
// Usage (MCP run_script_inline or Script Manager): arg 1 = output file path.
// Consumed by tools/progress/gen_status.py (docs/progress.md).
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import java.io.*;

public class ExportFuncs extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        String out = a.length > 0 ? a[0] : "funcs.tsv";
        PrintWriter w = new PrintWriter(new FileWriter(out));
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        int n = 0;
        while (it.hasNext()) {
            Function f = it.next();
            Address ea = f.getEntryPoint();
            String plate = f.getComment();
            boolean thumb = false;
            try {
                ghidra.program.model.lang.Register tr = currentProgram.getRegister("TMode");
                if (tr != null) {
                    java.math.BigInteger v = currentProgram.getProgramContext().getValue(tr, ea, false);
                    thumb = v != null && v.intValue() == 1;
                }
            } catch (Exception e) {}
            long size = f.getBody().getNumAddresses();
            w.println(ea.toString() + "\t" + f.getName() + "\t" + size + "\t" + (thumb ? "thumb" : "arm") + "\t"
                    + (f.isThunk() ? "thunk" : "") + "\t"
                    + (plate == null ? "" : plate.replace("\n", " | ").replace("\t", " ")));
            n++;
        }
        w.close();
        println("exported " + n + " functions to " + out);
    }
}
