// Append one line to the plate comment of the listed addresses (TSV: addr \t text).
// Idempotent when the text carries a marker "[srcref" (used for the
// "Phase 1 source: src/match/<part>/sdk/..." references taken from MANIFEST.tsv).
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import java.io.*;

public class AppendPlate extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(a[0]), "UTF-8"));
        String line; int done = 0, missing = 0, already = 0;
        FunctionManager fm = currentProgram.getFunctionManager();
        Listing listing = currentProgram.getListing();
        while ((line = r.readLine()) != null) {
            if (line.trim().isEmpty()) continue;
            String[] f = line.split("\t", -1);
            Address addr = toAddr(Long.parseLong(f[0], 16));
            Function fn = fm.getFunctionAt(addr);
            String old = fn != null ? fn.getComment() : listing.getComment(CodeUnit.PLATE_COMMENT, addr);
            if (old != null && old.contains("[srcref")) { already++; continue; }
            String nw = (old == null || old.isEmpty()) ? f[1] : old + "\n" + f[1];
            if (fn != null) fn.setComment(nw); else listing.setComment(addr, CodeUnit.PLATE_COMMENT, nw);
            if (fn == null) missing++; else done++;
        }
        r.close();
        println("done=" + done + " label-only=" + missing + " already=" + already);
    }
}
