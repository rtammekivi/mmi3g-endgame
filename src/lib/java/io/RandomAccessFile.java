/*
 * Decompiled with CFR 0.152.
 */
package java.io;

import com.ibm.oti.util.Msg;
import com.ibm.oti.util.Util;
import java.io.DataInput;
import java.io.DataOutput;
import java.io.EOFException;
import java.io.File;
import java.io.FileDescriptor;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.UTFDataFormatException;

public class RandomAccessFile
implements DataInput,
DataOutput {
    private static final int WRITABLE = 1;
    FileDescriptor fd;

    static {
        RandomAccessFile.oneTimeInitialization();
    }

    private static native void oneTimeInitialization();

    public RandomAccessFile(File file, String string) throws FileNotFoundException {
        if (string.equals("r") || string.equals("rw")) {
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkRead(file.getPath());
                if (!string.equals("r")) {
                    securityManager.checkWrite(file.getPath());
                }
            }
            this.fd = new FileDescriptor();
            if (this.openImpl2(file.properPath(true), this.getOptions(string)) != 0) {
                throw new FileNotFoundException(file.getPath());
            }
        } else {
            throw new IllegalArgumentException(Msg.getString("K0081"));
        }
    }

    public RandomAccessFile(String string, String string2) throws FileNotFoundException {
        if (string2.equals("r") || string2.equals("rw")) {
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkRead(string);
                if (!string2.equals("r")) {
                    securityManager.checkWrite(string);
                }
            }
            this.fd = new FileDescriptor();
            File file = new File(string);
            if (this.openImpl2(file.properPath(true), this.getOptions(string2)) != 0) {
                throw new FileNotFoundException(string);
            }
        } else {
            throw new IllegalArgumentException(Msg.getString("K0081"));
        }
    }

    private int getOptions(String string) {
        int n = 0;
        if (!string.equals("r")) {
            n |= 1;
        }
        return n;
    }

    public void close() throws IOException {
        this.closeImpl();
    }

    private native void closeImpl() throws IOException;

    public final FileDescriptor getFD() throws IOException {
        return this.fd;
    }

    public native long getFilePointer() throws IOException;

    public native long length() throws IOException;

    private native int openImpl2(byte[] var1, int var2);

    public int read() throws IOException {
        if (this.fd != null) {
            return this.readByteImpl(this.fd.descriptor);
        }
        throw new IOException();
    }

    private native int readByteImpl(long var1) throws IOException;

    public int read(byte[] byArray) throws IOException {
        return this.read(byArray, 0, byArray.length);
    }

    public int read(byte[] byArray, int n, int n2) throws IOException {
        if (this.fd != null) {
            return this.readImpl(byArray, n, n2, this.fd.descriptor);
        }
        throw new IOException();
    }

    private native int readImpl(byte[] var1, int var2, int var3, long var4) throws IOException;

    public final boolean readBoolean() throws IOException {
        int n = this.read();
        if (n >= 0) {
            return n != 0;
        }
        throw new EOFException();
    }

    public final byte readByte() throws IOException {
        int n = this.read();
        if (n >= 0) {
            return (byte)n;
        }
        throw new EOFException();
    }

    public final char readChar() throws IOException {
        byte[] byArray = new byte[2];
        if (this.read(byArray, 0, byArray.length) == byArray.length) {
            return (char)(((byArray[0] & 0xFF) << 8) + (byArray[1] & 0xFF));
        }
        throw new EOFException();
    }

    public final double readDouble() throws IOException {
        return Double.longBitsToDouble(this.readLong());
    }

    public final float readFloat() throws IOException {
        return Float.intBitsToFloat(this.readInt());
    }

    public final void readFully(byte[] byArray) throws IOException {
        this.readFully(byArray, 0, byArray.length);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    public final void readFully(byte[] byArray, int n, int n2) throws IOException {
        if (byArray == null) throw new NullPointerException(Msg.getString("K0047"));
        if (n < 0 || n > byArray.length || n2 < 0 || n2 > byArray.length - n) throw new IndexOutOfBoundsException();
        while (n2 > 0) {
            int n3 = this.read(byArray, n, n2);
            if (n3 < 0) throw new EOFException();
            n += n3;
            n2 -= n3;
        }
    }

    public final int readInt() throws IOException {
        byte[] byArray = new byte[4];
        if (this.read(byArray, 0, byArray.length) == byArray.length) {
            return ((byArray[0] & 0xFF) << 24) + ((byArray[1] & 0xFF) << 16) + ((byArray[2] & 0xFF) << 8) + (byArray[3] & 0xFF);
        }
        throw new EOFException();
    }

    public final String readLine() throws IOException {
        StringBuffer stringBuffer = new StringBuffer(80);
        boolean bl = false;
        long l = 0L;
        block5: while (true) {
            int n = this.read();
            switch (n) {
                case -1: {
                    return stringBuffer.length() != 0 ? stringBuffer.toString() : null;
                }
                case 13: {
                    if (bl) {
                        this.seek(l);
                        return stringBuffer.toString();
                    }
                    bl = true;
                    l = this.getFilePointer();
                    continue block5;
                }
                case 10: {
                    return stringBuffer.toString();
                }
            }
            if (bl) {
                this.seek(l);
                return stringBuffer.toString();
            }
            stringBuffer.append((char)n);
        }
    }

    public final long readLong() throws IOException {
        byte[] byArray = new byte[8];
        if (this.read(byArray, 0, byArray.length) == byArray.length) {
            return ((long)(((byArray[0] & 0xFF) << 24) + ((byArray[1] & 0xFF) << 16) + ((byArray[2] & 0xFF) << 8) + (byArray[3] & 0xFF)) << 32) + ((long)(byArray[4] & 0xFF) << 24) + (long)((byArray[5] & 0xFF) << 16) + (long)((byArray[6] & 0xFF) << 8) + (long)(byArray[7] & 0xFF);
        }
        throw new EOFException();
    }

    public final short readShort() throws IOException {
        byte[] byArray = new byte[2];
        if (this.read(byArray, 0, byArray.length) == byArray.length) {
            return (short)(((byArray[0] & 0xFF) << 8) + (byArray[1] & 0xFF));
        }
        throw new EOFException();
    }

    public final int readUnsignedByte() throws IOException {
        int n = this.read();
        if (n >= 0) {
            return n;
        }
        throw new EOFException();
    }

    public final int readUnsignedShort() throws IOException {
        byte[] byArray = new byte[2];
        if (this.read(byArray, 0, byArray.length) == byArray.length) {
            return ((byArray[0] & 0xFF) << 8) + (byArray[1] & 0xFF);
        }
        throw new EOFException();
    }

    public final String readUTF() throws IOException {
        int n = this.readUnsignedShort();
        if (n == 0) {
            return new String();
        }
        byte[] byArray = new byte[n];
        if (this.read(byArray, 0, byArray.length) == byArray.length) {
            return Util.convertFromUTF8(byArray, 0, n);
        }
        throw new EOFException();
    }

    public native void seek(long var1) throws IOException;

    public void setLength(long l) throws IOException {
        this.setLengthImpl(l);
    }

    private native void setLengthImpl(long var1) throws IOException;

    public int skipBytes(int n) throws IOException {
        if (n > 0) {
            long l;
            long l2 = this.getFilePointer();
            int n2 = (int)(l2 + (long)n > (l = this.length()) ? l - l2 : (long)n);
            this.seek(l2 + (long)n2);
            return n2;
        }
        return 0;
    }

    public void write(byte[] byArray) throws IOException {
        this.write(byArray, 0, byArray.length);
    }

    public void write(byte[] byArray, int n, int n2) throws IOException {
        if (this.fd == null) {
            throw new IOException();
        }
        this.writeImpl(byArray, n, n2, this.fd.descriptor);
    }

    private native void writeImpl(byte[] var1, int var2, int var3, long var4) throws IOException;

    public void write(int n) throws IOException {
        if (this.fd == null) {
            throw new IOException();
        }
        this.writeByteImpl(n, this.fd.descriptor);
    }

    private native void writeByteImpl(int var1, long var2) throws IOException;

    public final void writeBoolean(boolean bl) throws IOException {
        this.write(bl ? 1 : 0);
    }

    public final void writeByte(int n) throws IOException {
        this.write(n & 0xFF);
    }

    public final void writeBytes(String string) throws IOException {
        byte[] byArray = new byte[string.length()];
        int n = 0;
        while (n < string.length()) {
            byArray[n] = (byte)(string.charAt(n) & 0xFF);
            ++n;
        }
        this.write(byArray);
    }

    public final void writeChar(int n) throws IOException {
        byte[] byArray = new byte[]{(byte)(n >> 8), (byte)n};
        this.write(byArray, 0, byArray.length);
    }

    public final void writeChars(String string) throws IOException {
        byte[] byArray = new byte[string.length() << 1];
        int n = 0;
        while (n < string.length()) {
            int n2 = n == 0 ? n : n << 1;
            byArray[n2] = (byte)(string.charAt(n) >> 8 & 0xFF);
            byArray[n2 + 1] = (byte)(string.charAt(n) & 0xFF);
            ++n;
        }
        this.write(byArray);
    }

    public final void writeDouble(double d) throws IOException {
        this.writeLong(Double.doubleToLongBits(d));
    }

    public final void writeFloat(float f) throws IOException {
        this.writeInt(Float.floatToIntBits(f));
    }

    public final void writeInt(int n) throws IOException {
        byte[] byArray = new byte[]{(byte)(n >> 24), (byte)(n >> 16), (byte)(n >> 8), (byte)n};
        this.write(byArray, 0, byArray.length);
    }

    public final void writeLong(long l) throws IOException {
        byte[] byArray = new byte[8];
        int n = (int)(l >> 32);
        byArray[0] = (byte)(n >> 24);
        byArray[1] = (byte)(n >> 16);
        byArray[2] = (byte)(n >> 8);
        byArray[3] = (byte)n;
        byArray[4] = (byte)(l >> 24);
        byArray[5] = (byte)(l >> 16);
        byArray[6] = (byte)(l >> 8);
        byArray[7] = (byte)l;
        this.write(byArray, 0, byArray.length);
    }

    public final void writeShort(int n) throws IOException {
        this.writeChar(n);
    }

    public final void writeUTF(String string) throws IOException {
        byte[] byArray;
        int n;
        int n2 = 0;
        int n3 = string.length();
        int n4 = 0;
        while (n4 < n3) {
            n = string.charAt(n4);
            n2 = n > 0 && n <= 127 ? ++n2 : (n <= 2047 ? (n2 += 2) : (n2 += 3));
            ++n4;
        }
        if (n2 <= 65535) {
            byArray = new byte[n2 + 2];
            n = 2;
            int n5 = 0;
            while (n5 < n3) {
                char c = string.charAt(n5);
                if (c > '\u0000' && c <= '\u007f') {
                    byArray[n++] = (byte)c;
                } else if (c <= '\u07ff') {
                    byArray[n++] = (byte)(0xC0 | 0x1F & c >> 6);
                    byArray[n++] = (byte)(0x80 | 0x3F & c);
                } else {
                    byArray[n++] = (byte)(0xE0 | 0xF & c >> 12);
                    byArray[n++] = (byte)(0x80 | 0x3F & c >> 6);
                    byArray[n++] = (byte)(0x80 | 0x3F & c);
                }
                ++n5;
            }
        } else {
            throw new UTFDataFormatException(Msg.getString("K0068"));
        }
        byArray[0] = (byte)(n2 >> 8);
        byArray[1] = (byte)n2;
        this.write(byArray);
    }
}

