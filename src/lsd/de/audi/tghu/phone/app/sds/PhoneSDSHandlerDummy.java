/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sds;

import de.audi.atip.sds.SDSService;
import de.audi.tghu.phone.app.sds.PhoneSDSHandler;

public class PhoneSDSHandlerDummy
implements PhoneSDSHandler {
    public int[] getCommands() {
        return null;
    }

    public boolean isPTTBlocked() {
        return false;
    }

    public void processCommand(int n, String string, String string2) {
    }

    public void pttTyped() {
    }

    public void sessionEnded() {
    }

    public void adbChanged() {
    }

    public void clearNumberSequence() {
    }

    public void clearPINSequence() {
    }

    public void matchTextWithNumberSequence(String string) {
    }

    public void matchTextWithPINSequence(String string) {
    }

    public void pauseSDS() {
    }

    public void resumeSDS(boolean bl) {
    }

    public void setSDSService(SDSService sDSService) {
    }

    public void silentAbort() {
    }

    public void unsetSDSService() {
    }

    public String getStatus(int n) {
        return null;
    }

    public void handleNumberDialResult(int n, boolean bl) {
    }

    public void resetVideoContext() {
    }
}

