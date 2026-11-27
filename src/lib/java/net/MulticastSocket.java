/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import com.ibm.oti.util.Msg;
import java.io.IOException;
import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.net.SocketException;

public class MulticastSocket
extends DatagramSocket {
    static final int SO_REUSEPORT = 512;

    public MulticastSocket() throws IOException {
    }

    public MulticastSocket(int n) throws IOException {
        super(n);
    }

    public InetAddress getInterface() throws SocketException {
        return (InetAddress)this.impl.getOption(16);
    }

    public int getTimeToLive() throws IOException {
        return this.impl.getTimeToLive();
    }

    boolean isMulticastSocket() {
        return true;
    }

    public void joinGroup(InetAddress inetAddress) throws IOException {
        if (!inetAddress.isMulticastAddress()) {
            throw new IOException(Msg.getString("K0039"));
        }
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkMulticast(inetAddress);
        }
        this.impl.join(inetAddress);
    }

    public void leaveGroup(InetAddress inetAddress) throws IOException {
        if (!inetAddress.isMulticastAddress()) {
            throw new IOException(Msg.getString("K003a"));
        }
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkMulticast(inetAddress);
        }
        this.impl.leave(inetAddress);
    }

    public void send(DatagramPacket datagramPacket, byte by) throws IOException {
        InetAddress inetAddress = datagramPacket.getAddress();
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            if (inetAddress.isMulticastAddress()) {
                securityManager.checkMulticast(inetAddress, by);
            } else {
                securityManager.checkConnect(inetAddress.getHostName(), datagramPacket.getPort());
            }
        }
        int n = this.getTimeToLive();
        if (inetAddress.isMulticastAddress() && (byte)n != by) {
            try {
                this.setTimeToLive(by & 0xFF);
                this.impl.send(datagramPacket);
            }
            finally {
                this.setTimeToLive(n);
            }
        } else {
            this.impl.send(datagramPacket);
        }
    }

    public void setInterface(InetAddress inetAddress) throws SocketException {
        if (inetAddress == null) {
            throw new NullPointerException();
        }
        this.impl.setOption(16, inetAddress);
    }

    public void setTimeToLive(int n) throws IOException {
        if (n < 0 || n > 255) {
            throw new IllegalArgumentException(Msg.getString("K003c"));
        }
        this.impl.setTimeToLive(n);
    }

    synchronized void createSocket(int n, InetAddress inetAddress) throws SocketException {
        this.impl = DatagramSocket.factory != null ? DatagramSocket.factory.createDatagramSocketImpl() : this.createSocketImpl();
        this.impl.create();
        try {
            try {
                this.impl.setOption(512, Boolean.TRUE);
            }
            catch (SocketException socketException) {
                try {
                    this.impl.setOption(4, Boolean.TRUE);
                }
                catch (SocketException socketException2) {}
            }
            this.impl.bind(n, inetAddress);
        }
        catch (SocketException socketException) {
            this.close();
            throw socketException;
        }
    }
}

