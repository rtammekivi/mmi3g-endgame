/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import java.io.StringWriter;

public class InputGainOffsetInfo {
    public int connection;
    public short value;

    public InputGainOffsetInfo() {
        this.connection = 0;
        this.value = 0;
    }

    public InputGainOffsetInfo(int n, short s) {
        this.connection = n;
        this.value = s;
    }

    public int getConnection() {
        return this.connection;
    }

    public short getValue() {
        return this.value;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("InputGainOffsetInfo(");
        stringWriter.write(String.valueOf(this.connection));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.value));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

