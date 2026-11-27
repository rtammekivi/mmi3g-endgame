// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.appender;

import java.net.BindException;
import java.lang.reflect.Method;
import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import java.net.SocketException;
import java.io.EOFException;
import java.io.BufferedOutputStream;
import java.io.DataInputStream;
import java.net.Socket;
import java.io.FileInputStream;
import java.util.StringTokenizer;
import java.io.InputStream;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.Version;
import java.net.ServerSocket;
import java.io.File;
import java.util.Properties;
import java.util.Enumeration;
import java.io.IOException;
import java.io.OutputStream;
import de.audi.tghu.dsitrace.ITraceEvent;
import java.util.Vector;

public class ClientAppender extends AppenderSkeleton
{
    protected int MAX_CONNECTIONS;
    protected Vector connections;
    protected Vector nodes;
    protected int port;
    protected SocketHandler hup;
    protected String libFile;
    protected boolean immediateFlush;
    protected RollingStringBuffer buffer;
    protected boolean dumpTraceRegistry;
    protected Object lock;
    public static final String OK = ">OK<";
    public static final String PING = ">PING<";
    static final byte NONE_TRACE_EVENT_MARKER = 64;
    static final byte END_MARKER = 10;
    static final byte KIND_MESSAGE = 109;
    static final byte KIND_DATA = 100;
    static final char KIND_ACKNOWLEDGE = 'a';
    static final int CHUNK = 4096;
    
    public ClientAppender() {
        this.MAX_CONNECTIONS = 1;
        this.connections = new Vector();
        this.nodes = new Vector();
        this.immediateFlush = true;
        this.buffer = null;
        this.dumpTraceRegistry = false;
        this.lock = new Object();
    }
    
    protected void append(final ITraceEvent traceEvent) {
        synchronized (this.lock) {
            if (this.nodes.isEmpty()) {
                this.buffer.append(traceEvent, '\n');
            }
            else {
                final Enumeration elements = this.nodes.elements();
                while (elements.hasMoreElements()) {
                    final SocketNode o = (SocketNode)elements.nextElement();
                    try {
                        sendEvent(o.bos, traceEvent, this.immediateFlush);
                    }
                    catch (final IOException ex) {
                        this.nodes.remove(o);
                        this.connections.remove(o.socket);
                        if (this.nodes.isEmpty()) {
                            AppenderSkeleton.log("ClientAppender remote entity disconnected.");
                            this.buffer.append(traceEvent, '\n');
                        }
                    }
                }
            }
        }
    }
    
    public void activateOptions(final Properties properties) throws Exception {
        final long size = toSize(properties.getProperty("fixBufferSize"), 0L, 1024000L);
        final long size2 = toSize(properties.getProperty("rollingBufferSize"), 32768L, 2048000L);
        this.buffer = new RollingStringBuffer((int)size, (int)size2);
        this.setImmediateFlush(AppenderSkeleton.toBoolean(properties.getProperty("immediateFlush"), true));
        this.port = AppenderSkeleton.toInt(properties.getProperty("port"), 1800);
        this.setLibFile(properties.getProperty("lib"));
        this.dumpTraceRegistry = AppenderSkeleton.toBoolean(properties.getProperty("dumpTraceRegistry"), false);
        if (this.libFile != null) {
            final File file = new File(this.libFile);
            if (file.exists()) {
                if (this.port != 0) {
                    if (this.hup != null) {
                        this.hup.interrupt();
                    }
                    this.hup = new SocketHandler(this, this.port);
                    this.hup.setDaemon(true);
                    this.hup.start();
                }
            } else {
                AppenderSkeleton.logWarning("Invalid lib option for appender [" + super.name + "].");
                final String string = "File can not be found: " + this.libFile;
                AppenderSkeleton.logWarning(string);
                throw new IllegalArgumentException(string);
            }
        } else {
            final String string2 = "Lib option not set for appender [" + super.name + "].";
            AppenderSkeleton.logWarning(string2);
            throw new IllegalArgumentException(string2);
        }
    }
    
    protected static long toSize(final String str, final long n, final long b) {
        if (str == null) {
            return n;
        }
        String s = str.trim().toUpperCase();
        long n2 = 1L;
        int index;
        if ((index = s.indexOf("KB")) != -1) {
            n2 = 1024L;
            s = s.substring(0, index);
        }
        else if ((index = s.indexOf("MB")) != -1) {
            n2 = 1048576L;
            s = s.substring(0, index);
        }
        else if ((index = s.indexOf("GB")) != -1) {
            n2 = 1073741824L;
            s = s.substring(0, index);
        }
        if (s != null) {
            try {
                final long a = Long.valueOf(s).longValue() * n2;
                return Math.min(a, b);
            }
            catch (final NumberFormatException ex) {
                AppenderSkeleton.logWarning("[" + s + "] is not in proper int form.");
                AppenderSkeleton.logWarning("[" + str + "] not in expected format.", ex);
            }
        }
        return n;
    }
    
    public void close() {
        super.closed = true;
        if (this.hup != null) {
            this.hup.interrupt();
            this.hup.shutdown();
        }
    }
    
    public int getPort() {
        return this.port;
    }
    
    public void setPort(final int port) {
        this.port = port;
    }
    
    public String getLibFile() {
        return this.libFile;
    }
    
    public void setLibFile(final String s) {
        if (s != null) {
            final String trim = s.trim();
            this.libFile = trim;
        }
        else {
            this.libFile = null;
        }
    }
    
    public void setImmediateFlush(final boolean immediateFlush) {
        this.immediateFlush = immediateFlush;
    }
    
    public boolean getImmediateFlush() {
        return this.immediateFlush;
    }
    
    protected ServerSocket createServerSocket(final int port) throws IOException {
        return new ServerSocket(port);
    }
    
    protected static void sendMessage(final OutputStream outputStream, final String s, final boolean b) throws IOException {
        synchronized (outputStream) {
            outputStream.write(64);
            outputStream.write(109);
            final byte[] bytes = s.getBytes("UTF-8");
            final int length = bytes.length;
            outputStream.write(length >>> 24 & 0xFF);
            outputStream.write(length >>> 16 & 0xFF);
            outputStream.write(length >>> 8 & 0xFF);
            outputStream.write(length >>> 0 & 0xFF);
            outputStream.write(bytes, 0, length);
            outputStream.write(10);
            if (b) {
                outputStream.flush();
            }
        }
    }
    
    protected static void sendDataHeader(final OutputStream outputStream, final long n) throws IOException {
        synchronized (outputStream) {
            outputStream.write(64);
            outputStream.write(100);
            outputStream.write((byte)(n >>> 56 & 0xFFL));
            outputStream.write((byte)(n >>> 48 & 0xFFL));
            outputStream.write((byte)(n >>> 40 & 0xFFL));
            outputStream.write((byte)(n >>> 32 & 0xFFL));
            outputStream.write((byte)(n >>> 24 & 0xFFL));
            outputStream.write((byte)(n >>> 16 & 0xFFL));
            outputStream.write((byte)(n >>> 8 & 0xFFL));
            outputStream.write((byte)(n >>> 0 & 0xFFL));
            outputStream.write(10);
            outputStream.flush();
        }
    }
    
    protected static void sendACK(final OutputStream outputStream) throws IOException {
        synchronized (outputStream) {
            outputStream.write(64);
            outputStream.write(97);
            outputStream.write(10);
            outputStream.flush();
        }
    }
    
    protected static void sendEvent(final OutputStream outputStream, final ITraceEvent traceEvent, final boolean b) throws IOException {
        synchronized (outputStream) {
            traceEvent.writeBytesTo(outputStream);
            outputStream.write(10);
            if (b) {
                outputStream.flush();
            }
        }
    }
    
    protected boolean isClientLibCorrect(final Properties properties) {
        return false;
    }
    
    protected boolean wrongClientVersion(final Properties properties) {
        final String property = properties.getProperty("client");
        if (property == null || property.length() == 0) {
            return true;
        }
        try {
            final int version = Version.getVersion();
            final int index = property.indexOf(46);
            final int major = Integer.parseInt(property.substring(0, index));
            final int index2 = property.indexOf(46, index + 1);
            final int minor = Integer.parseInt(property.substring(index + 1, index2));
            final int clientVersion = major * 1000 + minor;
            return clientVersion != version;
        }
        catch (final Throwable t) {
            return true;
        }
    }
    
    protected Buffer appendVersionInfo(final Buffer buffer) {
        buffer.append(Version.getDSIIntegrationInfo());
        buffer.append('\n');
        final String[] versionInfo = Version.getVersionInfo();
        for (int i = 0; i < versionInfo.length; ++i) {
            buffer.append(versionInfo[i]);
            buffer.append('\n');
        }
        return buffer;
    }
    
    protected String getWelcomeMessage() {
        Buffer buffer = new Buffer(2048);
        buffer.append("ClientAppender v1.0 (" + this.nodes.size() + " active connections)");
        buffer.append('\n');
        buffer = this.appendVersionInfo(buffer);
        return buffer.toString();
    }
    
    protected static final void transferBytes(final InputStream inputStream, final long n, final OutputStream outputStream, final boolean b) throws IOException {
        final byte[] array = new byte[4096];
        int read = 0;
        int n2 = 0;
        while (n2 < n) {
            final int len = (int)Math.min(4096L, n - n2);
            read = inputStream.read(array, 0, len);
            outputStream.write(array, 0, read);
            n2 += read;
        }
        try {
            if (b) {
                inputStream.close();
            }
        }
        catch (final IOException ex) {}
    }
    
    class SocketHandler extends Thread
    {
        int port;
        ClientAppender er;
        ServerSocket serverSocket;
        boolean done;
        
        public SocketHandler(final ClientAppender er, final int port) {
            this.done = false;
            this.er = er;
            this.port = port;
            this.setName("DSITracer-ClientAppender-SocketHandler");
        }
        
        public void run() {
            this.done = false;
            while (!this.isInterrupted() && !this.done) {
                try {
                    this.serverSocket = ClientAppender.this.createServerSocket(this.port);
                    while (true) {
                        final Socket accept = this.serverSocket.accept();
                        if (ClientAppender.this.connections.size() < ClientAppender.this.MAX_CONNECTIONS) {
                            AppenderSkeleton.log("Connected to client at " + accept.getInetAddress());
                            ClientAppender.this.connections.addElement(accept);
                            final Thread thread = new Thread(new SocketNode(accept, this.er));
                            thread.setName("DSITracer-ClientAppender-Connection-" + ClientAppender.this.connections.size());
                            thread.start();
                        }
                        else {
                            final BufferedOutputStream bufferedOutputStream = new BufferedOutputStream(accept.getOutputStream(), 4096);
                            ClientAppender.sendMessage(bufferedOutputStream, "Too many connections.", true);
                            bufferedOutputStream.close();
                            accept.close();
                        }
                    }
                }
                catch (final BindException ex) {
                    AppenderSkeleton.logError("ClientAppender activation failure.", ex);
                    this.done = true;
                }
                catch (final SocketException ex2) {
                    AppenderSkeleton.log("Caught java.net.SocketException closing conneciton.");
                    if (!this.done) {
                        this.shutdown();
                    }
                }
                catch (final Exception ex3) {
                    AppenderSkeleton.logError("Encountered error while in SocketHandler loop.", ex3);
                    this.shutdown();
                }
            }
            this.shutdown();
        }
        
        public void shutdown() {
            for (Enumeration elements = ClientAppender.this.connections.elements(); elements.hasMoreElements();) {
                try {
                    ((Socket)elements.nextElement()).close();
                }
                catch (final Exception ex) {}
            }
            this.done = true;
            try {
                this.serverSocket.close();
            }
            catch (final Exception ex2) {}
        }
    }
    
    class SocketNode implements Runnable
    {
        Socket socket;
        DataInputStream dis;
        BufferedOutputStream bos;
        ClientAppender er;
        ClientConfigurator configurator;
        int connectionId;
        
        public SocketNode(final Socket socket, final ClientAppender er) {
            this.socket = socket;
            this.er = er;
            try {
                this.dis = new DataInputStream(socket.getInputStream());
                this.bos = new BufferedOutputStream(socket.getOutputStream(), 4096);
                this.configurator = new ClientConfigurator(this, 60000L);
            }
            catch (final Exception ex) {
                ClientAppender.this.connections.remove(socket);
                AppenderSkeleton.logError("Socket failure on creating SocketNode.", ex);
            }
        }
        
        public void run() {
            try {
                if (this.configurator.doConfigure()) {
                    this.afterSuccessfulConfiguration();
                    while (true) {
                        final String utf = this.dis.readUTF();
                        if (">PING<".equals(utf)) {
                            ClientAppender.sendACK(this.bos);
                        }
                    }
                }
            }
            catch (final EOFException ex) {
                AppenderSkeleton.log("Caught java.io.EOFException closing conneciton.");
            }
            catch (final SocketException ex2) {
                AppenderSkeleton.log("Caught java.net.SocketException closing conneciton.");
            }
            catch (final IOException ex3) {
                AppenderSkeleton.log("Caught java.io.IOException closing conneciton.", ex3);
            }
            catch (final Exception ex4) {
                AppenderSkeleton.logError("Unexpected exception. Closing conneciton.", ex4);
            }
            ClientAppender.this.connections.remove(this.socket);
            ClientAppender.this.nodes.remove(this);
            try {
                this.bos.close();
            }
            catch (final Exception ex5) {
                AppenderSkeleton.log("Could not close connection.", ex5);
            }
        }
        
        private void afterSuccessfulConfiguration() throws IOException {
            final IExtensionPointRegistry registry = this.er.registry;
            if (registry == null) {
                return;
            }
            if (ClientAppender.this.dumpTraceRegistry) {
                try {
                    final Class forName = Class.forName("de.audi.tghu.dsitrace.ITraceExtensionPoint");
                    final Object extensionPoint = registry.getExtensionPoint(forName);
                    if (extensionPoint != null) {
                        final Method method = extensionPoint.getClass().getMethod("getTraceRegistry", null);
                        method.setAccessible(true);
                        final Object invoke = method.invoke(extensionPoint, null);
                        if (invoke != null) {
                            final Method method2 = invoke.getClass().getMethod("registryToEvent", null);
                            method2.setAccessible(true);
                            final Object invoke2 = method2.invoke(invoke, null);
                            final ITraceEvent event = (ITraceEvent)invoke2;
                            final String string = event.toString();
                            ClientAppender.sendMessage(this.bos, string, true);
                        }
                    }
                }
                catch (final Exception ex) {
                    if (ex instanceof IOException) {
                        throw (IOException)ex;
                    }
                    AppenderSkeleton.logWarning("Error occured while dumping trace registry.", ex);
                }
            }
        }
    }
    
    class ClientConfigurator implements TimeoutObserver
    {
        SocketNode node;
        Watchdog watchdog;
        boolean watch;
        
        public ClientConfigurator(final SocketNode node, final long n) {
            this.watch = false;
            this.node = node;
            this.watchdog = new Watchdog(n);
            this.watchdog.addTimeoutObserver(this);
        }
        
        public boolean doConfigure() {
            this.watch = true;
            this.watchdog.start();
            try {
                AppenderSkeleton.log("ClientAppender configure remote entity.");
                final Properties properties = new Properties();
                String utf = this.node.dis.readUTF();
                try {
                    final StringTokenizer stringTokenizer = new StringTokenizer(utf, " ", false);
                    String nextToken = stringTokenizer.nextToken();
                    if ("VersionInfo".equals(nextToken)) {
                        while (stringTokenizer.hasMoreTokens()) {
                            nextToken = stringTokenizer.nextToken();
                            final int index = nextToken.indexOf(61);
                            properties.setProperty(nextToken.substring(0, index), nextToken.substring(index + 1));
                        }
                    }
                }
                catch (final Exception ex) {
                    ClientAppender.this.connections.remove(this.node.socket);
                    AppenderSkeleton.logWarning("Abort ClientAppender. Unexpected versionInfo from remote entity.");
                    return false;
                }
                if (ClientAppender.this.wrongClientVersion(properties)) {
                    if (properties.getProperty("ping") != null) {
                        ClientAppender.sendACK(this.node.bos);
                    }
                    else {
                        AppenderSkeleton.logWarning("Abort ClientAppender. Wrong version of remote entity.");
                        final Buffer buffer = new Buffer(2048);
                        buffer.append("Wrong client version - please update your DSITracer.");
                        buffer.append('\n');
                        ClientAppender.sendMessage(this.node.bos, buffer.toString(), true);
                    }
                    ClientAppender.this.connections.remove(this.node.socket);
                    return false;
                }
                if (ClientAppender.this.isClientLibCorrect(properties)) {
                    ClientAppender.sendACK(this.node.bos);
                }
                else {
                    final File file = new File(ClientAppender.this.libFile);
                    final long length = file.length();
                    final FileInputStream fileInputStream = new FileInputStream(file);
                    AppenderSkeleton.log("ClientAppender transfer lib size=" + length);
                    ClientAppender.sendDataHeader(this.node.bos, length);
                    ClientAppender.transferBytes(fileInputStream, length, this.node.bos, true);
                    this.node.bos.flush();
                }
                utf = this.node.dis.readUTF();
                if (">OK<".equals(utf)) {
                    synchronized (ClientAppender.this.lock) {
                        if (ClientAppender.this.buffer != null) {
                            ClientAppender.this.buffer.writeTraceEventBuffer(this.node.bos, true);
                        }
                        ClientAppender.this.nodes.addElement(this.node);
                    }
                    final String welcomeMessage = ClientAppender.this.getWelcomeMessage();
                    if (welcomeMessage != null && welcomeMessage.length() > 0) {
                        ClientAppender.sendMessage(this.node.bos, ClientAppender.this.getWelcomeMessage(), true);
                    }
                    return true;
                }
                ClientAppender.this.connections.remove(this.node.socket);
                AppenderSkeleton.logWarning("Abort ClientAppender. Unexpected return code " + utf + " from remote entity.");
                return false;
            }
            catch (final Exception ex2) {
                ClientAppender.this.connections.remove(this.node.socket);
                ClientAppender.this.nodes.remove(this.node);
                if (this.watch) {
                    AppenderSkeleton.logError("Encountered error while configure client.", ex2);
                }
                return false;
            }
            finally {
                this.watchdog.stop();
                this.watch = false;
            }
        }
        
        public void timeoutOccured(final Watchdog watchdog) {
            try {
                if (this.watch) {
                    AppenderSkeleton.logWarning("Abort ClientAppender. Can not configure client.");
                    this.node.socket.close();
                }
            }
            catch (final Exception ex) {}
            finally {
                this.watch = false;
            }
        }
    }
}
