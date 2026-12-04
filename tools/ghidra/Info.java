import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
public class Info extends GhidraScript {
  public void run() throws Exception {
    for (MemoryBlock b : currentProgram.getMemory().getBlocks())
      println("BLOCK "+b.getName()+" "+b.getStart()+" "+b.getEnd());
    println("FUNCS "+currentProgram.getFunctionManager().getFunctionCount());
    println("INSTR "+currentProgram.getListing().getNumInstructions());
    println("DEFSTR "+currentProgram.getListing().getNumDefinedData());
    long refs=0; for (var s: currentProgram.getSymbolTable().getAllSymbols(false)) refs++;
    println("SYMS "+refs);
    var a=currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(0x10000);
    println("AT10000 "+currentProgram.getListing().getCodeUnitAt(a));
  }
}
