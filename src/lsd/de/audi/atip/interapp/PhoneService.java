/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp;

import de.audi.atip.interapp.CallListEntry;

public interface PhoneService {
    public static final int CALLLISTS_SMS = -1;

    public void dialNumber(String var1, String var2, boolean var3);

    public CallListEntry[] getCallListEntries(int var1);

    public void updateReconnectState(boolean var1);

    public boolean isDefaultRingingActive();
}

