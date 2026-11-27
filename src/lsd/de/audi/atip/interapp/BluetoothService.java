/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.interapp;

public interface BluetoothService {
    public String[] getBthsDevices();

    public void updateTelMode(int var1);

    public void searchForMobiles();

    public void abortReconnect();

    public void activateBluetooth();

    public void setTelSwitchedOn(boolean var1);

    public void setNADAvailable(boolean var1);

    public void setCallStateIdle(boolean var1);
}

