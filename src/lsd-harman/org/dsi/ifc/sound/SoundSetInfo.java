/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class SoundSetInfo {
    public int connection;
    public int set;

    public SoundSetInfo() {
        this.connection = 0;
        this.set = 0;
    }

    public SoundSetInfo(int n, int n2) {
        this.connection = n;
        this.set = n2;
    }

    public int getConnection() {
        return this.connection;
    }

    public int getSet() {
        return this.set;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SoundSetInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.set));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

