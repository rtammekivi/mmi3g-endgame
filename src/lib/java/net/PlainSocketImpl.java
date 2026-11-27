/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import com.ibm.oti.util.Msg;
import com.ibm.oti.util.PriviAction;
import java.io.FileDescriptor;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.ConnectException;
import java.net.InetAddress;
import java.net.PlainSocketImpl2;
import java.net.Socket;
import java.net.SocketException;
import java.net.SocketImpl;
import java.net.SocketInputStream;
import java.net.SocketOutputStream;
import java.net.Socks4Message;
import java.net.UnknownHostException;
import java.security.AccessController;
import java.security.PrivilegedAction;

class PlainSocketImpl
extends SocketImpl {
    private static InetAddress lastConnectedAddress;
    private static int lastConnectedPort;
    private boolean tcpNoDelay = true;
    private Object connectLock = new Object();

    PlainSocketImpl() {
    }

    protected void accept(SocketImpl socketImpl) throws IOException {
        if (PlainSocketImpl.usingSocks()) {
            ((PlainSocketImpl)socketImpl).socksBind();
            ((PlainSocketImpl)socketImpl).socksAccept();
            return;
        }
        SocketImpl.acceptStreamSocketImpl((FileDescriptor)this.fd, (SocketImpl)socketImpl, (FileDescriptor)socketImpl.fd, (int)this.receiveTimeout);
        socketImpl.localport = this.getLocalPort();
    }

    protected synchronized int available() throws IOException {
        if (this.shutdownInput) {
            return 0;
        }
        return SocketImpl.availableStreamImpl((FileDescriptor)this.fd);
    }

    protected void bind(InetAddress inetAddress, int n) throws IOException {
        if (PlainSocketImpl.usingSocks()) {
            this.socksBind();
            return;
        }
        PlainSocketImpl2.socketBindImpl2((FileDescriptor)this.fd, (int)n, (InetAddress)inetAddress);
        this.address = inetAddress;
        this.localport = n != 0 ? n : Socket.getSocketLocalPortImpl((FileDescriptor)this.fd, (boolean)InetAddress.preferIPv6Addresses());
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void close() throws IOException {
        FileDescriptor fileDescriptor = this.fd;
        synchronized (fileDescriptor) {
            if (this.fd.valid()) {
                if ((Socket.getSocketFlags() & 8) != 0) {
                    try {
                        this.shutdownOutput();
                    }
                    catch (Exception exception) {}
                }
                Socket.socketCloseImpl((FileDescriptor)this.fd);
                this.initializeSocket();
            }
        }
    }

    protected void connect(String string, int n) throws IOException {
        InetAddress inetAddress = InetAddress.getHostByNameImpl((String)string, (boolean)InetAddress.preferIPv6Addresses());
        this.connect((InetAddress)inetAddress, (int)n);
    }

    protected void connect(InetAddress inetAddress, int n) throws IOException {
        this.connect((InetAddress)inetAddress, (int)n, (int)0);
    }

    private void connect(InetAddress inetAddress, int n, int n2) throws IOException {
        InetAddress inetAddress2 = inetAddress.equals((Object)InetAddress.ANY) ? InetAddress.LOOPBACK : inetAddress;
        try {
            if (PlainSocketImpl.usingSocks()) {
                this.socksConnect((InetAddress)inetAddress, (int)n, (int)0);
            } else {
                PlainSocketImpl2.connectStreamSocketImpl2((FileDescriptor)this.fd, (int)n, (int)0, (InetAddress)inetAddress2);
            }
        }
        catch (ConnectException connectException) {
            throw new ConnectException((String)(inetAddress + ":" + n + " - " + connectException.getMessage()));
        }
        this.address = inetAddress;
        this.port = n;
    }

    protected void create(boolean bl) throws SocketException {
        SocketImpl.createStreamSocketImpl((FileDescriptor)this.fd, (boolean)Socket.preferIPv4Stack());
    }

    protected void finalize() throws IOException {
        this.close();
    }

    protected synchronized InputStream getInputStream() throws IOException {
        if (!this.fd.valid()) {
            throw new SocketException((String)Msg.getString((String)"K003d"));
        }
        return new SocketInputStream((SocketImpl)this);
    }

    public Object getOption(int n) throws SocketException {
        if (n == 4102) {
            return new Integer((int)this.receiveTimeout);
        }
        Object object = Socket.getSocketOptionImpl((FileDescriptor)this.fd, (int)n);
        if (n == 1 && (Socket.getSocketFlags() & 4) != 0) {
            return new Boolean((boolean)this.tcpNoDelay);
        }
        return object;
    }

    protected synchronized OutputStream getOutputStream() throws IOException {
        if (!this.fd.valid()) {
            throw new SocketException((String)Msg.getString((String)"K003d"));
        }
        return new SocketOutputStream((SocketImpl)this);
    }

    protected void listen(int n) throws IOException {
        if (PlainSocketImpl.usingSocks()) {
            return;
        }
        SocketImpl.listenStreamSocketImpl((FileDescriptor)this.fd, (int)n);
    }

    public void setOption(int n, Object object) throws SocketException {
        if (n == 4102) {
            this.receiveTimeout = ((Integer)object).intValue();
        } else {
            Socket.setSocketOptionImpl((FileDescriptor)this.fd, (int)n, (Object)object);
            if (n == 1 && (Socket.getSocketFlags() & 4) != 0) {
                this.tcpNoDelay = ((Boolean)object).booleanValue();
            }
        }
    }

    static boolean usingSocks() {
        String string = (String)AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"socksProxySet"));
        if (string != null) {
            return string.toLowerCase().equals((Object)"true");
        }
        return AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"socksProxyHost")) != null;
    }

    private int socksGetServerPort() {
        int n = -1;
        String string = (String)AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"socksProxyPort"));
        if (string != null) {
            n = Integer.parseInt((String)string);
        }
        if (n < 0) {
            n = 1080;
        }
        return n;
    }

    private InetAddress socksGetServerAddress() throws UnknownHostException {
        String string = (String)AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"socksProxyHost"));
        InetAddress inetAddress = InetAddress.getHostByNameImpl((String)string, (boolean)InetAddress.preferIPv6Addresses());
        return inetAddress;
    }

    private void socksConnect(InetAddress inetAddress, int n, int n2) throws IOException {
        try {
            PlainSocketImpl2.connectStreamSocketImpl2((FileDescriptor)this.fd, (int)this.socksGetServerPort(), (int)0, (InetAddress)this.socksGetServerAddress());
        }
        catch (Exception exception) {
            throw new SocketException((String)Msg.getString((String)"K003e", (Object)exception));
        }
        this.socksRequestConnection((InetAddress)inetAddress, (int)n);
        lastConnectedAddress = inetAddress;
        lastConnectedPort = n;
    }

    private void socksRequestConnection(InetAddress inetAddress, int n) throws IOException {
        this.socksSendRequest((int)1, (InetAddress)inetAddress, (int)n);
        Socks4Message socks4Message = this.socksReadReply();
        if (socks4Message.getCommandOrResult() != 90) {
            throw new IOException((String)socks4Message.getErrorString((int)socks4Message.getCommandOrResult()));
        }
    }

    void socksAccept() throws IOException {
        Socks4Message socks4Message = this.socksReadReply();
        if (socks4Message.getCommandOrResult() != 90) {
            throw new IOException((String)socks4Message.getErrorString((int)socks4Message.getCommandOrResult()));
        }
    }

    private void socksBind() throws IOException {
        try {
            PlainSocketImpl2.connectStreamSocketImpl2((FileDescriptor)this.fd, (int)this.socksGetServerPort(), (int)0, (InetAddress)this.socksGetServerAddress());
        }
        catch (Exception exception) {
            throw new IOException((String)Msg.getString((String)"K003f", (Object)exception));
        }
        if (lastConnectedAddress == null) {
            throw new SocketException((String)Msg.getString((String)"K0040"));
        }
        this.socksSendRequest((int)2, (InetAddress)lastConnectedAddress, (int)lastConnectedPort);
        Socks4Message socks4Message = this.socksReadReply();
        if (socks4Message.getCommandOrResult() != 90) {
            throw new IOException((String)socks4Message.getErrorString((int)socks4Message.getCommandOrResult()));
        }
        if (socks4Message.getIP() == 0) {
            this.address = this.socksGetServerAddress();
        } else {
            byte[] byArray = new byte[4];
            InetAddress.intToBytes((int)socks4Message.getIP(), (byte[])byArray, (int)0);
            this.address = new InetAddress((byte[])byArray);
        }
        this.localport = socks4Message.getPort();
    }

    private void socksSendRequest(int n, InetAddress inetAddress, int n2) throws IOException {
        Socks4Message socks4Message = new Socks4Message();
        socks4Message.setCommandOrResult((int)n);
        socks4Message.setPort((int)n2);
        socks4Message.setIP((byte[])inetAddress.getAddress());
        socks4Message.setUserId((String)"default");
        this.getOutputStream().write((byte[])socks4Message.getBytes(), (int)0, (int)socks4Message.getLength());
    }

    private Socks4Message socksReadReply() throws IOException {
        Socks4Message socks4Message = new Socks4Message();
        int n = 0;
        while (n < 8) {
            n += this.getInputStream().read((byte[])socks4Message.getBytes(), (int)n, (int)(8 - n));
        }
        return socks4Message;
    }
}

