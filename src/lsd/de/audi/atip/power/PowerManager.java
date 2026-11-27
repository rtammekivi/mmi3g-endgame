/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.power;

import de.audi.atip.power.PowerStatistics;

public interface PowerManager {
    public void setDeviceInterface(Object var1);

    public void processEvent(int var1);

    public String getPowerStateNameById(int var1);

    public PowerStatistics getPowerStatistics();

    public void checkInitialPowerStateValidity();

    public void setExtendedPowerState(int var1);

    public void displayButtonTyped();

    public void setHMIReady();
}

