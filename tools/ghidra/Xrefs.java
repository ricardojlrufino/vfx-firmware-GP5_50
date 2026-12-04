// Finds code that builds constants in the flash library window (0x190000..0x1E0000)
// and code/data that references the block-name tables. Read-only: writes a report file.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class Xrefs extends GhidraScript {
  static final long LO = 0x190000L, HI = 0x1E0000L;
  public void run() throws Exception {
    String out = getScriptArgs().length > 0 ? getScriptArgs()[0] : "xrefs.txt";
    PrintWriter w = new PrintWriter(new FileWriter(out));
    AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
    Listing lst = currentProgram.getListing();
    FunctionManager fm = currentProgram.getFunctionManager();

    // 1. constants built in registers
    w.println("== constants in 0x190000..0x1E0000 built by sethi/ori/addi/movi");
    int hits = 0;
    for (Function f : fm.getFunctions(true)) {
      Map<String, Long> regs = new HashMap<>();
      InstructionIterator it = lst.getInstructions(f.getBody(), true);
      while (it.hasNext()) {
        Instruction in = it.next();
        String m = in.getMnemonicString();
        if (m.startsWith("sethi")) {
          Register r = in.getRegister(0); Scalar s = in.getScalar(1);
          if (r != null && s != null) regs.put(r.getName(), (s.getValue() & 0xFFFFF) << 12);
        } else if (m.startsWith("ori") || m.startsWith("addi") || m.startsWith("movi")) {
          Register rd = in.getRegister(0);
          if (rd == null) continue;
          Scalar imm = null; Register rs = null;
          for (int i = 1; i < in.getNumOperands(); i++) {
            if (imm == null) imm = in.getScalar(i);
            if (rs == null) rs = in.getRegister(i);
          }
          if (m.startsWith("movi")) { if (imm != null) regs.put(rd.getName(), imm.getValue()); }
          else if (rs != null && imm != null && regs.containsKey(rs.getName())) {
            long base = regs.get(rs.getName()), v = m.startsWith("ori") ? (base | imm.getValue()) : base + imm.getValue();
            v &= 0xFFFFFFFFL;
            regs.put(rd.getName(), v);
            if (v >= LO && v < HI) {
              w.println(String.format("%s  %s  -> 0x%X   in %s", in.getAddress(), in, v, f.getName()));
              hits++;
            }
          }
        }
        for (int i = 0; i < in.getNumOperands(); i++) { // direct scalars
          Scalar s = in.getScalar(i);
          if (s != null && s.getValue() >= LO && s.getValue() < HI && !m.startsWith("sethi") && in.getNumOperands() == 2 && m.startsWith("movi")) {
            w.println(String.format("%s  %s  scalar 0x%X in %s", in.getAddress(), in, s.getValue(), f.getName())); hits++;
          }
        }
      }
    }
    w.println("hits: " + hits);

    // 2. words in the image holding addresses in the window (literal pools / tables)
    w.println("\n== 32-bit data words in 0x190000..0x1E0000 outside code (first 40)");
    // (reported from Python side; skipped here)

    // 3. references to tables
    long[][] tabs = { {0x16b848L, 11}, {0x16bb38L, 20}, {0xd5198L, 1}, {0x16bba0L, 1}, {0x16bc90L,1} };
    for (long[] t : tabs) {
      Address a = sp.getAddress(t[0]);
      w.println(String.format("\n== references to 0x%X", t[0]));
      for (Reference r : getReferencesTo(a))
        w.println("  " + r.getFromAddress() + " " + r.getReferenceType() + " in " + (fm.getFunctionContaining(r.getFromAddress()) == null ? "-" : fm.getFunctionContaining(r.getFromAddress()).getName()));
    }
    w.close();
    println("wrote " + out);
  }
}
