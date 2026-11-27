// 
// Decompiled by Procyon v0.6.0
// 

package java.io;

import com.ibm.oti.util.Util;
import com.ibm.oti.util.Msg;
import com.ibm.oti.vm.VM;

public class DataInputStream extends FilterInputStream implements DataInput
{
    static final int MAX_BUF_SIZE = 8192;
    private static final boolean useNative;
    static boolean useShared;
    static byte[] byteBuf;
    static char[] charBuf;
    
    static {
        useNative = VM.useNatives();
        DataInputStream.useShared = true;
        DataInputStream.byteBuf = new byte[0];
        DataInputStream.charBuf = new char[0];
    }
    
    public DataInputStream(final InputStream inputStream) {
        super(inputStream);
    }
    
    public final int read(final byte[] array) throws IOException {
        return super.in.read(array, 0, array.length);
    }
    
    public final int read(final byte[] array, final int n, final int n2) throws IOException {
        return super.in.read(array, n, n2);
    }
    
    public final boolean readBoolean() throws IOException {
        final int read = super.in.read();
        if (read >= 0) {
            return read != 0;
        }
        throw new EOFException();
    }
    
    public final byte readByte() throws IOException {
        final int read = super.in.read();
        if (read >= 0) {
            return (byte)read;
        }
        throw new EOFException();
    }
    
    public final char readChar() throws IOException {
        final int read = super.in.read();
        final int read2 = super.in.read();
        if ((read | read2) >= 0) {
            return (char)((read << 8) + read2);
        }
        throw new EOFException();
    }
    
    public final double readDouble() throws IOException {
        return Double.longBitsToDouble(this.readLong());
    }
    
    public final float readFloat() throws IOException {
        return Float.intBitsToFloat(this.readInt());
    }
    
    public final void readFully(final byte[] array) throws IOException {
        this.readFully(array, 0, array.length);
    }
    
    public final void readFully(final byte[] array, int n, int i) throws IOException {
        if (array == null) {
            throw new NullPointerException(Msg.getString("K0047"));
        }
        if (n >= 0 && n <= array.length && i >= 0 && i <= array.length - n) {
            while (i > 0) {
                final int read = super.in.read(array, n, i);
                if (read < 0) {
                    throw new EOFException();
                }
                n += read;
                i -= read;
            }
            return;
        }
        throw new IndexOutOfBoundsException();
    }
    
    public final int readInt() throws IOException {
        final int read = super.in.read();
        final int read2 = super.in.read();
        final int read3 = super.in.read();
        final int read4 = super.in.read();
        if ((read | read2 | read3 | read4) >= 0) {
            return (read << 24) + (read2 << 16) + (read3 << 8) + read4;
        }
        throw new EOFException();
    }
    
    public final String readLine() throws IOException {
        StringBuffer stringBuffer = new StringBuffer(80);
        boolean bl = false;
        block7: while (true) {
            int n = this.in.read();
            switch (n) {
                case -1: {
                    if (stringBuffer.length() == 0 && !bl) {
                        return null;
                    }
                    return stringBuffer.toString();
                }
                case 13: {
                    if (bl) {
                        ((PushbackInputStream)this.in).unread(n);
                        return stringBuffer.toString();
                    }
                    bl = true;
                    if (this.in.getClass() == PushbackInputStream.class) continue block7;
                    this.in = new PushbackInputStream(this.in);
                    continue block7;
                }
                case 10: {
                    return stringBuffer.toString();
                }
            }
            if (bl) {
                ((PushbackInputStream)this.in).unread(n);
                return stringBuffer.toString();
            }
            stringBuffer.append((char)n);
        }
    }
    
    public final long readLong() throws IOException {
        final int int1 = this.readInt();
        final int read = super.in.read();
        final int read2 = super.in.read();
        final int read3 = super.in.read();
        final int read4 = super.in.read();
        if ((read | read2 | read3 | read4) >= 0) {
            return ((long)int1 << 32) + ((long)read << 24) + (read2 << 16) + (read3 << 8) + read4;
        }
        throw new EOFException();
    }
    
    public final short readShort() throws IOException {
        final int read = super.in.read();
        final int read2 = super.in.read();
        if ((read | read2) >= 0) {
            return (short)((read << 8) + read2);
        }
        throw new EOFException();
    }
    
    public final int readUnsignedByte() throws IOException {
        final int read = super.in.read();
        if (read >= 0) {
            return read;
        }
        throw new EOFException();
    }
    
    public final int readUnsignedShort() throws IOException {
        final int read = super.in.read();
        final int read2 = super.in.read();
        if ((read | read2) >= 0) {
            return (read << 8) + read2;
        }
        throw new EOFException();
    }
    
    public final String readUTF() throws IOException {
        return this.decodeUTF(this.readUnsignedShort());
    }
    
    String decodeUTF(final int n) throws IOException {
        char[] charBuf = null;
        boolean b = true;
        if (n <= 8192 && DataInputStream.useShared) {
            synchronized (DataInputStream.byteBuf) {
                if (DataInputStream.useShared) {
                    DataInputStream.useShared = false;
                    b = false;
                }
            }
        }
        byte[] byteBuf;
        if (b) {
            byteBuf = new byte[n];
            if (!DataInputStream.useNative) {
                charBuf = new char[n];
            }
        }
        else {
            if (DataInputStream.byteBuf.length < n) {
                DataInputStream.byteBuf = new byte[n];
            }
            if (!DataInputStream.useNative && DataInputStream.charBuf.length < n) {
                DataInputStream.charBuf = new char[n];
            }
            byteBuf = DataInputStream.byteBuf;
            charBuf = DataInputStream.charBuf;
        }
        this.readFully(byteBuf, 0, n);
        String s;
        if (DataInputStream.useNative) {
            s = Util.convertFromUTF8(byteBuf, 0, n);
        }
        else {
            s = Util.convertUTF8WithBuf(byteBuf, charBuf, 0, n);
        }
        if (!b) {
            DataInputStream.useShared = true;
        }
        return s;
    }
    
    public static final String readUTF(final DataInput dataInput) throws IOException {
        return dataInput.readUTF();
    }
    
   	public final int skipBytes(int count) throws IOException {
   		int skipped = 0;
   		long skip;
   		while (skipped < count && (skip = in.skip(count - skipped)) != 0)
   			skipped += skip;
   		if (skipped >= 0)
   			return skipped;
   		throw new EOFException();
   	}
}
