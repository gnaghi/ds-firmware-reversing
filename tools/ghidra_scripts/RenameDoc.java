// Readability pass: renames functions and sets their role line, from a TSV
//   addr \t old name \t new name \t description
// The description becomes the first plate line "Role: <description>" (an older "Role:" line is
// replaced, the other plate lines - MATCH/PARTIAL markers - are kept). Thunks are un-thunked.
// A row whose current name is neither the old nor the new name is reported and skipped.
// Usage (MCP run_ghidra_script with the full path of this file, program argument mandatory):
//   args "rows.tsv"
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.listing.Function;
import java.io.*;

public class RenameDoc extends GhidraScript {
    public void run() throws Exception {
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(getScriptArgs()[0]), "UTF-8"));
        String l;
        int n = 0, skipped = 0;
        while ((l = r.readLine()) != null) {
            if (l.trim().isEmpty() || l.startsWith("#")) continue;
            String[] f = l.split("\t", -1);
            Function fn = getFunctionAt(toAddr(Long.parseLong(f[0], 16)));
            if (fn == null) { println("missing " + f[0]); skipped++; continue; }
            String cur = fn.getName();
            if (!cur.equals(f[1]) && !cur.equals(f[2])) {
                println("name mismatch at " + f[0] + ": Ghidra " + cur + ", expected " + f[1]);
                skipped++;
                continue;
            }
            if (fn.isThunk()) fn.setThunkedFunction(null);
            if (!cur.equals(f[2])) fn.setName(f[2], SourceType.USER_DEFINED);
            if (f.length > 3 && !f[3].isEmpty()) {
                String old = fn.getComment();
                StringBuilder sb = new StringBuilder("Role: " + f[3]);
                if (old != null) {
                    for (String line : old.split("\n")) {
                        if (!line.startsWith("Role: ")) sb.append("\n").append(line);
                    }
                }
                fn.setComment(sb.toString());
            }
            n++;
        }
        r.close();
        println("renamed " + n + " skipped " + skipped);
    }
}
