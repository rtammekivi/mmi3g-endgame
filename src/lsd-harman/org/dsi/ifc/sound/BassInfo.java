/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class BassInfo {
    public int connection;
    public short bass;

    public BassInfo() {
        this.connection = 0;
        this.bass = 0;
    }

    public BassInfo(int n, short s) {
        this.connection = n;
        this.bass = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public short getBass() {
        return this.bass;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("BassInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.bass));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

