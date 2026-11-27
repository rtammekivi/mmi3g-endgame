/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class TrebleInfo {
    public int connection;
    public short treble;

    public TrebleInfo() {
        this.connection = 0;
        this.treble = 0;
    }

    public TrebleInfo(int n, short s) {
        this.connection = n;
        this.treble = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public short getTreble() {
        return this.treble;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("TrebleInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.treble));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

