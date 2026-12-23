// Replace the plate comment of the listed functions (TSV: addr \t plate, with " | " standing for a
// line break, the format written by ExportFuncs.java). Used to rewrite translated plate comments
// (tools/progress/plates_en/plates_en_<part>.tsv). The whole plate is replaced, so the TSV must hold
// the complete new text. Run through the MCP run_script_inline with the program argument.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import java.io.*;

public class ApplyPlates extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(a[0]), "UTF-8"));
        String line; int done = 0, missing = 0, same = 0;
        FunctionManager fm = currentProgram.getFunctionManager();
        while ((line = r.readLine()) != null) {
            if (line.trim().isEmpty()) continue;
            String[] f = line.split("\t", -1);
            Address addr = toAddr(Long.parseLong(f[0], 16));
            Function fn = fm.getFunctionAt(addr);
            if (fn == null) { missing++; println("no function at " + f[0]); continue; }
            String plate = f[1].replace(" | ", "\n");
            String old = fn.getComment();
            if (old != null && old.equals(plate)) { same++; continue; }
            fn.setComment(plate);
            done++;
        }
        r.close();
        println("rewritten=" + done + " unchanged=" + same + " missing=" + missing);
    }
}
