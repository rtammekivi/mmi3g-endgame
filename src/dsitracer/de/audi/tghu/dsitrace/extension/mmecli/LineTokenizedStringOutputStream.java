/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.extension.mmecli;

import de.audi.tghu.dsitrace.extension.mmecli.IMessageLineHandler;
import java.io.IOException;
import java.io.OutputStream;
import java.io.UnsupportedEncodingException;

public class LineTokenizedStringOutputStream
extends OutputStream {
    protected byte[] buf;
    protected int count;
    protected IMessageLineHandler handler;

    public LineTokenizedStringOutputStream(IMessageLineHandler iMessageLineHandler) {
        this.buf = new byte[1024];
        this.handler = iMessageLineHandler;
    }

    public LineTokenizedStringOutputStream(int n, IMessageLineHandler iMessageLineHandler) {
        if (n >= 0) {
            this.buf = new byte[n];
        }
        else {
            throw new IllegalArgumentException("invalid buffer size");
        }
        this.handler = iMessageLineHandler;
    }

    public void close() throws IOException {
        super.close();
        this.handler.handleFlush();
    }

    public void flush() throws IOException {
        this.handler.handleFlush();
    }

    private void expand(int n) {
        if (this.count + n <= this.buf.length) {
            return;
        }
        byte[] byArray = new byte[(this.count + n) * 2];
        System.arraycopy(this.buf, 0, byArray, 0, this.count);
        this.buf = byArray;
    }

    public synchronized void reset() {
        this.count = 0;
    }

    public int size() {
        return this.count;
    }

    public synchronized byte[] toByteArray() {
        byte[] byArray = new byte[this.count];
        System.arraycopy(this.buf, 0, byArray, 0, this.count);
        return byArray;
    }

    public String toString() {
        return new String(this.buf, 0, this.count);
    }

    public String toString(String string) throws UnsupportedEncodingException {
        return new String(this.buf, 0, this.count, string);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public synchronized void write(byte[] byArray, int n, int n2) {
        if (this.buf == null) {
            return;
        }
        if (byArray != null) {
            if (0 <= n && n <= byArray.length && 0 <= n2 && n2 <= byArray.length - n) {
                this.expand(n2);
                int n3 = this.count;
                System.arraycopy(byArray, n, this.buf, n3, n2);
                this.count += n2;
                this.scanBuffer(n3, n2);
            }
            else {
                throw new ArrayIndexOutOfBoundsException();
            }
        }
        else {
            throw new NullPointerException();
        }
    }

    /** @deprecated */
    public synchronized void write(int n) {
        try {
            this.buf[this.count] = (byte)n;
            ++this.count;
        }
        catch (IndexOutOfBoundsException indexOutOfBoundsException) {
            this.expand(1);
            this.buf[this.count++] = (byte)n;
        }
        catch (NullPointerException nullPointerException) {
            // empty catch block
        }
    }

    private void scanBuffer(int n, int n2) {
        int n3 = n + n2;
        int i = n;
        int n4 = 0;
        for (; i < n3; ++i) {
            byte by = this.buf[i];
            if (by == 10) {
                String string = new String(this.buf, n4, i - n4);
                n4 = i + 1;
                this.handler.handleMessageLine(string);
            }
        }
        if (n4 > 0) {
            if (n4 < this.count) {
                System.arraycopy(this.buf, n4, this.buf, 0, this.count - n4);
                this.count -= n4;
            } else {
                this.count = 0;
            }
        }
    }
}

