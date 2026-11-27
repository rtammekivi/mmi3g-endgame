/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi;

public interface JDSIAnalysis {
    public long getInitTime();

    public long getInitDelay();

    public long getStartTime();

    public long getStartDelay();

    public String getMessage(int var1);

    public String toString();

    public String[] getLogEntries();

    public String[] getActiveServiceAdapters();

    public String[] getActiveServiceListeners();
}

