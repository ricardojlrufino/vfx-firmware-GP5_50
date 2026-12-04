// Lists constants built by movw/movt (and add/orr with them) that fall into an address window. Read-only.
// args: out lo hi
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.scalar.Scalar;
import java.io.*;
import java.util.*;

public class ArmConsts extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs();
    long lo = Long.decode(a[1]), hi = Long.decode(a[2]);
    PrintWriter w = new PrintWriter(new FileWriter(a[0]));
    FunctionManager fm = currentProgram.getFunctionManager();
    for (Function f : fm.getFunctions(true)) {
      Map<String, Long> regs = new HashMap<>();
      InstructionIterator it = currentProgram.getListing().getInstructions(f.getBody(), true);
      while (it.hasNext()) {
        Instruction in = it.next(); String m = in.getMnemonicString();
        Register rd = in.getNumOperands() > 0 ? in.getRegister(0) : null;
        if (rd == null) continue;
        Scalar s = null; for (int i = 1; i < in.getNumOperands() && s == null; i++) s = in.getScalar(i);
        if (m.startsWith("movw") && s != null) regs.put(rd.getName(), s.getValue() & 0xFFFF);
        else if (m.startsWith("movt") && s != null && regs.containsKey(rd.getName())) {
          long v = ((s.getValue() & 0xFFFF) << 16) | (regs.get(rd.getName()) & 0xFFFF); regs.put(rd.getName(), v);
          if (v >= lo && v < hi) w.println(String.format("%s %s -> 0x%X in %s", in.getAddress(), in, v, f.getName()));
        } else if (m.startsWith("mov") && s != null) {
          long v = s.getValue() & 0xFFFFFFFFL; regs.put(rd.getName(), v);
          if (v >= lo && v < hi) w.println(String.format("%s %s -> 0x%X in %s", in.getAddress(), in, v, f.getName()));
        }
      }
    }
    w.close(); println("done");
  }
}
