import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import java.util.TreeSet;

public class FindFunctions extends GhidraScript {
    private Memory mem;
    private AddressSet text;

    private int word(Address a) {
        try {
            return mem.getShort(a) & 0xffff;
        } catch (Exception e) {
            return 0;
        }
    }

    private static boolean prologue(int w) {
        int m = (w >> 4) & 0xf;
        return w == 0x4f22 || ((w & 0xff0f) == 0x2f06 && m >= 8 && m <= 14);
    }

    private TreeSet<Address> pcRelativeCallTargets() throws Exception {
        TreeSet<Address> targets = new TreeSet<>();
        for (var range : text) {
            Address a = range.getMinAddress();
            if (a.getOffset() % 2 != 0) {
                a = a.add(1);
            }
            for (; a.compareTo(range.getMaxAddress()) < 0; a = a.add(2)) {
                int w = word(a);
                if ((w & 0xf0ff) != 0x0003 && (w & 0xf0ff) != 0x0023) {
                    continue;
                }
                int rn = (w >> 8) & 0xf;
                for (int back = 2; back <= 16; back += 2) {
                    Address p = a.subtract(back);
                    if (!text.contains(p)) {
                        break;
                    }
                    int pw = word(p);
                    if ((pw & 0xf000) == 0xd000 && ((pw >> 8) & 0xf) == rn) {
                        long lit = ((p.getOffset() & ~3L) + 4 + (pw & 0xff) * 4L);
                        Address la = p.getNewAddress(lit);
                        if (!mem.contains(la)) {
                            break;
                        }
                        long t;
                        try {
                            t = (mem.getInt(la) + a.getOffset() + 4) & 0xffffffffL;
                        } catch (Exception e) {
                            break;
                        }
                        Address ta = a.getNewAddress(t);
                        if (t % 2 == 0 && text.contains(ta)) {
                            targets.add(ta);
                        }
                        break;
                    }
                    if ((pw & 0xf000) == 0xe000 && ((pw >> 8) & 0xf) == rn) {
                        break;
                    }
                }
            }
        }
        return targets;
    }

    private boolean make(Address a, FunctionManager fm) {
        if (fm.getFunctionContaining(a) != null || getDataAt(a) != null) {
            return false;
        }
        disassemble(a);
        return createFunction(a, null) != null;
    }

    private long strayInstructions(FunctionManager fm) {
        long n = 0;
        for (Instruction i : currentProgram.getListing().getInstructions(text, true)) {
            if (fm.getFunctionContaining(i.getAddress()) == null) {
                n++;
            }
        }
        return n;
    }

    @Override
    protected void run() throws Exception {
        mem = currentProgram.getMemory();
        FunctionManager fm = currentProgram.getFunctionManager();
        text = new AddressSet();
        for (MemoryBlock b : mem.getBlocks()) {
            if (b.isExecute() && b.isInitialized() && !b.getName().contains("plt")) {
                text.add(b.getStart(), b.getEnd());
            }
        }
        long strayBefore = strayInstructions(fm);
        int fromCalls = 0;
        for (Address t : pcRelativeCallTargets()) {
            if (make(t, fm)) {
                fromCalls++;
            }
        }
        int fromPrologues = 0;
        for (int pass = 0; pass < 3; pass++) {
            int before = fromPrologues;
            AddressSet covered = new AddressSet();
            for (Function f : fm.getFunctions(true)) {
                covered.add(f.getBody());
            }
            for (var range : text.subtract(covered)) {
                Address a = range.getMinAddress();
                if (a.getOffset() % 2 != 0) {
                    a = a.add(1);
                }
                for (; a.compareTo(range.getMaxAddress()) < 0; a = a.add(2)) {
                    if (prologue(word(a)) && make(a, fm)) {
                        fromPrologues++;
                        Function f = fm.getFunctionAt(a);
                        Address end = f.getBody().getMaxAddress();
                        if (end.compareTo(range.getMaxAddress()) >= 0) {
                            break;
                        }
                        a = end.getOffset() % 2 == 0 ? end : end.subtract(1);
                    }
                }
            }
            if (fromPrologues == before) {
                break;
            }
        }
        println("FindFunctions: " + fromCalls + " from bsrf/braf targets, " + fromPrologues
                + " from prologues; instructions outside functions " + strayBefore + " -> "
                + strayInstructions(fm));
    }
}
