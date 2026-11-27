/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.appender.AppenderSkeleton;
import java.io.IOException;
import java.io.PrintWriter;
import java.net.ServerSocket;
import java.net.Socket;
import java.util.Enumeration;
import java.util.Properties;
import java.util.Vector;

public class TelnetAppender
extends AppenderSkeleton {
    private SocketHandler sh;
    private int port = 1798;

    public void activateOptions(Properties properties) {
        try {
            this.port = AppenderSkeleton.toInt(properties.getProperty("port"), 1798);
            this.sh = new SocketHandler(this.port);
            this.sh.start();
        }
        catch (Exception exception) {
            TraceServerLog.error("TelnetAppender activation failure.", exception);
        }
    }

    public int getPort() {
        return this.port;
    }

    public void setPort(int n) {
        this.port = n;
    }

    public void close() {
        this.closed = true;
        this.sh.shutdown();
    }

    protected void append(ITraceEvent iTraceEvent) {
        this.sh.send(iTraceEvent.toString());
    }

    protected class SocketHandler
    extends Thread {
        private boolean done = false;
        private Vector writers = new Vector();
        private Vector connections = new Vector();
        private ServerSocket serverSocket;
        private int MAX_CONNECTIONS = 10;
        private int MAX_RETRY = 5;

        public void shutdown() {
            for (Enumeration enumeration = this.connections.elements(); enumeration.hasMoreElements();) {
                try {
                    ((Socket)enumeration.nextElement()).close();
                }
                catch (Exception exception) {}
            }
            try {
                this.serverSocket.close();
            }
            catch (Exception exception) {
                // empty catch block
            }
            this.done = true;
        }

        public void send(String string) {
            Enumeration enumeration = this.connections.elements();
            Enumeration enumeration2 = this.writers.elements();
            while (enumeration2.hasMoreElements()) {
                Socket socket = (Socket)enumeration.nextElement();
                PrintWriter printWriter = (PrintWriter)enumeration2.nextElement();
                printWriter.println(string);
                if (printWriter.checkError()) {
                    this.connections.remove(socket);
                    this.writers.remove(printWriter);
                }
            }
        }

        public void run() {
            int n = 0;
            while (!this.done) {
                try {
                    Socket socket = this.serverSocket.accept();
                    PrintWriter printWriter = new PrintWriter(socket.getOutputStream());
                    if (this.connections.size() < this.MAX_CONNECTIONS) {
                        this.connections.addElement(socket);
                        this.writers.addElement(printWriter);
                        printWriter.print("TelnetAppender v1.0 (" + this.connections.size() + " active connections)\n\n");
                        printWriter.flush();
                    }
                    else {
                        printWriter.print("Too many connections.\n");
                        printWriter.flush();
                        socket.close();
                    }
                }
                catch (Exception exception) {
                    n++;
                    TraceServerLog.error("Encountered error while in SocketHandler loop.", exception);
                    if (n > this.MAX_RETRY) {
                        this.shutdown();
                        TraceServerLog.error("TelnetAppender stopped! (encountered error on socket)");
                    }
                    else {
                        try {
                            Thread.sleep(5000L);
                        }
                        catch (Exception exception2) {}
                    }
                }
            }
        }

        public SocketHandler(int n) throws IOException {
            this.setName("DSITracer-TelnetAppender-SocketHandler");
            this.serverSocket = new ServerSocket(n);
        }
    }
}

