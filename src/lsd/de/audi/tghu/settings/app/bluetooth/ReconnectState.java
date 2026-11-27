/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

public class ReconnectState {
    private long state;

    synchronized void setReconnectState(long l) {
        this.state = l;
    }

    public synchronized boolean isReconnecting() {
        if (this.state > 0L) {
            return true;
        }
        return false;
    }
}

