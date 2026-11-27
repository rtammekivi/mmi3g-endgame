/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.ITraceEvent;
import java.io.IOException;
import java.io.OutputStream;
import java.io.Writer;

public final class Buffer
implements ITraceEvent {
    private char[] value;
    private int count;

    public Buffer() {
        this(100);
    }

    public Buffer(int n) {
        this.value = new char[n];
    }

    public Buffer(String string) {
        this(string.length());
        this.append(string);
    }

    public int length() {
        return this.count;
    }

    public int capacity() {
        return this.value.length;
    }

    private void expandCapacity(int n) {
        int n2 = (this.value.length + 1) * 2;
        if (n2 < 0) {
            n2 = Integer.MAX_VALUE;
        } else if (n > n2) {
            n2 = n;
        }
        char[] cArray = new char[n2];
        System.arraycopy(this.value, 0, cArray, 0, this.count);
        this.value = cArray;
    }

    public Buffer append(String string) {
        if (string == null) {
            return this;
        }
        int n = string.length();
        int n2 = this.count + n;
        if (n2 > this.value.length) {
            this.expandCapacity(n2);
        }
        string.getChars(0, n, this.value, this.count);
        this.count = n2;
        return this;
    }

    public Buffer append(char c) {
        int n = this.count + 1;
        if (n > this.value.length) {
            this.expandCapacity(n);
        }
        this.value[this.count++] = c;
        return this;
    }

    public String toString() {
        return new String(this.value, 0, this.count);
    }

    public char[] toCharArray() {
        char[] cArray = new char[this.count];
        System.arraycopy(this.value, 0, cArray, 0, this.count);
        return cArray;
    }

    public void writeTo(Writer writer, String string) throws IOException {
        writer.write(this.value, 0, this.count);
        writer.write(string);
    }

    public void writeBytesTo(OutputStream outputStream) throws IOException {
        for (int i = 0; i < this.count; ++i) {
            outputStream.write((byte)this.value[i]);
        }
    }

    public void getChars(char[] cArray, int n) {
        System.arraycopy(this.value, 0, cArray, n, this.count);
    }
}

