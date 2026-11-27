/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp;

public interface ADBHMIAppService {
    public static final String ADB_SERVICE_APP_NAME = "AddressBookInterHMIAppService";

    public void btDeviceConnected(String var1, String var2);

    public void openEntryForEditing(long var1);

    public void updateCallListStatus(boolean[] var1);

    public void routeCalculationFinished();
}

