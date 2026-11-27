/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.connection.comm;

import com.ibm.oti.connection.ConnectionUtil;
import com.ibm.oti.connection.CreateConnection;
import com.ibm.oti.connection.DataConnection;
import com.ibm.oti.connection.comm.CommInputStream;
import com.ibm.oti.connection.comm.CommOutputStream;
import com.ibm.oti.util.Msg;
import java.io.IOException;
import java.io.InputStream;
import java.io.InterruptedIOException;
import java.io.OutputStream;
import javax.microedition.io.StreamConnection;

public class Connection
extends DataConnection
implements CreateConnection,
StreamConnection {
    private static final int DEFAULT_TIMEOUT = 3000;
    private static final int PARITY_NONE = 0;
    private static final int PARITY_ODD = 1;
    private static final int PARITY_EVEN = 2;
    private static final int UNOPENED = 0;
    private static final int OPEN = 1;
    private static final int CLOSED = 2;
    private boolean open = false;
    private boolean throwTimeout = false;
    private boolean implOpen = false;
    private int access = 3;
    private int osHandle = 0;
    private int timeout = 5000;
    private int inputStatus = 0;
    private int outputStatus = 0;

    public void setParameters(String string, int n, boolean bl) throws IOException {
        String[][] stringArray = ConnectionUtil.NO_PARAMETERS;
        int n2 = string.indexOf(59);
        if (n2 != -1) {
            stringArray = ConnectionUtil.getParameters(string.substring(n2 + 1));
            string = string.substring(0, n2);
        }
        this.setParameters(string, stringArray, n, bl);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    private void setParameters(String string, String[][] stringArray, int n, boolean bl) throws IOException {
        int n2;
        this.access = n;
        this.throwTimeout = bl;
        try {
            n2 = Integer.parseInt(string);
        }
        catch (NumberFormatException numberFormatException) {
            n2 = -1;
        }
        if (n2 < 0) {
            throw new IllegalArgumentException(string);
        }
        int n3 = 9600;
        int n4 = 8;
        int n5 = 1;
        int n6 = 0;
        boolean bl2 = false;
        boolean bl3 = false;
        boolean bl4 = true;
        int n7 = 0;
        while (n7 < stringArray.length) {
            String string2 = stringArray[n7][0].toLowerCase();
            String string3 = stringArray[n7][1].toLowerCase();
            if (string2.equals("baudrate")) {
                try {
                    n3 = Integer.parseInt(string3);
                }
                catch (NumberFormatException numberFormatException) {
                    throw new IllegalArgumentException(string3);
                }
            }
            if (string2.equals("bitsperchar")) {
                if (string3.equals("5")) {
                    n4 = 5;
                } else if (string3.equals("6")) {
                    n4 = 6;
                } else if (string3.equals("7")) {
                    n4 = 7;
                } else {
                    if (!string3.equals("8")) throw new IllegalArgumentException(string3);
                    n4 = 8;
                }
            } else if (string2.equals("parity")) {
                if (string3.equals("odd")) {
                    n6 = 1;
                } else if (string3.equals("even")) {
                    n6 = 2;
                } else {
                    if (!string3.equals("none")) throw new IllegalArgumentException(string3);
                    n6 = 0;
                }
            } else if (string2.equals("stopbits")) {
                if (string3.equals("1")) {
                    n5 = 1;
                } else {
                    if (!string3.equals("2")) throw new IllegalArgumentException(string3);
                    n5 = 2;
                }
            } else if (string2.equals("autocts")) {
                if (string3.equals("on")) {
                    bl3 = true;
                } else if (!string3.equals("off")) {
                    throw new IllegalArgumentException(string3);
                }
            } else if (string2.equals("autorts")) {
                if (string3.equals("on")) {
                    bl2 = true;
                } else if (!string3.equals("off")) {
                    throw new IllegalArgumentException(string3);
                }
            } else if (string2.equals("blocking")) {
                if (string3.equals("off")) {
                    bl4 = false;
                } else if (!string3.equals("on")) {
                    throw new IllegalArgumentException(string3);
                }
            } else {
                if (!string2.equals("timeout")) throw new IllegalArgumentException(string2);
                try {
                    this.timeout = Integer.parseInt(string3);
                }
                catch (NumberFormatException numberFormatException) {
                    this.timeout = -1;
                }
                if (this.timeout < 0) {
                    throw new IllegalArgumentException(string3);
                }
            }
            ++n7;
        }
        switch (n3) {
            case 300: 
            case 1200: 
            case 2400: 
            case 4800: 
            case 9600: 
            case 19200: 
            case 38400: 
            case 57600: 
            case 115200: {
                break;
            }
            default: {
                throw new IllegalArgumentException(Integer.toString(n3));
            }
        }
        if (bl4 && this.timeout == 0) {
            this.timeout = 3000;
        }
        if (!bl4) {
            this.timeout = 0;
        }
        this.osHandle = this.openImpl(n2);
        this.configureImpl(this.osHandle, n3, n4, n5, n6, bl2, bl3, this.timeout);
        this.open = true;
        this.implOpen = true;
    }

    private native int openImpl(int var1) throws IOException;

    private native void configureImpl(int var1, int var2, int var3, int var4, int var5, boolean var6, boolean var7, int var8) throws IOException;

    public void close() throws IOException {
        if (this.open) {
            if (this.inputStatus != 1 && this.outputStatus != 1 && this.implOpen) {
                this.implOpen = false;
                this.closeImpl(this.osHandle);
            }
            this.open = false;
        }
    }

    private native void closeImpl(int var1) throws IOException;

    void closeStream(boolean bl) throws IOException {
        boolean bl2 = false;
        if (bl) {
            this.inputStatus = 2;
            bl2 = this.outputStatus == 2 || this.outputStatus == 0 && !this.open;
        } else {
            this.outputStatus = 2;
            boolean bl3 = bl2 = this.inputStatus == 2 || this.inputStatus == 0 && !this.open;
        }
        if (bl2) {
            this.implOpen = false;
            this.closeImpl(this.osHandle);
        }
    }

    public InputStream openInputStream() throws IOException {
        if (this.open) {
            if (this.inputStatus != 0) {
                throw new IOException(Msg.getString("K0192"));
            }
            if (this.access == 1 || this.access == 3) {
                this.inputStatus = 1;
                return new CommInputStream(this);
            }
            throw new IOException(Msg.getString("K00a9"));
        }
        throw new IOException(Msg.getString("K00ac"));
    }

    public OutputStream openOutputStream() throws IOException {
        if (this.open) {
            if (this.outputStatus != 0) {
                throw new IOException(Msg.getString("K0192"));
            }
            if (this.access == 2 || this.access == 3) {
                this.outputStatus = 1;
                return new CommOutputStream(this);
            }
            throw new IOException(Msg.getString("K00aa"));
        }
        throw new IOException(Msg.getString("K00ac"));
    }

    int read(byte[] byArray, int n, int n2) throws IOException {
        if (n2 != 0) {
            int n3;
            long l = System.currentTimeMillis();
            do {
                if ((n3 = this.readImpl(this.osHandle, byArray, n, n2)) <= 0) continue;
                return n3;
            } while (n3 == 0 && System.currentTimeMillis() - l < (long)this.timeout);
            if (!this.throwTimeout) {
                return n3;
            }
            InterruptedIOException interruptedIOException = new InterruptedIOException(Msg.getString("K00df"));
            interruptedIOException.bytesTransferred = n3;
            throw interruptedIOException;
        }
        return 0;
    }

    private native int readImpl(int var1, byte[] var2, int var3, int var4) throws IOException;

    int write(byte[] byArray, int n, int n2) throws IOException {
        if (n2 != 0) {
            int n3 = this.writeImpl(this.osHandle, byArray, n, n2);
            if (!this.throwTimeout || n3 == n2) {
                return n3;
            }
            InterruptedIOException interruptedIOException = new InterruptedIOException(Msg.getString("K00df"));
            interruptedIOException.bytesTransferred = n3;
            throw interruptedIOException;
        }
        return 0;
    }

    private native int writeImpl(int var1, byte[] var2, int var3, int var4) throws IOException;

    int available() throws IOException {
        return this.availableImpl(this.osHandle);
    }

    private native int availableImpl(int var1) throws IOException;
}

