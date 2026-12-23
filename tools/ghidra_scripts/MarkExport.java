// MarkRows (when arg 1 names an existing rows file) followed by ExportFuncs (to arg 2).
// Rows: addr \t name|- \t plate line (tools/match/mark_rows.py). Use "-" as arg 1 to only export.
// Usage (MCP run_script_inline, program argument mandatory): args "rows.tsv tsv_out".
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.SourceType;
import java.io.*;

public class MarkExport extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        FunctionManager fm = currentProgram.getFunctionManager();
        File rows = new File(a[0]);
        if (!a[0].equals("-") && rows.exists()) {
            BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(rows), "UTF-8"));
            String line; int done = 0, missing = 0, already = 0;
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
            println("marked=" + done + " missing=" + missing + " already=" + already);
        }
        PrintWriter w = new PrintWriter(new FileWriter(a[1]));
        ghidra.program.model.lang.Register tr = currentProgram.getRegister("TMode");
        int n = 0;
        for (Function f : fm.getFunctions(true)) {
            Address ea = f.getEntryPoint();
            String plate = f.getComment();
            boolean thumb = false;
            if (tr != null) {
                java.math.BigInteger v = currentProgram.getProgramContext().getValue(tr, ea, false);
                thumb = v != null && v.intValue() == 1;
            }
            w.println(ea.toString() + "\t" + f.getName() + "\t" + f.getBody().getNumAddresses() + "\t"
                    + (thumb ? "thumb" : "arm") + "\t" + (f.isThunk() ? "thunk" : "") + "\t"
                    + (plate == null ? "" : plate.replace("\n", " | ").replace("\t", " ")));
            n++;
        }
        w.close();
        println("exported " + n + " functions to " + a[1]);
    }
}
