/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.Transport;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import org.dsi.ifc.base.DSINonFatalException;

public class QMPTransport
implements Transport {
    public static final String CHANNEL_NAME_DEFAULT = "/dev/dsi/data";
    public static final int INITIAL_RECEIVEBUFFERSIZE = 4096;
    public static final int INITIAL_SENDBUFFERSIZE = 4096;
    private static final long FALLBACK_DELAY = 200L;
    private static final long FALLBACK_TIMEOUT = 2000L;
    private String channelName;
    private File channelPath;
    private int retries;
    private long timeout;
    private InputStream in;
    private OutputStream out;

    public QMPTransport(String string, int n, long l) {
        if (string == null || string.length() == 0) {
            this.channelName = CHANNEL_NAME_DEFAULT;
        } else {
            this.channelName = string;
        }
        this.retries = n;
        this.timeout = l;
        if (this.retries < 2 || this.timeout < 1000L) {
            this.retries = 10;
            this.timeout = 2000L;
        }
    }

    public void close() throws DSINonFatalException {
        try {
            if (this.in != null) {
                this.in.close();
                this.in = null;
            }
        }
        catch (IOException iOException) {
            throw new DSINonFatalException("QMPTransport: exception in in.close() " + iOException.getMessage());
        }
        try {
            if (this.out != null) {
                this.out.close();
                this.out = null;
            }
        }
        catch (IOException iOException) {
            throw new DSINonFatalException("QMPTransport: exception in out.close() " + iOException.getMessage());
        }
    }

    public InputStream getInputStream() throws IOException {
        return this.in;
    }

    public OutputStream getOutputStream() throws IOException {
        return this.out;
    }

    public void open() throws DSINonFatalException {
        int n = 0;
        this.channelPath = new File(this.channelName);
        long l = this.timeout / (long)this.retries;
        if (l == 0L) {
            l = 200L;
        }
        long l2 = System.currentTimeMillis() + this.timeout;
        while (n < this.retries && System.currentTimeMillis() < l2) {
            try {
                if (this.channelPath.canRead() && this.channelPath.canWrite()) {
                    this.in = new FileInputStream(this.channelPath);
                    this.out = new FileOutputStream(this.channelPath);
                }
            }
            catch (FileNotFoundException fileNotFoundException) {
                // empty catch block
            }
            if (null == this.in || null == this.out) {
                ++n;
                this.delay(l);
                continue;
            }
            break;
        }
        if (this.in == null || this.out == null) {
            throw new DSINonFatalException("QMPTransport: could not attach to " + this.channelName);
        }
    }

    public String toString() {
        return "QMPTransport(" + this.channelName + ")";
    }

    protected void delay(long l) {
        try {
            Thread.sleep(l);
        }
        catch (InterruptedException interruptedException) {
            return;
        }
    }
}

