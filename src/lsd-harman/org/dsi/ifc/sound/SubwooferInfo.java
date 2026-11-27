/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class SubwooferInfo {
    public int connection;
    public short subwoofer;

    public SubwooferInfo() {
        this.connection = 0;
        this.subwoofer = 0;
    }

    public SubwooferInfo(int n, short s) {
        this.connection = n;
        this.subwoofer = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public short getSubwoofer() {
        return this.subwoofer;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("SubwooferInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.subwoofer));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

