/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class SurroundLevelInfo {
    public int connection;
    public short level;

    public SurroundLevelInfo() {
        this.connection = 0;
        this.level = 0;
    }

    public SurroundLevelInfo(int n, short s) {
        this.connection = n;
        this.level = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public short getLevel() {
        return this.level;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SurroundLevelInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.level));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

