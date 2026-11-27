/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import com.ibm.oti.util.Msg;
import com.ibm.oti.util.PriviAction;
import java.io.IOException;
import java.net.DatagramPacket;
import java.net.DatagramSocketImpl;
import java.net.DatagramSocketImplFactory;
import java.net.InetAddress;
import java.net.SocketException;
import java.security.AccessController;
import java.security.PrivilegedAction;

public class DatagramSocket {
    DatagramSocketImpl impl;
    InetAddress address;
    int port = -1;
    static DatagramSocketImplFactory factory;

    public DatagramSocket() throws SocketException {
        this((int)0);
    }

    public DatagramSocket(int n) throws SocketException {
        this.checkListen((int)n);
        this.createSocket((int)n, (InetAddress)InetAddress.ANY);
    }

    public DatagramSocket(int n, InetAddress inetAddress) throws SocketException {
        this.checkListen((int)n);
        this.createSocket((int)n, (InetAddress)(inetAddress == null ? InetAddress.ANY : inetAddress));
    }

    void checkListen(int n) {
        if (n < 0 || n > 65535) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0325", (int)n));
        }
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkListen((int)n);
        }
    }

    public void close() {
        this.impl.close();
    }

    public void connect(InetAddress inetAddress, int n) {
        if (inetAddress == null || n < 0 || n > 65535) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0032"));
        }
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            if (inetAddress.isMulticastAddress()) {
                securityManager.checkMulticast((InetAddress)inetAddress);
            } else {
                securityManager.checkConnect((String)inetAddress.getHostName(), (int)n);
            }
        }
        this.address = inetAddress;
        this.port = n;
    }

    public void disconnect() {
        this.address = null;
        this.port = -1;
    }

    synchronized void createSocket(int n, InetAddress inetAddress) throws SocketException {
        this.impl = factory != null ? factory.createDatagramSocketImpl() : this.createSocketImpl();
        this.impl.create();
        try {
            this.impl.bind((int)n, (InetAddress)inetAddress);
        }
        catch (SocketException socketException) {
            this.close();
            throw socketException;
        }
    }

    DatagramSocketImpl createSocketImpl() throws SocketException {
        Object object = null;
        String string = (String)AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"impl.prefix", (String)"Plain"));
        try {
            Class clazz = Class.forName((String)("java.net." + string + "DatagramSocketImpl"));
            object = clazz.newInstance();
        }
        catch (Exception exception) {
            throw new SocketException((String)Msg.getString((String)"K0033"));
        }
        return (DatagramSocketImpl)object;
    }

    public InetAddress getInetAddress() {
        return this.address;
    }

    public InetAddress getLocalAddress() {
        InetAddress inetAddress = this.impl.getLocalAddress();
        try {
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkConnect((String)inetAddress.getHostName(), (int)-1);
            }
        }
        catch (SecurityException securityException) {
            return InetAddress.ANY;
        }
        return inetAddress;
    }

    public int getLocalPort() {
        return this.impl.getLocalPort();
    }

    public int getPort() {
        return this.port;
    }

    boolean isMulticastSocket() {
        return false;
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

    public synchronized void receive(DatagramPacket datagramPacket) throws IOException {
        boolean bl = true;
        byte[] byArray = new byte[4];
        int n = 0;
        while (n < 4) {
            byArray[n] = 0;
            ++n;
        }
        InetAddress inetAddress = new InetAddress((byte[])byArray);
        int n2 = 0;
        DatagramPacket datagramPacket2 = new DatagramPacket((byte[])new byte[1], (int)1);
        boolean bl2 = false;
        SecurityManager securityManager = System.getSecurityManager();
        if (this.address != null || securityManager != null) {
            if (datagramPacket == null) {
                throw new NullPointerException();
            }
            bl = false;
            while (!bl) {
                bl2 = false;
                try {
                    n2 = this.impl.peek((InetAddress)inetAddress);
                }
                catch (SocketException socketException) {
                    if (socketException.getMessage().equals((Object)"The socket does not support the operation")) {
                        datagramPacket2 = new DatagramPacket((byte[])new byte[datagramPacket.length], (int)datagramPacket.getLength());
                        this.impl.receive((DatagramPacket)datagramPacket2);
                        inetAddress = datagramPacket2.getAddress();
                        n2 = datagramPacket2.getPort();
                        bl2 = true;
                    }
                    throw socketException;
                }
                if (this.address == null) {
                    try {
                        securityManager.checkAccept((String)inetAddress.getHostName(), (int)n2);
                        if (bl2) break;
                        bl = true;
                        break;
                    }
                    catch (SecurityException securityException) {
                        if (bl2) continue;
                        if (datagramPacket2 == null) {
                            datagramPacket2 = new DatagramPacket((byte[])new byte[datagramPacket.length], (int)datagramPacket.length);
                        }
                        this.impl.receive((DatagramPacket)datagramPacket2);
                        continue;
                    }
                }
                if (this.port == n2 && this.address.equals((Object)inetAddress)) {
                    if (bl2) break;
                    bl = true;
                    break;
                }
                if (bl2) continue;
                if (datagramPacket2 == null) {
                    datagramPacket2 = new DatagramPacket((byte[])new byte[datagramPacket.length], (int)datagramPacket.length);
                }
                this.impl.receive((DatagramPacket)datagramPacket2);
            }
        }
        if (bl2) {
            System.arraycopy((Object)datagramPacket2.getData(), (int)0, (Object)datagramPacket.getData(), (int)datagramPacket.getOffset(), (int)datagramPacket2.getLength());
            datagramPacket.setLength((int)datagramPacket2.getLength());
            datagramPacket.setAddress((InetAddress)datagramPacket2.getAddress());
            datagramPacket.setPort((int)datagramPacket2.getPort());
        }
        if (bl) {
            this.impl.receive((DatagramPacket)datagramPacket);
        }
    }

    public void send(DatagramPacket datagramPacket) throws IOException {
        InetAddress inetAddress = datagramPacket.getAddress();
        if (this.address != null) {
            if (inetAddress != null) {
                if (!this.address.equals((Object)inetAddress) || this.port != datagramPacket.getPort()) {
                    throw new IllegalArgumentException((String)Msg.getString((String)"K0034"));
                }
            } else {
                datagramPacket.setAddress((InetAddress)this.address);
                datagramPacket.setPort((int)this.port);
            }
        } else {
            if (inetAddress == null) {
                throw new NullPointerException((String)Msg.getString((String)"K0331"));
            }
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                if (inetAddress.isMulticastAddress()) {
                    securityManager.checkMulticast((InetAddress)inetAddress);
                } else {
                    securityManager.checkConnect((String)inetAddress.getHostName(), (int)datagramPacket.getPort());
                }
            }
        }
        this.impl.send((DatagramPacket)datagramPacket);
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

    public synchronized void setSoTimeout(int n) throws SocketException {
        if (n < 0) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K0036"));
        }
        this.impl.setOption((int)4102, (Object)new Integer((int)n));
    }

    public static synchronized void setDatagramSocketImplFactory(DatagramSocketImplFactory datagramSocketImplFactory) throws IOException {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSetFactory();
        }
        if (factory != null) {
            throw new SocketException((String)Msg.getString((String)"K0044"));
        }
        factory = datagramSocketImplFactory;
    }
}

