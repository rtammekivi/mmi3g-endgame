/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.keypanel;

import java.io.StringWriter;

public class EncoderInfo {
    public int keyboardID;
    public int keyIndex;
    public byte incCounter;

    public EncoderInfo() {
        this.keyboardID = 0;
        this.keyIndex = 0;
        this.incCounter = 0;
    }

    public EncoderInfo(int n, int n2, byte by) {
        this.keyboardID = n;
        this.keyIndex = n2;
        this.incCounter = by;
    }

    public int getKeyboardID() {
        return this.keyboardID;
    }

    public int getKeyIndex() {
        return this.keyIndex;
    }

    public byte getIncCounter() {
        return this.incCounter;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("EncoderInfo(");
        stringWriter.write(String.valueOf(this.keyboardID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.keyIndex));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.incCounter));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

