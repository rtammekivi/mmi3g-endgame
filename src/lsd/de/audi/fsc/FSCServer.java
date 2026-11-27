/*
 * Decompiled with CFR 0.152.
 */
package de.audi.fsc;

import de.audi.fsc.FSCConnection;
import java.io.IOException;
import java.net.ServerSocket;
import java.net.Socket;

public class FSCServer
implements Runnable {
    Thread thConn;
    FSCConnection fscConnection;
    ServerSocket srv = null;

    private void startSocketServer() throws IOException {
        int n = 2000;
        try {
            this.srv = new ServerSocket(n);
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
            System.out.println("Could not create ServerSocket....ending");
            throw iOException;
        }
        try {
            while (true) {
                System.out.println("starting to listen on socket: " + n);
                Socket socket = this.srv.accept();
                if (this.thConn != null) {
                    this.thConn.interrupt();
                }
                this.fscConnection = new FSCConnection(socket);
                this.thConn = new Thread(this.fscConnection);
                this.thConn.start();
            }
        }
        catch (IOException iOException) {
            System.out.println("interrupted...killing connection thread");
            if (this.thConn != null) {
                this.thConn.interrupt();
            }
            return;
        }
    }

    public void close() throws IOException {
        if (this.srv != null) {
            System.out.println("close socket has been called");
            this.srv.close();
        }
    }

    public static void main(String[] stringArray) {
        Thread thread = new Thread(new FSCServer());
        thread.start();
    }

    public void run() {
        try {
            this.startSocketServer();
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
    }
}

