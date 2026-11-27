/*
 * Decompiled with CFR 0.152.
 */
package java.util.zip;

import com.ibm.oti.util.Msg;
import java.io.EOFException;
import java.io.FilterInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.zip.DataFormatException;
import java.util.zip.Inflater;

public class InflaterInputStream
extends FilterInputStream {
    protected Inflater inf;
    protected byte[] buf;
    protected int len;
    boolean closed = false;
    boolean eof = false;
    static final int BUF_SIZE = 512;

    public InflaterInputStream(InputStream inputStream) {
        this(inputStream, new Inflater(), 512);
    }

    public InflaterInputStream(InputStream inputStream, Inflater inflater) {
        this(inputStream, inflater, 512);
    }

    public InflaterInputStream(InputStream inputStream, Inflater inflater, int n) {
        super(inputStream);
        if (inputStream == null || inflater == null) {
            throw new NullPointerException();
        }
        if (n <= 0) {
            throw new IllegalArgumentException();
        }
        this.inf = inflater;
        this.buf = new byte[n];
    }

    public int read() throws IOException {
        byte[] byArray = new byte[1];
        if (this.read(byArray, 0, 1) == -1) {
            return -1;
        }
        return byArray[0] & 0xFF;
    }

    public int read(byte[] byArray, int n, int n2) throws IOException {
        if (this.closed) {
            throw new IOException(Msg.getString("K0059"));
        }
        if (byArray == null) {
            throw new NullPointerException();
        }
        if (n < 0 || n2 < 0 || n + n2 > byArray.length) {
            throw new IndexOutOfBoundsException();
        }
        if (n2 == 0) {
            return 0;
        }
        if (this.inf.finished()) {
            this.eof = true;
            return -1;
        }
        if (n <= byArray.length && n2 >= 0 && n >= 0 && byArray.length - n >= n2) {
            if (n2 == 0) {
                return 0;
            }
            do {
                int n3;
                if (this.inf.needsInput()) {
                    this.fill();
                }
                try {
                    n3 = this.inf.inflate(byArray, n, n2);
                }
                catch (DataFormatException dataFormatException) {
                    if (this.len == -1) {
                        throw new EOFException();
                    }
                    throw new IOException(dataFormatException.getMessage());
                }
                if (n3 > 0) {
                    return n3;
                }
                if (this.inf.finished()) {
                    this.eof = true;
                    return -1;
                }
                if (!this.inf.needsDictionary()) continue;
                return -1;
            } while (this.len != -1);
            throw new EOFException();
        }
        throw new ArrayIndexOutOfBoundsException();
    }

    protected void fill() throws IOException {
        if (this.closed) {
            throw new IOException(Msg.getString("K0059"));
        }
        this.len = this.in.read(this.buf);
        if (this.len > 0) {
            this.inf.setInput(this.buf, 0, this.len);
        }
    }

   	public long skip(long nbytes) throws IOException {
   		if (nbytes >= 0) {
   			long count = 0, rem = 0;
   			while (count < nbytes) {
   				int x = read(buf, 0,
   						(rem = nbytes - count) > buf.length ? buf.length
   								: (int) rem);
   				if (x == -1) {
   					eof = true;
   					return count;
   				}
   				count += x;
   			}
   			return count;
   		}
   		throw new IllegalArgumentException();
   	}

    public int available() throws IOException {
        if (this.closed) {
            throw new IOException(Msg.getString("K0059"));
        }
        if (this.eof) {
            return 0;
        }
        return 1;
    }

    public void close() throws IOException {
        if (!this.closed) {
            this.inf.end();
            this.closed = true;
            this.eof = true;
            super.close();
        }
    }
}

