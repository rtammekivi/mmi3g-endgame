/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine;

import de.audi.atip.error.DumpInfoProvider;
import java.io.PrintStream;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Iterator;
import java.util.Map;

public class SMMInfoProvider
implements DumpInfoProvider {
    private Map smmInfo = new HashMap(20);

    public String getName() {
        return "SMMInfo";
    }

    public void dump(PrintStream printStream, String string) {
        Iterator iterator = this.smmInfo.keySet().iterator();
        while (iterator.hasNext()) {
            String string2 = (String)iterator.next();
            printStream.print("SMModule: ");
            printStream.println(string2);
            ArrayList arrayList = (ArrayList)this.smmInfo.get(string2);
            for (int i = 0; i < arrayList.size(); ++i) {
                printStream.print("    ");
                printStream.println(arrayList.get(i));
            }
        }
    }

    synchronized void addSMM(String string) {
        this.smmInfo.put(string, new ArrayList());
    }

    synchronized void addSMMInfo(String string, String string2) {
        ArrayList arrayList = (ArrayList)this.smmInfo.get(string);
        if (arrayList != null) {
            arrayList.add("" + System.currentTimeMillis() + " " + string2);
        }
    }
}

