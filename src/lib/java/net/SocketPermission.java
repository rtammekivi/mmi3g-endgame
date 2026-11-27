/*
 * Decompiled with CFR 0.152.
 */
package java.net;

import com.ibm.oti.util.Msg;
import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.Serializable;
import java.net.InetAddress;
import java.net.SocketPermissionCollection;
import java.net.UnknownHostException;
import java.security.Permission;
import java.security.PermissionCollection;

public final class SocketPermission
extends Permission
implements Serializable {
    private static final long serialVersionUID = -7204263841984476862L;
    static final int SP_CONNECT = 1;
    static final int SP_LISTEN = 2;
    static final int SP_ACCEPT = 4;
    static final int SP_RESOLVE = 8;
    private static final String[] actionNames = new String[]{"", "connect", "listen", "", "accept", "", "", "", "resolve"};
    private transient boolean isPartialWild = false;
    private transient boolean isWild = false;
    private static final int HIGHEST_PORT = 65535;
    private static final int LOWEST_PORT = 0;
    transient String hostName;
    transient String ipString;
    transient boolean resolved = false;
    transient int portMin = 0;
    transient int portMax = 65535;
    private String actions;
    transient int actionsMask = 8;

    public SocketPermission(String string, String string2) {
        super(string.equals("") ? "localhost" : string);
        this.hostName = this.getHostString(string);
        if (string2 == null) {
            throw new NullPointerException();
        }
        if (string2.equals("")) {
            throw new IllegalArgumentException();
        }
        this.setActions(string2);
        this.actions = this.toCanonicalActionString(string2);
        this.parsePort(string);
    }

    public boolean equals(Object object) {
        if (this == object) {
            return true;
        }
        if (this.getClass() != object.getClass()) {
            return false;
        }
        SocketPermission socketPermission = (SocketPermission)object;
        if (!(this.hostName.equals(socketPermission.hostName) || this.getIPString() != null && this.ipString.equals(socketPermission.getIPString()))) {
            return false;
        }
        if (this.portMin != socketPermission.portMin) {
            return false;
        }
        if (this.portMax != socketPermission.portMax) {
            return false;
        }
        return this.actionsMask == socketPermission.actionsMask;
    }

    public int hashCode() {
        return this.hostName.hashCode() ^ this.actionsMask ^ this.portMin ^ this.portMax;
    }

    public String getActions() {
        return this.actions;
    }

    private void setActions(String string) throws IllegalArgumentException {
        if (string.equals("")) {
            return;
        }
        boolean bl = true;
        StringBuffer stringBuffer = new StringBuffer();
        int n = 0;
        int n2 = string.length();
        while (bl) {
            String string2;
            char c;
            stringBuffer.setLength(0);
            while (n < n2 && (c = string.charAt(n++)) != ',') {
                stringBuffer.append(c);
            }
            if (n == n2) {
                bl = false;
            }
            if ((string2 = stringBuffer.toString().trim().toLowerCase()).equals(actionNames[1])) {
                this.actionsMask |= 1;
                continue;
            }
            if (string2.equals(actionNames[2])) {
                this.actionsMask |= 2;
                continue;
            }
            if (string2.equals(actionNames[4])) {
                this.actionsMask |= 4;
                continue;
            }
            if (string2.equals(actionNames[8])) continue;
            throw new IllegalArgumentException(Msg.getString("K0048", string2));
        }
    }

    public boolean implies(Permission permission) {
        SocketPermission socketPermission;
        try {
            socketPermission = (SocketPermission)permission;
        }
        catch (ClassCastException classCastException) {
            return false;
        }
        if ((this.actionsMask & socketPermission.actionsMask) != socketPermission.actionsMask) {
            return false;
        }
        if (!(permission.getActions().equals("resolve") || socketPermission.portMin >= this.portMin && socketPermission.portMax <= this.portMax)) {
            return false;
        }
        return this.checkHost(socketPermission);
    }

    public PermissionCollection newPermissionCollection() {
        return new SocketPermissionCollection();
    }

    private void parsePort(String string) throws IllegalArgumentException {
        int n = -1;
        int n2 = -1;
        int n3 = string.indexOf(58);
        if (n3 > -1) {
            try {
                n2 = string.length();
                n = string.indexOf(45, n3);
                if (n == n3 + 1) {
                    this.portMax = Integer.parseInt(string.substring(n3 + 2, n2));
                } else if (n != -1 && n != n2 - 1) {
                    this.portMin = Integer.parseInt(string.substring(n3 + 1, n));
                    this.portMax = Integer.parseInt(string.substring(n + 1, n2));
                } else if (n == -1) {
                    this.portMax = this.portMin = Integer.parseInt(string.substring(n3 + 1, n2));
                } else {
                    this.portMin = Integer.parseInt(string.substring(n3 + 1, n));
                }
                if (this.portMax < this.portMin) {
                    throw new IllegalArgumentException(Msg.getString("K0049"));
                }
            }
            catch (NumberFormatException numberFormatException) {
                throw new IllegalArgumentException(Msg.getString("K004a"));
            }
        }
    }

    private String toCanonicalActionString(String string) {
        if (string == null || string.equals("") || this.actionsMask == 8) {
            return actionNames[8];
        }
        StringBuffer stringBuffer = new StringBuffer();
        if ((this.actionsMask & 1) == 1) {
            stringBuffer.append(',');
            stringBuffer.append(actionNames[1]);
        }
        if ((this.actionsMask & 2) == 2) {
            stringBuffer.append(',');
            stringBuffer.append(actionNames[2]);
        }
        if ((this.actionsMask & 4) == 4) {
            stringBuffer.append(',');
            stringBuffer.append(actionNames[4]);
        }
        stringBuffer.append(',');
        stringBuffer.append(actionNames[8]);
        this.actions = stringBuffer.substring(1, stringBuffer.length());
        return this.actions;
    }

    private String getIPString() {
        if (!this.resolved) {
            try {
                this.ipString = InetAddress.getHostNameInternal(this.hostName);
            }
            catch (UnknownHostException unknownHostException) {}
            this.resolved = true;
        }
        return this.ipString;
    }

    private String getHostString(String string) throws IllegalArgumentException {
        int n = -1;
        n = string.indexOf(58);
        this.isPartialWild = string.length() > 0 && string.charAt(0) == '*';
        if (this.isPartialWild) {
            this.resolved = true;
            this.isWild = string.length() == 1;
            if (this.isWild) {
                return string;
            }
            if (n > -1) {
                string = string.substring(0, n);
            }
            return string.toLowerCase();
        }
        String string2 = n > -1 ? string.substring(0, n) : string;
        return string2.toLowerCase();
    }

    boolean checkHost(SocketPermission socketPermission) {
        if (this.isPartialWild) {
            if (this.isWild) {
                return true;
            }
            int n = this.hostName.length() - 1;
            return socketPermission.hostName.regionMatches(socketPermission.hostName.length() - n, this.hostName, 1, n);
        }
        return this.getIPString() != null && this.ipString.equals(socketPermission.getIPString()) || this.hostName.equals(socketPermission.hostName);
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.defaultWriteObject();
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        objectInputStream.defaultReadObject();
        this.isPartialWild = false;
        this.isWild = false;
        this.portMin = 0;
        this.portMax = 65535;
        this.actionsMask = 8;
        SocketPermission socketPermission = this;
        this.hostName = socketPermission.getHostString(socketPermission.getName());
        this.parsePort(this.getName());
        this.setActions(this.actions);
    }
}

