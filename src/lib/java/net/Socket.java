/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import com.ibm.oti.util.Msg;
import java.io.FileDescriptor;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetAddress;
import java.net.PlainSocketImpl;
import java.net.SocketException;
import java.net.SocketImpl;
import java.net.SocketImplFactory;
import java.net.UnknownHostException;

public class Socket {
    SocketImpl impl;
    static SocketImplFactory factory;
    static final int MULTICAST_IF = 1;
    static final int MULTICAST_TTL = 2;
    static final int TCP_NODELAY = 4;
    static final int FLAG_SHUTDOWN = 8;
    static final int FLAG_BIND = 16;

    static {
        Socket.oneTimeInitialization((boolean)false);
    }

    private static native void oneTimeInitialization(boolean var0);

    protected Socket() {
        this.impl = factory != null ? factory.createSocketImpl() : new PlainSocketImpl();
    }

    public Socket(String string, int n) throws UnknownHostException, IOException {
        this();
        InetAddress inetAddress = InetAddress.getByName((String)string);
        this.checkDestination((InetAddress)inetAddress, (int)n);
        this.startupSocket((InetAddress)inetAddress, (int)n, null, (int)0, (boolean)true);
    }

    public Socket(String string, int n, InetAddress inetAddress, int n2) throws IOException {
        this();
        InetAddress inetAddress2 = InetAddress.getByName((String)string);
        this.checkDestination((InetAddress)inetAddress2, (int)n);
        this.startupSocket((InetAddress)inetAddress2, (int)n, (InetAddress)inetAddress, (int)n2, (boolean)true);
    }

    public Socket(InetAddress inetAddress, int n) throws IOException {
        this();
        this.checkDestination((InetAddress)inetAddress, (int)n);
        this.startupSocket((InetAddress)inetAddress, (int)n, null, (int)0, (boolean)true);
    }

    public Socket(InetAddress inetAddress, int n, InetAddress inetAddress2, int n2) throws IOException {
        this();
        this.checkDestination((InetAddress)inetAddress, (int)n);
        this.startupSocket((InetAddress)inetAddress, (int)n, (InetAddress)inetAddress2, (int)n2, (boolean)true);
    }

    protected Socket(SocketImpl socketImpl) throws SocketException {
        this.impl = socketImpl;
    }

    void checkDestination(InetAddress inetAddress, int n) {
        if (n < 0 || n > 65535) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0032"));
        }
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkConnect((String)inetAddress.getHostName(), (int)n);
        }
    }

    public synchronized void close() throws IOException {
        this.impl.close();
    }

    public InetAddress getInetAddress() {
        return this.impl.getInetAddress();
    }

    public InputStream getInputStream() throws IOException {
        return this.impl.getInputStream();
    }

    public boolean getKeepAlive() throws SocketException {
        return ((Boolean)this.impl.getOption((int)8)).booleanValue();
    }

    public InetAddress getLocalAddress() {
        return Socket.getSocketLocalAddressImpl((FileDescriptor)this.impl.fd, (boolean)InetAddress.preferIPv6Addresses());
    }

    public int getLocalPort() {
        return this.impl.getLocalPort();
    }

    public OutputStream getOutputStream() throws IOException {
        return this.impl.getOutputStream();
    }

    public int getPort() {
        return this.impl.getPort();
    }

    public int getSoLinger() throws SocketException {
        return ((Integer)this.impl.getOption((int)128)).intValue();
    }

    public synchronized int getReceiveBufferSize() throws SocketException {
        return ((Integer)this.impl.getOption((int)4098)).intValue();
    }

    public synchronized int getSendBufferSize() throws SocketException {
        return ((Integer)this.impl.getOption((int)4097)).intValue();
    }

    public synchronized int getSoTimeout() throws SocketException {
        return ((Integer)this.impl.getOption((int)4102)).intValue();
    }

    public boolean getTcpNoDelay() throws SocketException {
        return ((Boolean)this.impl.getOption((int)1)).booleanValue();
    }

    static native InetAddress getSocketLocalAddressImpl(FileDescriptor var0, boolean var1);

    static native int getSocketLocalPortImpl(FileDescriptor var0, boolean var1);

    static native Object getSocketOptionImpl(FileDescriptor var0, int var1) throws SocketException;

    static native void setSocketOptionImpl(FileDescriptor var0, int var1, Object var2) throws SocketException;

    public void setKeepAlive(boolean bl) throws SocketException {
        this.impl.setOption((int)8, (Object)(bl ? Boolean.TRUE : Boolean.FALSE));
    }

    static native int getSocketFlags();

    static native void socketCloseImpl(FileDescriptor var0);

    public static synchronized void setSocketImplFactory(SocketImplFactory socketImplFactory) throws IOException {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSetFactory();
        }
        if (factory != null) {
            throw new SocketException((String)Msg.getString((String)"K0044"));
        }
        factory = socketImplFactory;
    }

    public synchronized void setSendBufferSize(int n) throws SocketException {
        if (n < 1) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0035"));
        }
        this.impl.setOption((int)4097, (Object)new Integer((int)n));
    }

    public synchronized void setReceiveBufferSize(int n) throws SocketException {
        if (n < 1) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0035"));
        }
        this.impl.setOption((int)4098, (Object)new Integer((int)n));
    }

    public void setSoLinger(boolean bl, int n) throws SocketException {
        if (!bl || n >= 0) {
        } else {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0045"));
        }
        int n2 = bl ? (65535 < n ? 65535 : n) : -1;
        this.impl.setOption((int)128, (Object)new Integer((int)n2));
    }

    public synchronized void setSoTimeout(int n) throws SocketException {
        if (n < 0) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0036"));
        }
        this.impl.setOption((int)4102, (Object)new Integer((int)n));
    }

    public void setTcpNoDelay(boolean bl) throws SocketException {
        this.impl.setOption((int)1, (Object)new Boolean((boolean)bl));
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void startupSocket(InetAddress inetAddress, int n, InetAddress inetAddress2, int n2, boolean bl) throws IOException {
        if (n2 < 0 || n2 > 65535) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0046"));
        }
        InetAddress inetAddress3 = inetAddress2 == null ? InetAddress.ANY : inetAddress2;
        Socket socket = this;
        synchronized (this) {
            this.impl.create((boolean)bl);
            try {
                if (!bl || !PlainSocketImpl.usingSocks()) {
                    this.impl.bind((InetAddress)inetAddress3, (int)n2);
                }
                this.impl.connect((InetAddress)inetAddress, (int)n);
            }
            catch (IOException iOException) {
                this.impl.close();
                throw iOException;
            }
            return;
        }
    }

    public String toString() {
        return this.impl.toString();
    }

    public void shutdownInput() throws IOException {
        this.impl.shutdownInput();
    }

    public void shutdownOutput() throws IOException {
        this.impl.shutdownOutput();
    }

    static boolean preferIPv4Stack() {
        return false;
    }
}

