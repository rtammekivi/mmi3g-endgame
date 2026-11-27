/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import com.ibm.oti.util.Msg;
import com.ibm.oti.util.PriviAction;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.ObjectStreamField;
import java.io.Serializable;
import java.net.UnknownHostException;
import java.security.AccessController;
import java.security.PrivilegedAction;

public final class InetAddress
implements Serializable {
    static final byte[] any_bytes = new byte[4];
    static final byte[] localhost_bytes;
    static final InetAddress ANY;
    static final InetAddress LOOPBACK;
    private static final long serialVersionUID = 3286316764910316507L;
    String hostName;
    int family = 2;
    byte[] ipaddress;
    private static final ObjectStreamField[] serialPersistentFields;

    static {
        byte[] byArray = new byte[4];
        byArray[0] = 127;
        byArray[3] = 1;
        localhost_bytes = byArray;
        ANY = new InetAddress((byte[])any_bytes);
        LOOPBACK = new InetAddress((byte[])localhost_bytes, (String)"localhost");
        InetAddress.oneTimeInitialization((boolean)false);
        ObjectStreamField[] objectStreamFieldArray = new ObjectStreamField[3];
        objectStreamFieldArray[0] = new ObjectStreamField((String)"address", (Class)Integer.TYPE);
        objectStreamFieldArray[1] = new ObjectStreamField((String)"family", (Class)Integer.TYPE);
        Class clazz = java.lang.String.class;
        objectStreamFieldArray[2] = new ObjectStreamField((String)"hostName", (Class)clazz);
        serialPersistentFields = objectStreamFieldArray;
    }

    private static native void oneTimeInitialization(boolean var0);

    InetAddress(byte[] byArray) {
        this.ipaddress = byArray;
    }

    private InetAddress(byte[] byArray, String string) {
        this.ipaddress = byArray;
        this.hostName = string;
    }

    static byte[] addressOf(int n) {
        int n2 = n;
        byte[] byArray = new byte[4];
        byArray[3] = (byte)(n2 & 0xFF);
        byArray[2] = (byte)((n2 >>>= 8) & 0xFF);
        byArray[1] = (byte)((n2 >>>= 8) & 0xFF);
        byArray[0] = (byte)((n2 >>>= 8) & 0xFF);
        return byArray;
    }

    CacheElement cacheElement() {
        return this.new CacheElement();
    }

    public boolean equals(Object object) {
        if (object == null) {
            return false;
        }
        if (object.getClass() != this.getClass()) {
            return false;
        }
        byte[] byArray = ((InetAddress)object).ipaddress;
        int n = 0;
        while (n < byArray.length) {
            if (byArray[n] != this.ipaddress[n]) {
                return false;
            }
            ++n;
        }
        return true;
    }

    public byte[] getAddress() {
        return (byte[])this.ipaddress.clone();
    }

    public static InetAddress[] getAllByName(String string) throws UnknownHostException {
        if (string == null) throw new UnknownHostException((String)Msg.getString((String)"K0038"));
        if (string.length() == 0) {
            throw new UnknownHostException((String)Msg.getString((String)"K0038"));
        }
        if (InetAddress.isHostName((String)string)) {
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager == null) return InetAddress.getAliasesByNameImpl((String)string);
            securityManager.checkConnect((String)string, (int)-1);
            return InetAddress.getAliasesByNameImpl((String)string);
        }
        byte[] byArray = new byte[4];
        InetAddress.intToBytes((int)InetAddress.inetAddr((String)string), (byte[])byArray, (int)0);
        return new InetAddress[]{new InetAddress((byte[])byArray)};
    }

    public static InetAddress getByName(String string) throws UnknownHostException {
        if (string == null) return LOOPBACK;
        if (string.length() == 0) {
            return LOOPBACK;
        }
        if (string.equals((Object)"0")) {
            return ANY;
        }
        if (InetAddress.isHostName((String)string)) {
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager == null) return InetAddress.lookupHostByName((String)string);
            securityManager.checkConnect((String)string, (int)-1);
            return InetAddress.lookupHostByName((String)string);
        }
        byte[] byArray = new byte[4];
        InetAddress.intToBytes((int)InetAddress.inetAddr((String)string), (byte[])byArray, (int)0);
        return new InetAddress((byte[])byArray);
    }

    public String getHostAddress() {
        return InetAddress.inetNtoaImpl((int)InetAddress.bytesToInt((byte[])this.ipaddress, (int)0));
    }

    public String getHostName() {
        int n = 0;
        try {
            if (this.hostName == null) {
                n = InetAddress.bytesToInt((byte[])this.ipaddress, (int)0);
                if (n == 0) {
                    this.hostName = InetAddress.inetNtoaImpl((int)n);
                    return this.hostName;
                }
                this.hostName = InetAddress.getHostByAddrImpl((byte[])this.ipaddress).hostName;
                if (this.hostName.equals((Object)"localhost") && this.ipaddress.length == 4 && n != 2130706433) {
                    this.hostName = InetAddress.inetNtoaImpl((int)n);
                    return this.hostName;
                }
            }
        }
        catch (UnknownHostException unknownHostException) {
            this.hostName = InetAddress.inetNtoaImpl((int)n);
            return this.hostName;
        }
        SecurityManager securityManager = System.getSecurityManager();
        try {
            if (securityManager == null) return this.hostName;
            if (!InetAddress.isHostName((String)this.hostName)) return this.hostName;
            securityManager.checkConnect((String)this.hostName, (int)-1);
            return this.hostName;
        }
        catch (SecurityException securityException) {
            n = InetAddress.bytesToInt((byte[])this.ipaddress, (int)0);
            return InetAddress.inetNtoaImpl((int)n);
        }
    }

    public static InetAddress getLocalHost() throws UnknownHostException {
        String string = InetAddress.getHostNameImpl();
        SecurityManager securityManager = System.getSecurityManager();
        try {
            if (securityManager != null) {
                securityManager.checkConnect((String)string, (int)-1);
            }
        }
        catch (SecurityException securityException) {
            return LOOPBACK;
        }
        return InetAddress.lookupHostByName((String)string);
    }

    public int hashCode() {
        return InetAddress.bytesToInt((byte[])this.ipaddress, (int)0);
    }

    public boolean isMulticastAddress() {
        if ((this.ipaddress[0] & 0xFF) >>> 4 != 14) return false;
        return true;
    }

    static synchronized InetAddress lookupHostByName(String string) throws UnknownHostException {
        InetAddress inetAddress;
        int n = -1;
        String string2 = (String)AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"networkaddress.cache.ttl"));
        try {
            if (string2 != null) {
                n = Integer.decode((String)string2).intValue();
            }
        }
        catch (NumberFormatException numberFormatException) {}
        CacheElement cacheElement = null;
        if (n == 0) {
            Cache.clear();
        } else {
            cacheElement = Cache.get((String)string);
            if (cacheElement != null && n > 0 && cacheElement.timeAdded + (long)(n * 1000) < System.currentTimeMillis()) {
                cacheElement = null;
            }
        }
        if (cacheElement != null) {
            return cacheElement.inetAddress();
        }
        try {
            inetAddress = InetAddress.getHostByNameImpl((String)string, (boolean)InetAddress.preferIPv6Addresses());
        }
        catch (UnknownHostException unknownHostException) {
            throw new UnknownHostException((String)(String.valueOf((Object)string) + " - " + unknownHostException.getMessage()));
        }
        Cache.add((InetAddress)inetAddress);
        return inetAddress;
    }

    static native InetAddress[] getAliasesByNameImpl(String var0) throws UnknownHostException;

    static native InetAddress getHostByAddrImpl(byte[] var0) throws UnknownHostException;

    static int inetAddr(String string) throws UnknownHostException {
        if (string.equals((Object)"255.255.255.255")) {
            return -1;
        }
        int n = InetAddress.inetAddrImpl((String)string);
        return n;
    }

    static native int inetAddrImpl(String var0) throws UnknownHostException;

    static native String inetNtoaImpl(int var0);

    static native InetAddress getHostByNameImpl(String var0, boolean var1) throws UnknownHostException;

    static native String getHostNameImpl();

    static String getHostNameInternal(String string) throws UnknownHostException {
        if (string == null) return LOOPBACK.getHostAddress();
        if (string.length() == 0) {
            return LOOPBACK.getHostAddress();
        }
        if (!InetAddress.isHostName((String)string)) return string;
        return InetAddress.lookupHostByName((String)string).getHostAddress();
    }

    public String toString() {
        return String.valueOf((Object)this.getHostName()) + "/" + this.getHostAddress();
    }

    private static boolean isHostName(String string) {
        int n = 0;
        int n2 = 0;
        int n3 = string.length();
        if (n3 > 15) {
            return true;
        }
        n2 = 0;
        while (n2 < n3) {
            char c = string.charAt((int)n2);
            if (c == '.') {
                ++n;
            } else if (!Character.isDigit((char)c)) {
                return true;
            }
            ++n2;
        }
        if (n != 3) return true;
        if (string.charAt((int)(n3 - 1)) != '.') return false;
        return true;
    }

    static void intToBytes(int n, byte[] byArray, int n2) {
        byArray[n2] = (byte)(n >> 24 & 0xFF);
        byArray[n2 + 1] = (byte)(n >> 16 & 0xFF);
        byArray[n2 + 2] = (byte)(n >> 8 & 0xFF);
        byArray[n2 + 3] = (byte)(n & 0xFF);
    }

    static int bytesToInt(byte[] byArray, int n) {
        return byArray[n + 3] & 0xFF | (byArray[n + 2] & 0xFF) << 8 | (byArray[n + 1] & 0xFF) << 16 | (byArray[n] & 0xFF) << 24;
    }

    static boolean preferIPv6Addresses() {
        return false;
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        ObjectOutputStream.PutField putField = objectOutputStream.putFields();
        if (this.ipaddress == null) {
            putField.put((String)"address", (int)0);
        } else {
            putField.put((String)"address", (int)InetAddress.bytesToInt((byte[])this.ipaddress, (int)0));
        }
        putField.put((String)"family", (int)this.family);
        putField.put((String)"hostName", (Object)this.hostName);
        objectOutputStream.writeFields();
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        ObjectInputStream.GetField getField = objectInputStream.readFields();
        int n = getField.get((String)"address", (int)0);
        this.ipaddress = new byte[4];
        InetAddress.intToBytes((int)n, (byte[])this.ipaddress, (int)0);
        this.hostName = (String)getField.get((String)"hostName", null);
        this.family = getField.get((String)"family", (int)2);
    }

    static class Cache {
        static int maxSize = 5;
        private static int size = 0;
        private static CacheElement head;

        Cache() {
        }

        static void clear() {
            size = 0;
            head = null;
        }

        static void add(InetAddress inetAddress) {
            CacheElement cacheElement = inetAddress.cacheElement();
            if (size < maxSize) {
                ++size;
            } else {
                Cache.deleteTail();
            }
            cacheElement.next = head;
            head = cacheElement;
        }

        static CacheElement get(String string) {
            CacheElement cacheElement = null;
            CacheElement cacheElement2 = head;
            boolean bl = true;
            while (cacheElement2 != null && (bl = !string.equals((Object)cacheElement2.hostName()))) {
                cacheElement = cacheElement2;
                cacheElement2 = cacheElement2.next;
            }
            if (bl) {
                return null;
            }
            Cache.moveToHead((CacheElement)cacheElement2, cacheElement);
            return cacheElement2;
        }

        private static void deleteTail() {
            if (size == 0) {
                return;
            }
            if (1 == size) {
                head = null;
            }
            CacheElement cacheElement = null;
            CacheElement cacheElement2 = head;
            while (cacheElement2.next != null) {
                cacheElement = cacheElement2;
                cacheElement2 = cacheElement2.next;
            }
            cacheElement.next = null;
        }

        private static void moveToHead(CacheElement cacheElement, CacheElement cacheElement2) {
            if (cacheElement2 == null) {
                head = cacheElement;
                return;
            }
            cacheElement2.next = cacheElement.next;
            cacheElement.next = head;
            head = cacheElement;
        }
    }

    class CacheElement {
        public CacheElement() {
        }

        long timeAdded = System.currentTimeMillis();
        CacheElement next;

        String hostName() {
            return InetAddress.this.hostName;
        }

        InetAddress inetAddress() {
            return InetAddress.this;
        }
    }
}

