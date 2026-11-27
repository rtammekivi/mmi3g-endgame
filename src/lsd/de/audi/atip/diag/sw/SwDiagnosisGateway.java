/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.diag.sw;

public interface SwDiagnosisGateway {
    public static final int ID_WAVEPLAYER = 666;

    public int getId();

    public String[] getKeys();

    public String getName();

    public Object getValue(String var1);

    public String[] getCommands();

    public int processCommand(String var1, Object var2);
}

