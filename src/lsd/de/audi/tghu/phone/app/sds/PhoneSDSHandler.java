/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app.sds;

import de.audi.atip.sds.SDSApplication;
import de.audi.atip.sds.SDSService;

public interface PhoneSDSHandler
extends SDSApplication {
    public void handleNumberDialResult(int var1, boolean var2);

    public void clearNumberSequence();

    public void clearPINSequence();

    public void matchTextWithPINSequence(String var1);

    public void matchTextWithNumberSequence(String var1);

    public void resetVideoContext();

    public void setSDSService(SDSService var1);

    public void unsetSDSService();

    public void adbChanged();

    public void pauseSDS();

    public void resumeSDS(boolean var1);

    public void silentAbort();

    public boolean isPTTBlocked();
}

