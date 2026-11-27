/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sds;

public interface SDSApplication {
    public int[] getCommands();

    public void processCommand(int var1, String var2, String var3);

    public void sessionEnded();

    public void pttTyped();

    public boolean isPTTBlocked();

    public String getStatus(int var1);
}

