// 
// Decompiled by Procyon v0.6.0
// 

package java.net;

import com.ibm.oti.util.Msg;
import java.io.IOException;

public class ServerSocket
{
    SocketImpl impl;
    static SocketImplFactory factory;
    
    public ServerSocket(final int n) throws IOException {
        this(n, defaultBacklog(), InetAddress.ANY);
    }
    
    public ServerSocket(final int n, final int n2) throws IOException {
        this(n, n2, InetAddress.ANY);
    }
    
    public ServerSocket(final int n, final int n2, final InetAddress inetAddress) throws IOException {
        this.checkListen(n);
        this.impl = ((ServerSocket.factory != null) ? ServerSocket.factory.createSocketImpl() : new PlainSocketImpl());
        final InetAddress inetAddress2 = (inetAddress == null) ? InetAddress.ANY : inetAddress;
        synchronized (this) {
            this.impl.create(true);
            try {
                this.impl.bind(inetAddress2, n);
                this.impl.listen((n2 > 0) ? n2 : defaultBacklog());
            }
            catch (final IOException ex) {
                this.close();
                throw ex;
            }
        }
    }
    
    public Socket accept() throws IOException {
        if (!PlainSocketImpl.usingSocks()) {
            final Socket socket = new Socket();
            try {
                synchronized (this) {
                    this.implAccept(socket);
                }
                final SecurityManager securityManager = System.getSecurityManager();
                if (securityManager != null) {
                    securityManager.checkAccept(socket.getInetAddress().getHostName(), socket.getPort());
                }
            }
            catch (final SecurityException ex) {
                socket.close();
                throw ex;
            }
            catch (final IOException ex2) {
                socket.close();
                throw ex2;
            }
            return socket;
        }
        if (this.impl instanceof PlainSocketImpl) {
            try {
                final SecurityManager securityManager2 = System.getSecurityManager();
                if (securityManager2 != null) {
                    securityManager2.checkAccept(this.getInetAddress().getHostName(), this.getLocalPort());
                }
            }
            catch (final SecurityException ex3) {
                this.close();
                throw ex3;
            }
            ((PlainSocketImpl)this.impl).socksAccept();
            return new Socket(this.impl);
        }
        throw new IOException(Msg.getString("K0041"));
    }
    
    void checkListen(final int n) {
        if (n < 0 || n > 65535) {
            throw new IllegalArgumentException(Msg.getString("K0325", n));
        }
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkListen(n);
        }
    }
    
    public void close() throws IOException {
        this.impl.close();
    }
    
    static int defaultBacklog() {
        return 50;
    }
    
    public InetAddress getInetAddress() {
        return this.impl.getInetAddress();
    }
    
    public int getLocalPort() {
        return this.impl.getLocalPort();
    }
    
    public synchronized int getSoTimeout() throws IOException {
        return ((Integer)this.impl.getOption(4102)).intValue();
    }
    
    protected final void implAccept(final Socket socket) throws IOException {
        this.impl.accept(socket.impl);
    }
    
    public static synchronized void setSocketFactory(final SocketImplFactory factory) throws IOException {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSetFactory();
        }
        if (ServerSocket.factory == null) {
            ServerSocket.factory = factory;
            return;
        }
        throw new SocketException(Msg.getString("K0042"));
    }
    
    public synchronized void setSoTimeout(final int n) throws SocketException {
        if (n >= 0) {
            this.impl.setOption(4102, new Integer(n));
            return;
        }
        throw new IllegalArgumentException(Msg.getString("K0036"));
    }
    
    public String toString() {
        final StringBuffer sb = new StringBuffer(64);
        sb.append("ServerSocket[");
        return sb.append("addr=").append(this.getInetAddress()).append(",port=0,localport=").append(this.getLocalPort()).append("]").toString();
    }
}
