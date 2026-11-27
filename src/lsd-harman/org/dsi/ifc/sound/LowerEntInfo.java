/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class LowerEntInfo {
    public int connection;
    public int entType;
    public short volume;

    public LowerEntInfo() {
        this.connection = 0;
        this.entType = 0;
        this.volume = 0;
    }

    public LowerEntInfo(int n, int n2, short s) {
        this.connection = n;
        this.entType = n2;
        this.volume = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public int getEntType() {
        return this.entType;
    }

    public short getVolume() {
        return this.volume;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("LowerEntInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.entType));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.volume));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

