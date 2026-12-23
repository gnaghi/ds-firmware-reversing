// Apply the results of tools/match/sdk_pass.py (functions found byte-exact by byte search):
//   TSV (arg 1): addr \t canonical name \t names \t thumb(0/1) \t comment (contains "[match]")
// - creates the function when Ghidra has none at that address (Thumb/ARM per column 4)
// - renames to the SDK name, prepends the MATCH comment (idempotent on "[match]")
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.lang.Register;
import java.io.*;
import java.math.BigInteger;

public class ApplyMatch extends GhidraScript {
    public void run() throws Exception {
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(getScriptArgs()[0]), "UTF-8"));
        String line; int renamed = 0, same = 0, created = 0, labeled = 0, commented = 0;
        Listing listing = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        Register tmode = currentProgram.getRegister("TMode");
        while ((line = r.readLine()) != null) {
            if (line.trim().isEmpty()) continue;
            String[] f = line.split("\t", -1);
            Address addr = toAddr(Long.parseLong(f[0], 16));
            String canon = f[1]; boolean thumb = f[3].equals("1"); String comment = f[4];
            Function fn = fm.getFunctionAt(addr);
            if (fn == null) {
                if (fm.getFunctionContaining(addr) == null) {
                    if (listing.getInstructionAt(addr) == null) {
                        if (tmode != null) currentProgram.getProgramContext().setValue(tmode, addr, addr, BigInteger.valueOf(thumb ? 1 : 0));
                        disassemble(addr);
                    }
                    fn = createFunction(addr, canon);
                    if (fn != null) created++;
                }
                if (fn == null) {
                    createLabel(addr, canon, true, SourceType.USER_DEFINED);
                    String old = listing.getComment(CodeUnit.PLATE_COMMENT, addr);
                    if (old == null || !old.contains("[match]")) listing.setComment(addr, CodeUnit.PLATE_COMMENT, comment + (old == null ? "" : "\n" + old));
                    labeled++; continue;
                }
            }
            if (!fn.getName().equals(canon)) {
                try { fn.setName(canon, SourceType.USER_DEFINED); renamed++; }
                catch (Exception e) { try { fn.setName(canon + "_" + f[0], SourceType.USER_DEFINED); renamed++; } catch (Exception e2) {} }
            } else same++;
            String old = fn.getComment();
            if (old == null || !old.contains("[match]")) { fn.setComment(comment + (old == null || old.isEmpty() ? "" : "\n" + old)); commented++; }
        }
        r.close();
        println("renamed=" + renamed + " same=" + same + " created=" + created + " labeled=" + labeled + " commented=" + commented);
    }
}
