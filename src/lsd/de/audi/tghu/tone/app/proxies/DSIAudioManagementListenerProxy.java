/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app.proxies;

import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;

public class DSIAudioManagementListenerProxy
implements DSIAudioManagementListener {
    private DSIAudioManagementListener listener;

    public void registerBackend(DSIAudioManagementListener dSIAudioManagementListener) {
        this.listener = dSIAudioManagementListener;
    }

    public void errorConnection(int n, int n2) {
        this.listener.errorConnection(n, n2);
    }

    public void fadedIn(int n) {
        this.listener.fadedIn(n);
    }

    public void pauseConnection(int n) {
        this.listener.pauseConnection(n);
    }

    public void responseActiveConnection(int n, int n2) {
        this.listener.responseActiveConnection(n, n2);
    }

    public void responseActiveEntertainmentConnection(int n, int n2) {
        this.listener.responseActiveEntertainmentConnection(n, n2);
    }

    public void startConnection(int n) {
        this.listener.startConnection(n);
    }

    public void stopConnection(int n) {
        this.listener.stopConnection(n);
    }

    public void updateAMAvailable(boolean bl, int n) {
        this.listener.updateAMAvailable(bl, n);
    }

    public void asyncException(int n, String string, int n2) {
        this.listener.asyncException(n, string, n2);
    }

    public String toString() {
        return "DSIAudioManagementListenerProxy";
    }
}

