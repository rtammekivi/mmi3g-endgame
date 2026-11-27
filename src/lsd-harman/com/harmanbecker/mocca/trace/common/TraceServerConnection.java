/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.common;

import com.harmanbecker.mocca.trace.scopes.ScopeManager;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.Socket;

public class TraceServerConnection {
    private InputStream mInputStream;
    private OutputStream mOutputStream;
    private final ScopeManager mScopeManager;

    public TraceServerConnection(ScopeManager scopeManager) {
        this.mScopeManager = scopeManager;
    }

    private static byte getByte(int n, int n2) {
        byte by = 0;
        by = (byte)(n >> (4 - n2 << 3) & 0xFF);
        return by;
    }

    public void connect() throws Exception {
        String string = System.getProperty("os.name");
        if (string.startsWith("Windows")) {
            Socket socket = new Socket((String)null, 65218);
            socket.setTcpNoDelay(true);
            int n = this.mScopeManager.getProcessID();
            byte[] byArray = new byte[]{TraceServerConnection.getByte(n, 4), TraceServerConnection.getByte(n, 3), TraceServerConnection.getByte(n, 2), TraceServerConnection.getByte(n, 1)};
            socket.getOutputStream().write(byArray, 0, 4);
            this.mOutputStream = socket.getOutputStream();
            this.mInputStream = socket.getInputStream();
        } else if (string.equals("QNX")) {
            FileOutputStream fileOutputStream = new FileOutputStream("/dev/mv2trace/register");
            fileOutputStream.write(("mk:" + this.mScopeManager.getProcessName()).getBytes());
            fileOutputStream.close();
            File file = new File("/dev/mv2trace/" + this.mScopeManager.getProcessName());
            this.mOutputStream = new FileOutputStream(file);
            this.mInputStream = new FileInputStream(file);
        } else {
            throw new Exception("Unsupported operating system " + string);
        }
    }

    public void disconnect() throws Exception {
        String property = System.getProperty("os.name");
        this.mOutputStream.close();
        this.mInputStream.close();
        if (property.equals("windows")) {
        } else {
            if (property.equals("QNX")) {
                FileOutputStream fileOutputStream = new FileOutputStream("/dev/mv2trace/register");
                fileOutputStream.write(new StringBuffer().append("rm:").append(this.mScopeManager.getProcessName()).toString().getBytes());
                fileOutputStream.close();
            } else {
                throw new Exception(new StringBuffer().append("Unsupported operating system ").append(property).toString());
            }
        }
    }

    public InputStream getInputStream() {
        return this.mInputStream;
    }

    public OutputStream getOutputStream() {
        return this.mOutputStream;
    }
}

