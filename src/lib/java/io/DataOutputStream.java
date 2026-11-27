// 
// Decompiled by Procyon v0.6.0
// 

package java.io;

import com.ibm.oti.util.Msg;

public class DataOutputStream extends FilterOutputStream implements DataOutput
{
    protected int written;
    
    public DataOutputStream(final OutputStream outputStream) {
        super(outputStream);
    }
    
    public void flush() throws IOException {
        super.flush();
    }
    
    public final int size() {
        if (this.written < 0) {
            this.written = Integer.MAX_VALUE;
        }
        return this.written;
    }
    
    public void write(final byte[] array, final int n, final int n2) throws IOException {
        if (array != null) {
            super.out.write(array, n, n2);
            this.written += n2;
            return;
        }
        throw new NullPointerException(Msg.getString("K0047"));
    }
    
    public void write(final int n) throws IOException {
        super.out.write(n);
        ++this.written;
    }
    
    public final void writeBoolean(final boolean b) throws IOException {
        super.out.write(b ? 1 : 0);
        ++this.written;
    }
    
    public final void writeByte(final int n) throws IOException {
        super.out.write(n);
        ++this.written;
    }
    
    public final void writeBytes(final String s) throws IOException {
        final byte[] array = new byte[s.length()];
        for (int i = 0; i < s.length(); ++i) {
            array[i] = (byte)s.charAt(i);
        }
        super.out.write(array);
        this.written += array.length;
    }
    
    public final void writeChar(final int n) throws IOException {
        super.out.write(n >> 8);
        super.out.write(n);
        this.written += 2;
    }
    
    public final void writeChars(final String s) throws IOException {
        final byte[] array = new byte[s.length() << 1];
        for (int i = 0; i < s.length(); ++i) {
            final int n = (i == 0) ? i : (i << 1);
            array[n] = (byte)(s.charAt(i) >> 8);
            array[n + 1] = (byte)s.charAt(i);
        }
        super.out.write(array);
        this.written += array.length;
    }
    
    public final void writeDouble(final double n) throws IOException {
        this.writeLong(Double.doubleToLongBits(n));
    }
    
    public final void writeFloat(final float n) throws IOException {
        this.writeInt(Float.floatToIntBits(n));
    }
    
    public final void writeInt(final int n) throws IOException {
        super.out.write(n >> 24);
        super.out.write(n >> 16);
        super.out.write(n >> 8);
        super.out.write(n);
        this.written += 4;
    }
    
    public final void writeLong(final long n) throws IOException {
        this.writeInt((int)(n >> 32));
        this.writeInt((int)n);
    }
    
    public final void writeShort(final int n) throws IOException {
        this.writeChar(n);
    }
    
    public final void writeUTF(final String s) throws IOException {
        final int length = s.length();
        if (length > 2730) {
            if (length <= 65535) {
                final long countUTFBytes = this.countUTFBytes(s);
                if (countUTFBytes <= 65535L) {
                    this.writeShort((int)countUTFBytes);
                    this.writeUTFBytes(s, countUTFBytes);
                    return;
                }
            }
            throw new UTFDataFormatException(Msg.getString("K0068"));
        }
        final int n = length * 3;
        boolean b = true;
        synchronized (DataInputStream.byteBuf) {
            if (DataInputStream.useShared) {
                DataInputStream.useShared = false;
                b = false;
            }
        }
        byte[] byteBuf;
        if (b) {
            byteBuf = new byte[n];
        }
        else {
            if (DataInputStream.byteBuf.length < n) {
                DataInputStream.byteBuf = new byte[n];
            }
            byteBuf = DataInputStream.byteBuf;
        }
        int n2 = 0;
        for (int i = 0; i < length; ++i) {
            final char char1 = s.charAt(i);
            if (char1 > '\0' && char1 <= '\u007f') {
                byteBuf[n2++] = (byte)char1;
            }
            else if (char1 <= '\u07ff') {
                byteBuf[n2++] = (byte)(0xC0 | (0x1F & char1 >> 6));
                byteBuf[n2++] = (byte)(0x80 | ('?' & char1));
            }
            else {
                byteBuf[n2++] = (byte)(0xE0 | (0xF & char1 >> 12));
                byteBuf[n2++] = (byte)(0x80 | (0x3F & char1 >> 6));
                byteBuf[n2++] = (byte)(0x80 | ('?' & char1));
            }
        }
        this.writeShort(n2);
        this.write(byteBuf, 0, n2);
        if (!b) {
            DataInputStream.useShared = true;
        }
    }
    
    long countUTFBytes(final String s) {
        int n = 0;
        for (int length = s.length(), i = 0; i < length; ++i) {
            final char char1 = s.charAt(i);
            if (char1 > '\0' && char1 <= '\u007f') {
                ++n;
            }
            else if (char1 <= '\u07ff') {
                n += 2;
            }
            else {
                n += 3;
            }
        }
        return n;
    }
    
   	void writeUTFBytes(String str, long count) throws IOException {
   		boolean single = true;
   		int size = (int) count;
   		if (count > DataInputStream.MAX_BUF_SIZE) {
   			single = false;
   			size = DataInputStream.MAX_BUF_SIZE;
   		}
   		byte[] utfBytes;
   		boolean makeBuf = true;
   		if (DataInputStream.useShared) {
   			synchronized (DataInputStream.byteBuf) {
   				if (DataInputStream.useShared) {
   					DataInputStream.useShared = false;
   					makeBuf = false;
   				}
   			}
   		}
   		if (makeBuf) {
   			utfBytes = new byte[size];
   		} else {
   			if (DataInputStream.byteBuf.length < size)
   				DataInputStream.byteBuf = new byte[size];
   			utfBytes = DataInputStream.byteBuf;
   		}
   
   		int utfIndex = 0, i = 0, length = str.length();
   		int end = length;
   		while (i < length) {
   			if (!single) {
   				end = i + ((utfBytes.length - utfIndex) / 3);
   				if (end > length)
   					end = length;
   			}
   			for (int j = i; j < end; j++) {
   				int charValue = str.charAt(j);
   				if (charValue > 0 && charValue <= 127) {
   					utfBytes[utfIndex++] = (byte) charValue;
   				} else if (charValue <= 2047) {
   					utfBytes[utfIndex++] = (byte) (0xc0 | (0x1f & (charValue >> 6)));
   					utfBytes[utfIndex++] = (byte) (0x80 | (0x3f & charValue));
   				} else {
   					utfBytes[utfIndex++] = (byte) (0xe0 | (0x0f & (charValue >> 12)));
   					utfBytes[utfIndex++] = (byte) (0x80 | (0x3f & (charValue >> 6)));
   					utfBytes[utfIndex++] = (byte) (0x80 | (0x3f & charValue));
   				}
   			}
   			if (single || utfIndex > utfBytes.length - 300) {
   				write(utfBytes, 0, utfIndex);
   				if (single)
   					return;
   				utfIndex = 0;
   			}
   			i = end;
   		}
   		if (utfIndex > 0)
   			write(utfBytes, 0, utfIndex);
   		if (!makeBuf)
   			DataInputStream.useShared = true;
   	}
}
