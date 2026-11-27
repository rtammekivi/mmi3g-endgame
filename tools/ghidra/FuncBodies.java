import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressRange;
import ghidra.program.model.listing.Function;
import java.io.PrintWriter;

public class FuncBodies extends GhidraScript {
    @Override
    protected void run() throws Exception {
        try (PrintWriter out = new PrintWriter(getScriptArgs()[0])) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                if (f.isExternal() || f.isThunk() && f.getBody().getNumAddresses() == 0) {
                    continue;
                }
                out.printf("F %08x %s%n", f.getEntryPoint().getOffset(), f.getName());
                for (AddressRange r : f.getBody()) {
                    out.printf("R %08x %08x%n", r.getMinAddress().getOffset(), r.getMaxAddress().getOffset() + 1);
                }
            }
        }
    }
}
