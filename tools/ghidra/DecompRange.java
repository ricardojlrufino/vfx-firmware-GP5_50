// Decompiles every function whose entry lies in [lo, hi) and lists its callers. Read-only.
// args: out.c lo hi
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DecompRange extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs();
    PrintWriter w = new PrintWriter(new FileWriter(a[0]));
    long lo = Long.decode(a[1]), hi = Long.decode(a[2]);
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    FunctionManager fm = currentProgram.getFunctionManager();
    for (Function f : fm.getFunctions(true)) {
      long e = f.getEntryPoint().getOffset();
      if (e < lo || e >= hi) continue;
      w.println("// ===== " + f.getName() + " @ " + f.getEntryPoint() + " size " + f.getBody().getNumAddresses());
      Set<String> callers = new TreeSet<>();
      for (Reference r : getReferencesTo(f.getEntryPoint())) {
        Function c = fm.getFunctionContaining(r.getFromAddress());
        callers.add(r.getFromAddress() + (c == null ? "" : " (" + c.getName() + ")"));
      }
      w.println("// callers: " + callers);
      DecompileResults res = di.decompileFunction(f, 60, monitor);
      w.println(res.decompileCompleted() ? res.getDecompiledFunction().getC() : "// decompile failed: " + res.getErrorMessage());
    }
    w.close(); println("wrote " + a[0]);
  }
}
