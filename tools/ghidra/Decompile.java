import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

import java.io.PrintWriter;

public class Decompile extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter out = new PrintWriter(args[0]);
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        for (int i = 1; i + 1 < args.length; i += 2) {
            Address a = toAddr(Long.parseLong(args[i], 16));
            Address b = toAddr(Long.parseLong(args[i + 1], 16));
            for (Function f : currentProgram.getFunctionManager().getFunctions(a, true)) {
                if (f.getEntryPoint().compareTo(b) >= 0) {
                    break;
                }
                DecompileResults r = di.decompileFunction(f, 120, monitor);
                out.println("/* " + f.getEntryPoint() + " " + f.getName() + " */");
                out.println(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "/* failed */");
            }
        }
        di.dispose();
        out.close();
    }
}
