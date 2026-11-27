// 
// Decompiled by Procyon v0.6.0
// 

package java.io;

import com.ibm.oti.util.Msg;

public class PipedInputStream extends InputStream
{
    private Thread lastReader;
    private Thread lastWriter;
    private boolean isClosed;
    protected byte[] buffer;
    protected int in;
    protected int out;
    protected static final int PIPE_SIZE = 1024;
    boolean isConnected;
    
    public PipedInputStream() {
        this.isClosed = false;
        this.in = -1;
        this.out = 0;
        this.isConnected = false;
    }
    
    public PipedInputStream(final PipedOutputStream pipedOutputStream) throws IOException {
        this.isClosed = false;
        this.in = -1;
        this.out = 0;
        this.isConnected = false;
        this.connect(pipedOutputStream);
    }
    
    public synchronized int available() throws IOException {
        if (this.buffer == null || this.in == -1) {
            return 0;
        }
        return (this.in <= this.out) ? (this.buffer.length - this.out + this.in) : (this.in - this.out);
    }
    
    public void close() throws IOException {
        synchronized (this) {
            if (this.buffer != null) {
                this.buffer = null;
            }
        }
    }
    
    public void connect(final PipedOutputStream pipedOutputStream) throws IOException {
        pipedOutputStream.connect(this);
    }
    
    public synchronized int read() throws IOException {
        if (!this.isConnected) {
            throw new IOException(Msg.getString("K0074"));
        }
        if (this.buffer != null) {
            this.lastReader = Thread.currentThread();
            try {
                int n = 1;
                while (this.in == -1) {
                    if (this.isClosed) {
                        return -1;
                    }
                    if (n == 0 && this.lastWriter != null && !this.lastWriter.isAlive()) {
                        throw new IOException(Msg.getString("K0076"));
                    }
                    n = 0;
                    this.notifyAll();
                    this.wait(1000L);
                }
            }
            catch (final InterruptedException ex) {
                throw new InterruptedIOException();
            }
            final byte b = this.buffer[this.out++];
            if (this.out == this.buffer.length) {
                this.out = 0;
            }
            if (this.out == this.in) {
                this.in = -1;
                this.out = 0;
            }
            return b & 0xFF;
        }
        throw new IOException(Msg.getString("K0075"));
    }
    
    public synchronized int read(final byte[] array, final int n, final int n2) throws IOException {
        if (array != null && n >= 0 && n <= array.length && n2 >= 0 && n2 <= array.length - n) {
            if (n2 == 0) {
                return 0;
            }
            if (this.isConnected && this.buffer != null) {
                this.lastReader = Thread.currentThread();
                try {
                    int n3 = 1;
                    while (this.in == -1) {
                        if (this.isClosed) {
                            return -1;
                        }
                        if (n3 == 0 && this.lastWriter != null && !this.lastWriter.isAlive()) {
                            throw new IOException(Msg.getString("K0076"));
                        }
                        n3 = 0;
                        this.notifyAll();
                        this.wait(1000L);
                    }
                }
                catch (final InterruptedException ex) {
                    throw new InterruptedIOException();
                }
                int n4 = 0;
                if (this.out >= this.in) {
                    n4 = ((n2 > this.buffer.length - this.out) ? (this.buffer.length - this.out) : n2);
                    System.arraycopy(this.buffer, this.out, array, n, n4);
                    this.out += n4;
                    if (this.out == this.buffer.length) {
                        this.out = 0;
                    }
                    if (this.out == this.in) {
                        this.in = -1;
                        this.out = 0;
                    }
                }
                if (n4 == n2 || this.in == -1) {
                    return n4;
                }
                final int n5 = n4;
                final int n6 = (this.in - this.out > n2 - n5) ? (n2 - n5) : (this.in - this.out);
                System.arraycopy(this.buffer, this.out, array, n + n5, n6);
                this.out += n6;
                if (this.out == this.in) {
                    this.in = -1;
                    this.out = 0;
                }
                return n5 + n6;
            }
            else {
                if (!this.isConnected) {
                    throw new IOException(Msg.getString("K0074"));
                }
                throw new IOException(Msg.getString("K0075"));
            }
        }
        else {
            if (array == null) {
                throw new NullPointerException();
            }
            throw new ArrayIndexOutOfBoundsException();
        }
    }
    
    protected synchronized void receive(final int n) throws IOException {
        if (this.buffer != null && !this.isClosed) {
            this.lastWriter = Thread.currentThread();
            try {
                if (this.out == this.in) {
                    do {
                        this.notifyAll();
                        this.wait(1000L);
                        if (this.lastReader != null && !this.lastReader.isAlive()) {
                            throw new IOException(Msg.getString("K0076"));
                        }
                        if (this.buffer != null) {
                            continue;
                        }
                        break;
                    } while (this.out == this.in);
                }
                else if (this.lastReader != null && !this.lastReader.isAlive()) {
                    throw new IOException(Msg.getString("K0076"));
                }
            }
            catch (final InterruptedException ex) {
                throw new InterruptedIOException();
            }
            if (this.buffer != null) {
                if (this.in == -1) {
                    this.in = 0;
                }
                this.buffer[this.in++] = (byte)n;
                if (this.in == this.buffer.length) {
                    this.in = 0;
                }
                return;
            }
        }
        throw new IOException(Msg.getString("K0078"));
    }
    
    synchronized void done() {
        this.isClosed = true;
        this.notifyAll();
    }
}
