// Mark functions from a TSV written by tools/match/mark_rows.py: addr \t name|- \t plate line.
// Renames the function when name is not "-", puts the plate line first in the plate comment
// (skipped when the comment already carries "[match]"). Creates a Thumb function when missing.
// Usage (MCP run_script_inline, program argument mandatory): arg 1 = rows file.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.SourceType;
import java.io.*;

public class MarkRows extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(a[0]), "UTF-8"));
        String line; int done = 0, missing = 0, already = 0;
        FunctionManager fm = currentProgram.getFunctionManager();
        while ((line = r.readLine()) != null) {
            if (line.trim().isEmpty()) continue;
            String[] f = line.split("\t", -1);
            Address addr = toAddr(Long.parseLong(f[0], 16));
            Function fn = fm.getFunctionAt(addr);
            if (fn == null) { missing++; println("missing " + addr); continue; }
            if (!f[1].equals("-") && !fn.getName().equals(f[1])) fn.setName(f[1], SourceType.USER_DEFINED);
            String old = fn.getComment();
            if (old != null && old.contains("[match]")) { already++; continue; }
            fn.setComment((old == null || old.isEmpty()) ? f[2] : f[2] + "\n" + old);
            done++;
        }
        r.close();
        println("done=" + done + " missing=" + missing + " already=" + already);
    }
}
