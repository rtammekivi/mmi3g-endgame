/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.error;

import java.io.PrintStream;

public interface DumpInfoProvider {
    public String getName();

    public void dump(PrintStream var1, String var2);
}

