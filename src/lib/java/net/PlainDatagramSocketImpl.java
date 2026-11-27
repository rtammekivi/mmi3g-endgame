/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import com.ibm.oti.util.Msg;
import com.ibm.oti.util.PriviAction;
import java.io.FileDescriptor;
import java.io.IOException;
import java.net.BindException;
import java.net.DatagramPacket;
import java.net.DatagramSocketImpl;
import java.net.GenericIPMreq;
import java.net.InetAddress;
import java.net.Socket;
import java.net.SocketException;
import java.net.UnknownHostException;
import java.security.AccessController;
import java.security.PrivilegedAction;
import java.util.Hashtable;

class PlainDatagramSocketImpl
extends DatagramSocketImpl {
    private static final int SO_BROADCAST = 32;
    static final int IP_MULTICAST_ADD = 19;
    static final int IP_MULTICAST_DROP = 20;
    static final int IP_MULTICAST_TTL = 17;
    private boolean bindToDevice;
    private byte[] ipaddress = new byte[4];
    private int ttl = 1;
    private volatile boolean isNativeConnected = false;
    static final int REUSEADDR_AND_REUSEPORT = 10001;
    private static boolean fixBind = false;
    private static Hashtable checkBind;
    boolean reuseAddr = false;

    static {
        PlainDatagramSocketImpl.oneTimeInitialization((boolean)false);
        String string = (String)AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"uniqueBindFix"));
        boolean bl = fixBind = string != null && string.toLowerCase().equals((Object)"true");
        if (fixBind) {
            checkBind = new Hashtable();
        }
    }

    PlainDatagramSocketImpl() {
    }

    private static native void oneTimeInitialization(boolean var0);

    protected void bind(int n, InetAddress inetAddress) throws SocketException {
        boolean bl;
        String string = (String)AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"bindToDevice"));
        boolean bl2 = bl = string != null && string.toLowerCase().equals((Object)"true");
        if (fixBind && !this.reuseAddr && n != 0 && checkBind.get((Object)new Integer((int)n)) != null) {
            throw new BindException((String)Msg.getString((String)"K03ba", (int)n));
        }
        this.bindToDevice = PlainDatagramSocketImpl.socketBindImpl2((FileDescriptor)this.fd, (int)n, (boolean)bl, (InetAddress)inetAddress);
        this.localPort = n != 0 ? n : Socket.getSocketLocalPortImpl((FileDescriptor)this.fd, (boolean)InetAddress.preferIPv6Addresses());
        if (fixBind && !this.reuseAddr) {
            Integer n2 = new Integer((int)this.localPort);
            checkBind.put((Object)n2, (Object)n2);
        }
        try {
            this.setOption((int)32, (Object)Boolean.TRUE);
        }
        catch (IOException iOException) {}
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void close() {
        FileDescriptor fileDescriptor = this.fd;
        synchronized (fileDescriptor) {
            if (this.fd.valid()) {
                Socket.socketCloseImpl((FileDescriptor)this.fd);
                if (fixBind && !this.reuseAddr) {
                    checkBind.remove((Object)new Integer((int)this.localPort));
                }
                this.initializeSocket();
            }
        }
    }

    protected void create() throws SocketException {
        PlainDatagramSocketImpl.createDatagramSocketImpl((FileDescriptor)this.fd, (boolean)Socket.preferIPv4Stack());
    }

    protected void finalize() {
        this.close();
    }

    InetAddress getLocalAddress() {
        return Socket.getSocketLocalAddressImpl((FileDescriptor)this.fd, (boolean)InetAddress.preferIPv6Addresses());
    }

    public Object getOption(int n) throws SocketException {
        if (n == 4102) {
            return new Integer((int)this.receiveTimeout);
        }
        Object object = Socket.getSocketOptionImpl((FileDescriptor)this.fd, (int)n);
        if (n == 16 && (Socket.getSocketFlags() & 1) != 0) {
            return new InetAddress((byte[])this.ipaddress);
        }
        return object;
    }

    protected int getTimeToLive() throws IOException {
        int n = ((Byte)this.getOption((int)17)).byteValue() & 0xFF;
        if ((Socket.getSocketFlags() & 2) != 0) {
            return this.ttl;
        }
        return n;
    }

    protected byte getTTL() throws IOException {
        byte by = ((Byte)this.getOption((int)17)).byteValue();
        if ((Socket.getSocketFlags() & 2) != 0) {
            return (byte)this.ttl;
        }
        return by;
    }

    protected void join(InetAddress inetAddress) throws IOException {
        this.setOption((int)19, (Object)new GenericIPMreq((InetAddress)inetAddress));
    }

    protected void leave(InetAddress inetAddress) throws IOException {
        this.setOption((int)20, (Object)new GenericIPMreq((InetAddress)inetAddress));
    }

    protected static native void createDatagramSocketImpl(FileDescriptor var0, boolean var1) throws SocketException;

    protected static native boolean socketBindImpl2(FileDescriptor var0, int var1, boolean var2, InetAddress var3) throws SocketException;

    protected static native int peekDatagramImpl(FileDescriptor var0, InetAddress var1, int var2) throws IOException;

    protected static native int receiveDatagramImpl2(FileDescriptor var0, DatagramPacket var1, byte[] var2, int var3, int var4, int var5, boolean var6) throws IOException;

    protected static native int sendDatagramImpl2(FileDescriptor var0, byte[] var1, int var2, int var3, int var4, boolean var5, int var6, InetAddress var7) throws IOException;

    protected int peek(InetAddress inetAddress) throws IOException {
        return PlainDatagramSocketImpl.peekDatagramImpl((FileDescriptor)this.fd, (InetAddress)inetAddress, (int)this.receiveTimeout);
    }

    protected void receive(DatagramPacket datagramPacket) throws IOException {
        boolean bl;
        PlainDatagramSocketImpl.receiveDatagramImpl2((FileDescriptor)this.fd, (DatagramPacket)datagramPacket, (byte[])datagramPacket.getData(), (int)datagramPacket.getOffset(), (int)datagramPacket.getLength(), (int)this.receiveTimeout, (boolean)false);
        byte[] byArray = InetAddress.LOOPBACK.ipaddress;
        boolean bl2 = bl = byArray.length == this.ipaddress.length;
        if (bl) {
            int n = 0;
            while (n < byArray.length) {
                if (byArray[n] != this.ipaddress[n]) {
                    bl = false;
                    break;
                }
                ++n;
            }
        }
        if (bl) {
            try {
                if (datagramPacket.getAddress().equals((Object)InetAddress.getLocalHost())) {
                    datagramPacket.setAddress((InetAddress)InetAddress.LOOPBACK);
                }
            }
            catch (UnknownHostException unknownHostException) {}
        }
    }

    protected void send(DatagramPacket datagramPacket) throws IOException {
        PlainDatagramSocketImpl.sendDatagramImpl2((FileDescriptor)this.fd, (byte[])datagramPacket.getData(), (int)datagramPacket.getOffset(), (int)datagramPacket.getLength(), (int)datagramPacket.getPort(), (boolean)this.bindToDevice, (int)0, (InetAddress)datagramPacket.getAddress());
    }

    public void setOption(int n, Object object) throws SocketException {
        if (n == 512) {
            this.reuseAddr = ((Boolean)object).booleanValue();
        } else if (n == 4) {
            n = 10001;
            this.reuseAddr = ((Boolean)object).booleanValue();
        }
        if (n == 4102) {
            this.receiveTimeout = ((Integer)object).intValue();
        } else {
            int n2 = Socket.getSocketFlags();
            Socket.setSocketOptionImpl((FileDescriptor)this.fd, (int)(n | n2 << 16), (Object)object);
            if (n == 16 && (n2 & 1) != 0) {
                InetAddress inetAddress = (InetAddress)object;
                if (inetAddress.ipaddress.length == 4 && InetAddress.bytesToInt((byte[])inetAddress.ipaddress, (int)0) == 0 || inetAddress.equals((Object)InetAddress.LOOPBACK)) {
                    this.ipaddress = ((InetAddress)object).getAddress();
                } else {
                    InetAddress inetAddress2 = null;
                    try {
                        inetAddress2 = InetAddress.getLocalHost();
                    }
                    catch (UnknownHostException unknownHostException) {
                        throw new SocketException((String)("getLocalHost(): " + unknownHostException.toString()));
                    }
                    if (inetAddress.equals((Object)inetAddress2)) {
                        this.ipaddress = ((InetAddress)object).getAddress();
                    } else {
                        throw new SocketException((String)(object + " != getLocalHost(): " + inetAddress2));
                    }
                }
            }
        }
    }

    protected void setTimeToLive(int n) throws IOException {
        this.setOption((int)17, (Object)new Byte((byte)((byte)(n & 0xFF))));
        if ((Socket.getSocketFlags() & 2) != 0) {
            this.ttl = n;
        }
    }

    protected void setTTL(byte by) throws IOException {
        this.setOption((int)17, (Object)new Byte((byte)by));
        if ((Socket.getSocketFlags() & 2) != 0) {
            this.ttl = (int)by;
        }
    }
}

