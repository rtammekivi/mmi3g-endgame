/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class VolumeInfo {
    public int connection;
    public short volume;

    public VolumeInfo() {
        this.connection = 0;
        this.volume = 0;
    }

    public VolumeInfo(int n, short s) {
        this.connection = n;
        this.volume = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public short getVolume() {
        return this.volume;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("VolumeInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.volume));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

