// Renames functions from a TSV (addr \t old name \t new name): un-thunks them if needed.
// Usage (MCP run_ghidra_script with the full path of this file, program argument mandatory):
//   args "rows.tsv"
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.listing.Function;
import java.io.*;

public class RenameTsv extends GhidraScript {
    public void run() throws Exception {
        BufferedReader r = new BufferedReader(new FileReader(getScriptArgs()[0]));
        String l;
        int n = 0;
        while ((l = r.readLine()) != null) {
            if (l.trim().isEmpty()) continue;
            String[] f = l.split("\t");
            Function fn = getFunctionAt(toAddr(Long.parseLong(f[0], 16)));
            if (fn == null) { println("missing " + f[0]); continue; }
            if (fn.isThunk()) fn.setThunkedFunction(null);
            fn.setName(f[f.length - 1], SourceType.USER_DEFINED);
            n++;
        }
        r.close();
        println("renamed " + n);
    }
}
