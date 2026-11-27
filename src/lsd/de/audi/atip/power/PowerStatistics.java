/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.power;

public interface PowerStatistics {
    public long getBootcount();

    public long getBoottime();

    public int getLastState();

    public int getPreOnState();

    public int getShutdownEvent();

    public int getWakeupEvent();
}

