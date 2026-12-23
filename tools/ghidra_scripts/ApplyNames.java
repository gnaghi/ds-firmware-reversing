// Import function names into Ghidra without overwriting existing work:
//   TSV (arg 1): addr \t name (empty = do not rename) \t comment
// - renames only when the function is still called FUN_xxxxxxxx
// - appends the comment to the plate comment (idempotent: marker "[decompimport")
// Used on 2026-09-19 to import the 428 missing names of arm9gui_decomp.c.
// Do NOT use it with arm9boot_decomp.c: its names (res_util_30, sys_func_7...) are heuristic.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class ApplyNames extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(a[0]), "UTF-8"));
        String line; int renamed = 0, commented = 0, skipped = 0, missing = 0;
        FunctionManager fm = currentProgram.getFunctionManager();
        while ((line = r.readLine()) != null) {
            if (line.trim().isEmpty()) continue;
            String[] f = line.split("\t", -1);
            Address addr = toAddr(Long.parseLong(f[0], 16));
            Function fn = fm.getFunctionAt(addr);
            if (fn == null) { missing++; continue; }
            if (!f[1].isEmpty() && fn.getName().startsWith("FUN_")) {
                try { fn.setName(f[1], SourceType.USER_DEFINED); renamed++; }
                catch (Exception e) {
                    try { fn.setName(f[1] + "_" + f[0], SourceType.USER_DEFINED); renamed++; }
                    catch (Exception e2) { skipped++; }
                }
            }
            String old = fn.getComment();
            if (old == null || !old.contains("[decompimport")) {
                fn.setComment((old == null || old.isEmpty()) ? f[2] : old + "\n" + f[2]);
                commented++;
            }
        }
        r.close();
        println("renamed=" + renamed + " commented=" + commented + " skipped=" + skipped + " missing=" + missing);
    }
}
