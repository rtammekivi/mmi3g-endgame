/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.connection.serversocket;

import com.ibm.oti.connection.ConnectionUtil;
import com.ibm.oti.connection.CreateConnection;
import com.ibm.oti.connection.socket.Socket;
import com.ibm.oti.util.Msg;
import java.io.IOException;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.SocketException;
import javax.microedition.io.StreamConnection;
import javax.microedition.io.StreamConnectionNotifier;

public class Connection
implements CreateConnection,
StreamConnectionNotifier {
    static final int DEFAULT_TIMEOUT = 8000;
    private boolean closed = false;
    private int timeout = 0;
    private int backlog = 50;
    private ServerSocket socket;

    public void setParameters(String string, int n, boolean bl) throws IOException {
        String[][] stringArray = ConnectionUtil.NO_PARAMETERS;
        int n2 = string.indexOf(59);
        if (n2 != -1) {
            stringArray = ConnectionUtil.getParameters(string.substring(n2 + 1));
            string = string.substring(0, n2);
        }
        this.setParameters(string, stringArray, n, bl);
    }

    private void setParameters(String string, String[][] stringArray, int n, boolean bl) throws IOException {
        int[] nArray = new int[1];
        int n2 = 0;
        while (n2 < stringArray.length) {
            String string2 = stringArray[n2][0];
            stringArray[n2][0] = stringArray[n2][0].toLowerCase();
            if (ConnectionUtil.intParam("so_timeout", stringArray[n2], 1, nArray)) {
                this.timeout = nArray[0];
            } else if (ConnectionUtil.intParam("backlog", stringArray[n2], 1, nArray)) {
                this.backlog = nArray[0];
            } else {
                throw new IllegalArgumentException(Msg.getString("K00a5", string2));
            }
            ++n2;
        }
        if (bl && this.timeout == 0) {
            this.timeout = 8000;
        }
        nArray[0] = 0;
        Socket.parseURL(string, nArray, false, true);
        try {
            this.socket = new ServerSocket(nArray[0]);
        }
        catch (SocketException socketException) {
            throw new IOException(socketException.getMessage());
        }
    }

    public void close() throws IOException {
        this.closed = true;
        this.socket.close();
    }

    public StreamConnection acceptAndOpen() throws IOException {
        if (this.closed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        try {
            java.net.Socket socket = this.socket.accept();
            com.ibm.oti.connection.socket.Connection connection = new com.ibm.oti.connection.socket.Connection(socket);
            return connection;
        }
        catch (SocketException socketException) {
            throw new IOException(socketException.getMessage());
        }
    }

    public String getLocalAddress() throws IOException {
        if (this.closed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        InetAddress inetAddress = this.socket.getInetAddress();
        String string = inetAddress.getHostAddress();
        if (string.equals("0.0.0.0")) {
            return InetAddress.getLocalHost().getHostAddress();
        }
        return string;
    }

    public int getLocalPort() throws IOException {
        if (this.closed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        return this.socket.getLocalPort();
    }
}

