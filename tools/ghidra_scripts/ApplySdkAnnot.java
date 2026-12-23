// Apply in Ghidra the SDK identifications produced by tools/sdk_match:
//   input TSV (arg 1): addr \t canonical name \t possible names (a|b) \t thumb(0/1) \t comment
// - creates the function when missing (disassembles as Thumb/ARM according to column 4)
// - renames to the canonical name when the current name is not one of the possible names
// - prepends the comment to the plate comment (idempotent: marker "[sdkmatch")
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.lang.Register;
import java.io.*;
import java.math.BigInteger;
import java.util.*;

public class ApplySdkAnnot extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(a[0]), "UTF-8"));
        String line; int renamed = 0, same = 0, created = 0, labeled = 0, commented = 0, skipped = 0;
        Listing listing = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        Register tmode = currentProgram.getRegister("TMode");
        while ((line = r.readLine()) != null) {
            if (line.trim().isEmpty()) continue;
            String[] f = line.split("\t", -1);
            Address addr = toAddr(Long.parseLong(f[0], 16));
            String canon = f[1];
            Set<String> names = new HashSet<>(Arrays.asList(f[2].split("\\|")));
            boolean thumb = f[3].equals("1");
            String comment = f[4];
            Function fn = fm.getFunctionAt(addr);
            if (fn == null) {
                Function enclosing = fm.getFunctionContaining(addr);
                if (enclosing == null) {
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
                    if (old == null || !old.contains("[sdkmatch"))
                        listing.setComment(addr, CodeUnit.PLATE_COMMENT, comment + (old == null ? "" : "\n" + old));
                    labeled++;
                    continue;
                }
            }
            if (!names.contains(fn.getName())) {
                try { fn.setName(canon, SourceType.USER_DEFINED); renamed++; }
                catch (Exception e) {
                    try { fn.setName(canon + "_" + f[0], SourceType.USER_DEFINED); renamed++; }
                    catch (Exception e2) { skipped++; }
                }
            } else same++;
            String old = fn.getComment();
            if (old == null || !old.contains("[sdkmatch")) {
                fn.setComment(comment + (old == null || old.isEmpty() ? "" : "\n" + old));
                commented++;
            }
        }
        r.close();
        println("renamed=" + renamed + " same=" + same + " created=" + created + " labeled=" + labeled
                + " commented=" + commented + " skipped=" + skipped);
    }
}
