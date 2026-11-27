/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSILog;
import java.io.BufferedOutputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.OutputStream;
import java.net.ServerSocket;
import java.net.Socket;
import java.net.SocketException;
import java.util.LinkedList;

public class DSILogServer {
    private int port;
    private DSILogServerConnector connector;
    private LinkedList clients;
    private boolean activeServerThread;

    public DSILogServer(int n) {
        this.port = n;
        this.clients = new LinkedList();
        this.activeServerThread = false;
    }

    public void start() {
        try {
            this.connector = new DSILogServerConnector(this, this.port);
            this.connector.start();
            this.activeServerThread = true;
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
    }

    public void interrupt() {
        try {
            for (int i = 0; i < this.clients.size(); ++i) {
                Socket socket = (Socket)this.clients.get(i);
                socket.close();
            }
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
        this.activeServerThread = false;
    }

    protected void addClientSocket(Socket socket) {
        this.clients.add(socket);
    }

    public void write(DSILog.JDSILogEntry jDSILogEntry) {
        if (null != jDSILogEntry) {
            try {
                for (int i = 0; i < this.clients.size(); ++i) {
                    Socket socket = (Socket)this.clients.get(i);
                    if (null != socket) {
                        try {
                            OutputStream outputStream = socket.getOutputStream();
                            BufferedOutputStream bufferedOutputStream = new BufferedOutputStream(outputStream);
                            DataOutputStream dataOutputStream = new DataOutputStream(bufferedOutputStream);
                            dataOutputStream.writeByte(2);
                            dataOutputStream.writeInt(jDSILogEntry.id);
                            dataOutputStream.writeInt(jDSILogEntry.level);
                            dataOutputStream.writeLong(jDSILogEntry.time);
                            dataOutputStream.writeUTF(jDSILogEntry.scope);
                            dataOutputStream.writeUTF(jDSILogEntry.msg);
                            dataOutputStream.flush();
                            continue;
                        }
                        catch (SocketException socketException) {
                            // empty catch block
                        }
                    }
                }
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }

    public void write(long l, byte[] byArray) {
        if (null != byArray) {
            try {
                for (int i = 0; i < this.clients.size(); ++i) {
                    Socket socket = (Socket)this.clients.get(i);
                    if (null != socket) {
                        try {
                            OutputStream outputStream = socket.getOutputStream();
                            BufferedOutputStream bufferedOutputStream = new BufferedOutputStream(outputStream);
                            DataOutputStream dataOutputStream = new DataOutputStream(bufferedOutputStream);
                            dataOutputStream.writeByte(3);
                            dataOutputStream.writeLong(l);
                            dataOutputStream.writeInt(byArray.length);
                            dataOutputStream.write(byArray);
                            dataOutputStream.flush();
                            continue;
                        }
                        catch (SocketException socketException) {
                            System.err.println(socketException.getMessage());
                        }
                    }
                }
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }

    public boolean isWorking() {
        return this.activeServerThread;
    }

    static class DSILogServerConnector
    extends Thread {
        private DSILogServer parent;
        private int port;
        private ServerSocket serverSocket;
        private boolean activeConnectorThread;

        public DSILogServerConnector(DSILogServer dSILogServer, int n) throws IOException {
            super("JDSILogServerConnector");
            this.parent = dSILogServer;
            this.port = n;
            this.serverSocket = null;
            this.activeConnectorThread = false;
        }

        public void start() {
            try {
                this.serverSocket = new ServerSocket(this.port);
                if (null != this.serverSocket) {
                    this.activeConnectorThread = true;
                    super.start();
                }
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }

        public void interrupt() {
            this.activeConnectorThread = false;
            super.interrupt();
        }

        public void run() {
            do {
                try {
                    Socket socket = this.serverSocket.accept();
                    this.parent.addClientSocket(socket);
                }
                catch (IOException iOException) {
                    iOException.printStackTrace();
                }
            } while (this.activeConnectorThread);
        }
    }
}

