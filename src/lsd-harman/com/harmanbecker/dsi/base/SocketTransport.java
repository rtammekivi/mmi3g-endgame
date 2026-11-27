/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.Transport;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetAddress;
import java.net.Socket;
import org.dsi.ifc.base.DSINonFatalException;

public class SocketTransport
implements Transport {
    private String host;
    private int port;
    private Socket clientSocket;
    private boolean serverChannel;
    private int retries;
    private long timeout;

    public SocketTransport(String string, int n, int n2, long l) {
        this.retries = n2;
        this.timeout = l;
        this.init(string, n, null);
    }

    public void open() throws DSINonFatalException {
        if (null == this.clientSocket) {
            int n = this.retries;
            long l = System.currentTimeMillis() + this.timeout;
            while (0 < n && null == this.clientSocket && System.currentTimeMillis() < l) {
                try {
                    this.clientSocket = new Socket(this.host, this.port);
                    this.clientSocket.setReceiveBufferSize(4096);
                    this.clientSocket.setSendBufferSize(4096);
                    this.clientSocket.setTcpNoDelay(false);
                    this.clientSocket.setSoTimeout(1000);
                }
                catch (IOException iOException) {
                    --n;
                }
            }
            if (0 == n || null == this.clientSocket) {
                throw new DSINonFatalException("cannot create socket connection to service adapter server '" + this.host + ":" + this.port + "'!");
            }
        }
    }

    public void close() throws DSINonFatalException {
        if (!this.serverChannel && null != this.clientSocket) {
            try {
                this.clientSocket.close();
                this.clientSocket = null;
            }
            catch (IOException iOException) {
                DSINonFatalException dSINonFatalException = new DSINonFatalException(iOException.getMessage());
                throw dSINonFatalException;
            }
            this.clientSocket = null;
        }
    }

    public InputStream getInputStream() throws IOException {
        if (this.clientSocket == null) {
            return null;
        }
        return this.clientSocket.getInputStream();
    }

    public OutputStream getOutputStream() throws IOException {
        if (this.clientSocket == null) {
            return null;
        }
        return this.clientSocket.getOutputStream();
    }

    public String toString() {
        return "SocketTransport(" + this.host + ":" + this.port + ")";
    }

    private void init(String string, int n, Socket socket) {
        this.host = string;
        this.port = n;
        this.clientSocket = socket;
        if (null != socket) {
            this.port = socket.getPort();
            InetAddress inetAddress = socket.getInetAddress();
            if (null != inetAddress) {
                this.host = inetAddress.getHostAddress();
            }
        }
        if (0 == string.length() && 0 == n && null != socket) {
            this.serverChannel = true;
        } else {
            this.serverChannel = false;
        }
    }
}

