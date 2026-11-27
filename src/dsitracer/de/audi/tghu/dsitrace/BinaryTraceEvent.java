/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.ITraceEvent;
import java.io.IOException;
import java.io.OutputStream;
import java.io.Writer;

public class BinaryTraceEvent
implements ITraceEvent {
    static final byte MARKER = -66;
    private byte[] value = new byte[17];

    public BinaryTraceEvent(int n, int n2, long l) {
        int n3 = 0;
        this.value[n3++] = -66;
        this.value[n3++] = (byte)(n >>> 24 & 0xFF);
        this.value[n3++] = (byte)(n >>> 16 & 0xFF);
        this.value[n3++] = (byte)(n >>> 8 & 0xFF);
        this.value[n3++] = (byte)(n >>> 0 & 0xFF);
        this.value[n3++] = (byte)(n2 >>> 24 & 0xFF);
        this.value[n3++] = (byte)(n2 >>> 16 & 0xFF);
        this.value[n3++] = (byte)(n2 >>> 8 & 0xFF);
        this.value[n3++] = (byte)(n2 >>> 0 & 0xFF);
        this.value[n3++] = (byte)(l >>> 56 & 0xFFL);
        this.value[n3++] = (byte)(l >>> 48 & 0xFFL);
        this.value[n3++] = (byte)(l >>> 40 & 0xFFL);
        this.value[n3++] = (byte)(l >>> 32 & 0xFFL);
        this.value[n3++] = (byte)(l >>> 24 & 0xFFL);
        this.value[n3++] = (byte)(l >>> 16 & 0xFFL);
        this.value[n3++] = (byte)(l >>> 8 & 0xFFL);
        this.value[n3++] = (byte)(l >>> 0 & 0xFFL);
    }

    public void writeTo(Writer writer, String string) throws IOException {
        for (int i = 0; i < this.value.length; ++i) {
            writer.write((char)(this.value[i] & 0xFF));
        }
        writer.write(string);
    }

    public void writeBytesTo(OutputStream outputStream) throws IOException {
        outputStream.write(this.value);
    }

    public void getChars(char[] cArray, int n) {
        for (int i = 0; i < this.value.length; ++i) {
            cArray[n + i] = (char)(this.value[i] & 0xFF);
        }
    }

    public int length() {
        return this.value.length;
    }

    public String toString() {
        char[] cArray = new char[this.value.length];
        this.getChars(cArray, 0);
        return new String(cArray);
    }
}

