// Decompiles the functions at the given addresses and lists their callers. Read-only.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class Decomp extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs();
    PrintWriter w = new PrintWriter(new FileWriter(a[0]));
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
    FunctionManager fm = currentProgram.getFunctionManager();
    for (int i = 1; i < a.length; i++) {
      Address ad = sp.getAddress(Long.decode(a[i]));
      Function f = fm.getFunctionContaining(ad);
      if (f == null) { w.println("// no function at " + a[i]); continue; }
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
