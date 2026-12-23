// Apply the results of tools/match/fuzzy_id.py (after the rename/hint filtering):
//   TSV (arg 1): addr \t name (empty = hint only) \t comment ("[fuzzy]" or "[fuzzy-hint]")
// - renames only FUN_ functions, never touches functions already marked [match]/[sdkmatch]
// - prepends the comment (idempotent on the markers)
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import java.io.*;

public class ApplyFuzzy extends GhidraScript {
    public void run() throws Exception {
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(getScriptArgs()[0]), "UTF-8"));
        String line; int renamed = 0, hinted = 0;
        FunctionManager fm = currentProgram.getFunctionManager();
        while ((line = r.readLine()) != null) {
            if (line.trim().isEmpty()) continue;
            String[] f = line.split("\t", -1);
            Function fn = fm.getFunctionAt(toAddr(Long.parseLong(f[0], 16)));
            if (fn == null) continue;
            String old = fn.getComment();
            if (old != null && (old.contains("[fuzzy]") || old.contains("[fuzzy-hint]") || old.contains("[match]") || old.contains("[sdkmatch"))) continue;
            if (!f[1].isEmpty() && fn.getName().startsWith("FUN_")) {
                try { fn.setName(f[1], SourceType.USER_DEFINED); renamed++; }
                catch (Exception e) { try { fn.setName(f[1] + "_" + f[0], SourceType.USER_DEFINED); renamed++; } catch (Exception e2) {} }
            } else hinted++;
            fn.setComment(f[2] + (old == null || old.isEmpty() ? "" : "\n" + old));
        }
        r.close();
        println("renamed=" + renamed + " hints=" + hinted);
    }
}
