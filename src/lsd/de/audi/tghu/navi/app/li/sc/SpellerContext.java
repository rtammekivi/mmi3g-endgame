/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li.sc;

import de.audi.tghu.navi.app.li.sc.SpellerContextManager;

public class SpellerContext {
    private final int contextID;

    public SpellerContext(int n) {
        this.contextID = n;
        this.reset();
    }

    public int getContextID() {
        return this.contextID;
    }

    public String toString() {
        return SpellerContextManager.contextIDToString(this.contextID);
    }

    public void reset() {
    }

    public String printStatus() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(this).append('\n');
        stringBuffer.append("status n/a10");
        return stringBuffer.toString();
    }
}

