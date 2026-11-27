/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

public class CombiAbstractFrame {
    private boolean updated = false;
    private boolean dsiResponseExcpected = false;

    public synchronized boolean isUpdated() {
        return this.updated;
    }

    public synchronized void setUpdated(boolean bl) {
        this.updated = bl;
    }

    public synchronized boolean isDSIResponseExpected() {
        return this.dsiResponseExcpected;
    }

    public synchronized void setDSIResponseExpected(boolean bl) {
        this.dsiResponseExcpected = bl;
    }
}

