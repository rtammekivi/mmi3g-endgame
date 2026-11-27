/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.appender.ClientAppender;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.OutputStream;

public final class RollingStringBuffer {
    private Object[] values;
    private int[] counts = new int[3];
    private int[] capacities;
    private int currentBuf;
    private int flipCount;
    private static final StringBuffer NULL_STRINGBUFFER = new StringBuffer("null");
    public static final String MARKER = "#";
    private static final int MAX_BLOCK_SIZE = 16384;

    public RollingStringBuffer() {
        this(5000, 10000);
    }

    public RollingStringBuffer(int n, int n2) {
        this.values = new Object[3];
        this.capacities = new int[3];
        this.capacities[0] = n;
        this.capacities[1] = this.capacities[2] = n2 / 2;
        this.values[0] = new char[this.capacities[0]];
        this.values[1] = new char[this.capacities[1]];
        this.values[2] = new char[this.capacities[2]];
    }

    public synchronized int flipCount() {
        return this.flipCount;
    }

    public synchronized void reset() {
        this.flipCount = 0;
        this.currentBuf = 0;
        this.counts[0] = this.counts[1] = this.counts[2] = 0;
    }

    public synchronized int length() {
        return this.counts[0] + this.counts[1] + this.counts[2];
    }

    public synchronized RollingStringBuffer append(Object object) {
        return this.append(String.valueOf(object));
    }

    public synchronized RollingStringBuffer append(String string) {
        if (string == null) {
            string = String.valueOf(string);
        }
        int n = this.counts[this.currentBuf];
        char[] cArray = (char[])this.values[this.currentBuf];
        int n2 = string.length();
        int n3 = n + n2;
        if (n3 > this.capacities[this.currentBuf]) {
            cArray = this.switchBuffer(n2);
            string.getChars(0, n2, cArray, 0);
            this.counts[this.currentBuf] = n2;
        } else {
            string.getChars(0, n2, cArray, n);
            this.counts[this.currentBuf] = n3;
        }
        return this;
    }

    public synchronized RollingStringBuffer append(StringBuffer stringBuffer) {
        if (stringBuffer == null) {
            stringBuffer = NULL_STRINGBUFFER;
        }
        int n = this.counts[this.currentBuf];
        char[] cArray = (char[])this.values[this.currentBuf];
        int n2 = stringBuffer.length();
        int n3 = n + n2;
        if (n3 > this.capacities[this.currentBuf]) {
            cArray = this.switchBuffer(n2);
            stringBuffer.getChars(0, n2, cArray, 0);
            this.counts[this.currentBuf] = n2;
        } else {
            stringBuffer.getChars(0, n2, cArray, n);
            this.counts[this.currentBuf] = n3;
        }
        return this;
    }

    public synchronized RollingStringBuffer append(ITraceEvent iTraceEvent, char c) {
        if (iTraceEvent == null) {
            return this;
        }
        int n = this.counts[this.currentBuf];
        char[] cArray = (char[])this.values[this.currentBuf];
        int n2 = iTraceEvent.length() + 1;
        int n3 = n + n2;
        if (n3 > this.capacities[this.currentBuf]) {
            cArray = this.switchBuffer(n2);
            iTraceEvent.getChars(cArray, 0);
            cArray[n2 - 1] = c;
            this.counts[this.currentBuf] = n2;
        } else {
            iTraceEvent.getChars(cArray, n);
            cArray[n3 - 1] = c;
            this.counts[this.currentBuf] = n3;
        }
        return this;
    }

    public synchronized RollingStringBuffer append(char c) {
        int n = this.counts[this.currentBuf];
        char[] cArray = (char[])this.values[this.currentBuf];
        int n2 = 1;
        int n3 = n + n2;
        if (n3 > this.capacities[this.currentBuf]) {
            cArray = this.switchBuffer(n2);
            cArray[0] = c;
            this.counts[this.currentBuf] = n2;
        } else {
            cArray[n] = c;
            this.counts[this.currentBuf] = n3;
        }
        return this;
    }

    public synchronized RollingStringBuffer append(char[] cArray, int n, int n2) {
        int n3 = this.counts[this.currentBuf];
        char[] cArray2 = (char[])this.values[this.currentBuf];
        int n4 = n3 + n2;
        if (n4 > this.capacities[this.currentBuf]) {
            cArray2 = this.switchBuffer(n2);
            System.arraycopy(cArray, n, cArray2, 0, n2);
            this.counts[this.currentBuf] = n2;
        } else {
            System.arraycopy(cArray, n, cArray2, n3, n2);
            this.counts[this.currentBuf] = n4;
        }
        return this;
    }

    private char[] expandCapacity(char[] cArray, int n) {
        int n2 = (cArray.length + 1) * 2;
        if (n2 < 0) {
            n2 = Integer.MAX_VALUE;
        } else if (n > n2) {
            n2 = n;
        }
        char[] cArray2 = new char[n2];
        return cArray2;
    }

    private char[] switchBuffer(int n) {
        switch (this.currentBuf) {
            case 0: {
                this.currentBuf = 1;
                this.counts[this.currentBuf] = 0;
                char[] cArray = (char[])this.values[this.currentBuf];
                if (n > cArray.length) {
                    cArray = this.expandCapacity(cArray, n);
                    this.values[1] = cArray;
                }
                return cArray;
            }
            case 1: {
                if (this.flipCount > 0) {
                    ++this.flipCount;
                }
                this.currentBuf = 2;
                this.counts[this.currentBuf] = 0;
                char[] cArray = (char[])this.values[this.currentBuf];
                if (n > cArray.length) {
                    cArray = this.expandCapacity(cArray, n);
                    this.values[2] = cArray;
                }
                return cArray;
            }
            case 2: {
                ++this.flipCount;
                this.currentBuf = 1;
                this.counts[this.currentBuf] = 0;
                char[] cArray = (char[])this.values[this.currentBuf];
                if (n > cArray.length) {
                    cArray = this.expandCapacity(cArray, n);
                    this.values[1] = cArray;
                }
                return cArray;
            }
        }
        return null;
    }

    private synchronized String buffer2String(String string) {
        int n = this.counts[0] + this.counts[1] + this.counts[2] + (string != null ? string.length() : 0);
        StringBuffer stringBuffer = new StringBuffer(n);
        stringBuffer.append((char[])this.values[0], 0, this.counts[0]);
        if (string != null && this.flipCount > 0) {
            stringBuffer.append(string);
        }
        if (this.flipCount % 2 == 0) {
            stringBuffer.append((char[])this.values[1], 0, this.counts[1]);
            stringBuffer.append((char[])this.values[2], 0, this.counts[2]);
        } else {
            stringBuffer.append((char[])this.values[2], 0, this.counts[2]);
            stringBuffer.append((char[])this.values[1], 0, this.counts[1]);
        }
        return stringBuffer.toString();
    }

    public String toString() {
        return this.buffer2String(null);
    }

    public String toString(String string) {
        return this.buffer2String(string);
    }

    public synchronized void writeBuffer(DataOutputStream dataOutputStream, boolean bl) throws IOException {
        RollingStringBuffer.writeBlockwise(dataOutputStream, (char[])this.values[0], this.counts[0], 0);
        if (this.flipCount > 0) {
            dataOutputStream.writeUTF("# buffer:flipcount=" + this.flipCount + "\n");
        }
        if (this.flipCount % 2 == 0) {
            RollingStringBuffer.writeBlockwise(dataOutputStream, (char[])this.values[1], this.counts[1], 1);
            RollingStringBuffer.writeBlockwise(dataOutputStream, (char[])this.values[2], this.counts[2], 2);
        } else {
            RollingStringBuffer.writeBlockwise(dataOutputStream, (char[])this.values[2], this.counts[2], 2);
            RollingStringBuffer.writeBlockwise(dataOutputStream, (char[])this.values[1], this.counts[1], 1);
        }
        if (bl) {
            this.flipCount = 0;
            this.currentBuf = 0;
            this.counts[0] = this.counts[1] = this.counts[2] = 0;
        }
    }

    synchronized void writeTraceEventBuffer(OutputStream outputStream, boolean bl) throws IOException {
        RollingStringBuffer.writeTraceEvent(outputStream, (char[])this.values[0], this.counts[0]);
        if (this.flipCount > 0) {
            ClientAppender.sendMessage(outputStream, " TraceBuffer:flipcount=" + this.flipCount, true);
        }
        if (this.flipCount % 2 == 0) {
            RollingStringBuffer.writeTraceEvent(outputStream, (char[])this.values[1], this.counts[1]);
            RollingStringBuffer.writeTraceEvent(outputStream, (char[])this.values[2], this.counts[2]);
        } else {
            RollingStringBuffer.writeTraceEvent(outputStream, (char[])this.values[2], this.counts[2]);
            RollingStringBuffer.writeTraceEvent(outputStream, (char[])this.values[1], this.counts[1]);
        }
        if (bl) {
            this.flipCount = 0;
            this.currentBuf = 0;
            this.counts[0] = this.counts[1] = this.counts[2] = 0;
        }
    }

    public static void writeTraceEvent(OutputStream outputStream, char[] cArray, int n) throws IOException {
        for (int i = 0; i < n; ++i) {
            outputStream.write((byte)cArray[i]);
        }
        outputStream.flush();
    }

    public static void writeBlockwise(DataOutputStream dataOutputStream, char[] cArray, int n, int n2) throws IOException {
        int n3 = n / 16384;
        int n4 = n % 16384;
        for (int i = 0; i < n3; ++i) {
            dataOutputStream.writeUTF("# buffer:" + n2 + ":" + i + ":size=" + 16384 + "\n");
            dataOutputStream.writeUTF(new String(cArray, i * 16384, 16384));
            dataOutputStream.flush();
        }
        dataOutputStream.writeUTF("# buffer:" + n2 + ":" + n3 + ":size=" + n4 + "\n");
        dataOutputStream.writeUTF(new String(cArray, n3 * 16384, n4));
        dataOutputStream.flush();
    }

    public static void writeBufferIsDeactivated(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeUTF("# buffer is deactivated.\n");
        dataOutputStream.flush();
    }
}

