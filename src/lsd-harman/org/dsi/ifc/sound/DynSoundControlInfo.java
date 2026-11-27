/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class DynSoundControlInfo {
    public int connection;
    public short level;

    public DynSoundControlInfo() {
        this.connection = 0;
        this.level = 0;
    }

    public DynSoundControlInfo(int n, short s) {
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
        stringWriter.write("DynSoundControlInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.level));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

