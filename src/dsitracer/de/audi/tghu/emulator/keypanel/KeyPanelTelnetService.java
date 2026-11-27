// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.emulator.keypanel;

import java.io.PrintWriter;
import java.io.Reader;
import java.io.InputStreamReader;
import java.io.IOException;
import java.io.EOFException;
import java.io.BufferedReader;
import java.util.Enumeration;
import java.net.Socket;
import java.net.ServerSocket;
import java.util.Vector;
import org.dsi.ifc.keypanel.EncoderInfo;
import org.dsi.ifc.keypanel.KeyInfo;
import java.util.StringTokenizer;
import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.emulator.DSIBaseAdapter;
import de.audi.tghu.emulator.PlayerRunnable;

public class KeyPanelTelnetService implements PlayerRunnable
{
    private DSIKeyPanelPlayerAdapter adapter;
    private SocketHandler sh;
    private int port;
    
    public KeyPanelTelnetService() {
        this.port = 1796;
    }
    
    public void setAdapter(final DSIBaseAdapter dsiBaseAdapter) {
        if (dsiBaseAdapter != null && dsiBaseAdapter instanceof DSIKeyPanelPlayerAdapter) {
            this.adapter = (DSIKeyPanelPlayerAdapter)dsiBaseAdapter;
            try {
                this.port = toInt((String)dsiBaseAdapter.getConfigProperty("port"), 1796);
                this.sh = new SocketHandler(this.port);
                this.sh.start();
            }
            catch (final Exception ex) {
                TraceServerLog.error("KeyPanelTelnetService activation failure.", ex);
            }
        }
    }
    
    public void run() {
        if (this.adapter == null) {
            TraceServerLog.error("KeyPanelTelnetService - no KeypanelAdapter");
        }
        else {
            while (true) {
                TraceServerLog.debug("=====[KeyPanelTelnetService] waiting for connection");
                while (!this.sh.readyToRead()) {
                    try {
                        Thread.sleep(5000L);
                    }
                    catch (final InterruptedException ex) {}
                }
                String line;
                try {
                    while (this.sh.readyToRead()) {
                        line = this.sh.readLine();
                        if (line != null) {
                            line = line.trim();
                            if (line.length() > 0) {
                                this.process(line);
                            }
                        }
                    }
                }
                catch (final Exception ex2) {
                    TraceServerLog.error("KeyPanelTelnetService error during reader loop", ex2);
                }
            }
        }
    }
    
    private void process(final String str) {
        final StringTokenizer stringTokenizer = new StringTokenizer(str, ":", false);
        final int countTokens = stringTokenizer.countTokens();
        if (countTokens <= 1) {
            throw new IllegalArgumentException("illegal command format");
        }
        final String[] array = new String[countTokens - 1];
        final String nextToken = stringTokenizer.nextToken();
        int n = 0;
        while (stringTokenizer.hasMoreTokens()) {
            array[n] = stringTokenizer.nextToken();
            ++n;
        }
        if (nextToken.equals("KeyInfo")) {
            if (array.length != 3) {
                throw new IllegalArgumentException("KeyInfo needs 3 arguments");
            }
            this.updateKey(Integer.parseInt(array[0]), Integer.parseInt(array[1]), Integer.parseInt(array[2]));
        }
        else if (nextToken.equals("EncoderInfo")) {
            if (array.length != 3) {
                throw new IllegalArgumentException("EncoderInfo needs 3 arguments");
            }
            this.updateEncoder(Integer.parseInt(array[0]), Integer.parseInt(array[1]), Integer.parseInt(array[2]));
        }
        else {
            throw new IllegalArgumentException("illegal command");
        }
    }
    
    private void updateKey(final int n, final int n2, final int n3) {
        this.adapter.sendUpdateKey(new KeyInfo(n, n2, n3), 1);
    }
    
    private void updateEncoder(final int n, final int n2, final int n3) {
        this.adapter.sendUpdateEncoder(new EncoderInfo(n, n2, (byte)n3), 1);
    }
    
    static int toInt(final String s, final int n) {
        if (s != null) {
            final String trim = s.trim();
            try {
                return Integer.valueOf(trim).intValue();
            }
            catch (final NumberFormatException ex) {
                TraceServerLog.error("[" + trim + "] is not in proper int form.");
            }
        }
        return n;
    }
    
    protected class SocketHandler extends Thread
    {
        private boolean done;
        private Vector readers;
        private Vector connections;
        private ServerSocket serverSocket;
        private int MAX_CONNECTIONS;
        private int MAX_RETRY;
        
        public void shutdown() {
            for (Enumeration elements = this.connections.elements(); elements.hasMoreElements();) {
                try {
                    ((Socket)elements.nextElement()).close();
                }
                catch (final Exception ex) {}
            }
            try {
                this.serverSocket.close();
            }
            catch (final Exception ex2) {}
            this.done = true;
        }
        
        public boolean readyToRead() {
            return this.connections.size() > 0;
        }
        
        public synchronized String readLine() {
            if (this.connections.size() == 0) {
                return null;
            }
            final Socket o = (Socket)this.connections.get(0);
            final BufferedReader o2 = (BufferedReader)this.readers.get(0);
            try {
                final String line = o2.readLine();
                if (line != null) {
                    return line;
                }
                throw new EOFException();
            }
            catch (final IOException ex) {
                TraceServerLog.debug("KeyPanelTelnetService - removing Connection on ERROR");
                this.connections.remove(o);
                this.readers.remove(o2);
                return null;
            }
        }
        
        public void run() {
            int n = 0;
            while (!this.done) {
                try {
                    final Socket accept = this.serverSocket.accept();
                    final BufferedReader obj = new BufferedReader(new InputStreamReader(accept.getInputStream(), "UTF8"));
                    final PrintWriter printWriter = new PrintWriter(accept.getOutputStream());
                    if (this.connections.size() < this.MAX_CONNECTIONS) {
                        this.connections.addElement(accept);
                        this.readers.addElement(obj);
                        printWriter.print("KeyPanelTelnetService v1.0 (" + this.connections.size() + " active connections)\n\n");
                        printWriter.flush();
                    }
                    else {
                        printWriter.print("Too many connections.\n");
                        printWriter.flush();
                        accept.close();
                    }
                }
                catch (final Exception ex) {
                    ++n;
                    TraceServerLog.error("Encountered error while in SocketHandler loop.", ex);
                    if (n > this.MAX_RETRY) {
                        this.shutdown();
                        TraceServerLog.error("KeyPanelTelnetService stopped! (encountered error on socket)");
                    }
                    else {
                        try {
                            Thread.sleep(5000L);
                        }
                        catch (final Exception ex2) {}
                    }
                }
            }
        }
        
        public SocketHandler(final int port) throws IOException {
            this.done = false;
            this.readers = new Vector();
            this.connections = new Vector();
            this.MAX_CONNECTIONS = 1;
            this.MAX_RETRY = 5;
            this.setName("DSITracer-KeyPanelTelnetService-SocketHandler");
            this.serverSocket = new ServerSocket(port);
        }
    }
}
