/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class BalanceInfo {
    public int connection;
    public short balance;

    public BalanceInfo() {
        this.connection = 0;
        this.balance = 0;
    }

    public BalanceInfo(int n, short s) {
        this.connection = n;
        this.balance = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public short getBalance() {
        return this.balance;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("BalanceInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.balance));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

