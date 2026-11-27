/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class FaderInfo {
    public int connection;
    public short fader;

    public FaderInfo() {
        this.connection = 0;
        this.fader = 0;
    }

    public FaderInfo(int n, short s) {
        this.connection = n;
        this.fader = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public short getFader() {
        return this.fader;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("FaderInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fader));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

