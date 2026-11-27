// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.extension;

import java.net.SocketException;
import java.net.BindException;
import java.net.ServerSocket;
import java.net.Socket;
import java.text.Format;
import java.io.IOException;
import de.audi.tghu.dsitrace.TraceStats;
import java.util.Arrays;
import java.util.StringTokenizer;
import java.util.ArrayList;
import de.audi.tghu.dsitrace.ITraceEvent;
import java.io.FileOutputStream;
import java.io.DataInputStream;
import java.io.OutputStream;
import java.io.InputStream;
import java.io.FileInputStream;
import java.io.File;
import de.audi.tghu.dsitrace.Version;
import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.Buffer;
import java.io.DataOutputStream;
import java.net.URLClassLoader;
import java.net.URL;
import de.audi.tghu.dsitrace.ITraceExtensionPoint;
import java.util.Properties;
import java.text.ChoiceFormat;
import java.text.MessageFormat;
import java.text.DecimalFormat;
import java.text.DecimalFormatSymbols;
import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.IRunnableExtension;

public class ExternallyControlExtension implements IRunnableExtension
{
    public static final String REGISTRY_DUMP = "RegistryDump";
    public static final String MARK = "Mark";
    public static final String VERSION_DUMP = "VersionDump";
    public static final String FILE_GET = "FileGet";
    public static final String FILE_PUT = "FilePut";
    public static final String SCOPES_SET = "ScopesSet";
    public static final String USER_FUNC = "UserFunction";
    public static final String STATS_DUMP = "StatsDump";
    public static final String[] SUPPORTED_COMMANDS;
    public static final String OK = ">OK<";
    public static final String ERROR = ">ERROR<";
    public static final String SENDING = ">SENDING<";
    private int port;
    private HUP hup;
    private ITraceRegistry registry;
    private ClassLoader loader;
    private IExtensionPointRegistry epr;
    private static final DecimalFormatSymbols DECIMAL_FORMATS;
    static final DecimalFormat TIME_FORMAT;
    static final DecimalFormat SIZE_FORMAT;
    private static final MessageFormat MINUTE_SECONDS;
    private static final double[] LIMITS;
    private static final long THRESHOLD_MILLIS = 180000L;
    private static final String[] MINUTES_PART;
    private static final String[] SECONDS_PART;
    private static final ChoiceFormat MINUTES_FORMAT;
    private static final ChoiceFormat SECONDS_FORMAT;
    private static final String INTERNAL_PREFIX = "#";
    private static final int MAX_BLOCK_SIZE = 8192;
    public static final int CHUNK = 8192;
    
    public ExternallyControlExtension() {
        this.port = 0;
        this.registry = null;
        this.epr = null;
    }
    
    public void start(final IExtensionPointRegistry epr, final Properties properties) throws Exception {
        this.epr = epr;
        final ITraceExtensionPoint traceExtensionPoint = (ITraceExtensionPoint)epr.getExtensionPoint(ITraceExtensionPoint.class);
        if (traceExtensionPoint == null) {
            throw new NullPointerException("No ITraceExtensionPoint");
        }
        this.registry = traceExtensionPoint.getTraceRegistry();
        this.port = toInt(properties.getProperty("port"), 0);
        final String property = properties.getProperty("lib");
        if (property == null || property.length() == 0) {
            this.loader = ClassLoader.getSystemClassLoader();
        }
        else {
            final URL[] urls = new URL[] { new URL("file", "", property) };
            this.loader = URLClassLoader.newInstance(urls);
        }
        if (this.port != 0) {
            if (this.hup != null) {
                this.hup.interrupt();
            }
            this.hup = new HUP(this, this.port);
            this.hup.setDaemon(true);
            this.hup.start();
        }
    }
    
    public void stop(final IExtensionPointRegistry extensionPointRegistry) throws Exception {
        this.epr = null;
        this.registry = null;
        if (this.hup != null) {
            this.hup.interrupt();
            this.hup.done = true;
        }
    }
    
    public boolean dumpRegistry(final DataOutputStream dataOutputStream) {
        if (this.registry != null) {
            try {
                dataOutputStream.writeUTF(">SENDING<");
                final ITraceEvent registryToEvent = this.registry.registryToEvent();
                final char[] charArray = ((Buffer)registryToEvent).toCharArray();
                writeBlockwise(dataOutputStream, charArray, charArray.length, 0);
                return true;
            }
            catch (final Exception ex) {
                TraceServerLog.error("Command [RegistryDump] failed.", ex);
            }
        }
        return false;
    }
    
    public boolean addMarker(final String str) {
        if (this.registry != null) {
            try {
                final String s = (str != null) ? ("Marker " + str) : "Marker";
                this.registry.callAppenders(this.registry.newInternalEvent(s));
                return true;
            }
            catch (final Exception ex) {
                TraceServerLog.error("Command [Mark] failed.", ex);
            }
        }
        return false;
    }
    
    public boolean dumpVersion(final DataOutputStream dataOutputStream) {
        try {
            dataOutputStream.writeUTF(">SENDING<");
            final Buffer buffer = new Buffer(2048);
            buffer.append(Version.getDSIIntegrationInfo());
            buffer.append('\n');
            final String[] versionInfo = Version.getVersionInfo();
            for (int i = 0; i < versionInfo.length; ++i) {
                buffer.append(versionInfo[i]);
                buffer.append('\n');
            }
            final char[] charArray = buffer.toCharArray();
            writeBlockwise(dataOutputStream, charArray, charArray.length, 0);
            return true;
        }
        catch (final Exception ex) {
            TraceServerLog.error("Command [VersionDump] failed.", ex);
            return false;
        }
    }
    
    public boolean fileGet(final String pathname, final DataOutputStream dataOutputStream) {
        try {
            final File file = new File(pathname);
            final long length = file.length();
            dataOutputStream.writeUTF(">SENDING<");
            dataOutputStream.writeLong(length);
            dataOutputStream.flush();
            final FileInputStream fileInputStream = new FileInputStream(file);
            transferBytes(fileInputStream, length, dataOutputStream, true);
            dataOutputStream.flush();
            return true;
        }
        catch (final Exception ex) {
            TraceServerLog.error("Command [FileGet] failed.", ex);
            return false;
        }
    }
    
    public boolean filePut(final String pathname, final DataInputStream dataInputStream) {
        try {
            final File file = new File(pathname);
            final long long1 = dataInputStream.readLong();
            final OutputStream fileOutputStream = new FileOutputStream(file);
            transferBytes(dataInputStream, long1, fileOutputStream, false);
            fileOutputStream.close();
            return true;
        }
        catch (final Exception ex) {
            TraceServerLog.error("Command [FilePut] failed.", ex);
            return false;
        }
    }
    
    public boolean setTraceScopes(final String s, final DataInputStream dataInputStream) {
        if (this.registry != null) {
            try {
                if (s.equals("0")) {
                    this.registry.setTraceScopes(null);
                } else {
                    final String utf = dataInputStream.readUTF();
                    final ArrayList list = new ArrayList();
                    final StringTokenizer stringTokenizer = new StringTokenizer(utf, "|", false);
                    while (stringTokenizer.hasMoreTokens()) {
                        final String nextToken = stringTokenizer.nextToken();
                        list.add(nextToken);
                    }
                    String[] array = new String[list.size()];
                    array = (String[])list.toArray(array);
                    this.registry.setTraceScopes(array);
                    return true;
                }
            }
            catch (final Exception ex) {
                TraceServerLog.error("Command [ScopesSet] failed.", ex);
            }
        }
        return false;
    }
    
    public boolean executeUserFunction(final String s, final String s2) {
        try {
            final Class loadClass = this.loader.loadClass(s);
            if (AbstractUserFunction.class.isAssignableFrom(loadClass)) {
                final AbstractUserFunction abstractUserFunction = (AbstractUserFunction)loadClass.newInstance();
                abstractUserFunction.init(this.epr);
                TraceServerLog.debug("ExternallyControlExtension: executing IUserFunction '" + s + "'");
                abstractUserFunction.execute(s2);
                return true;
            }
            if (IUserFunction.class.isAssignableFrom(loadClass)) {
                final IUserFunction userFunction = (IUserFunction)loadClass.newInstance();
                TraceServerLog.debug("ExternallyControlExtension: executing IUserFunction '" + s + "'");
                userFunction.execute(s2);
                return true;
            }
        }
        catch (final Exception ex) {
            TraceServerLog.error("ExternallyControlExtension: failed to load IUserFunction '" + s + "'", ex);
        }
        return false;
    }
    
    public static String formatElapsedTime(final long n) {
        if (n < 180000L) {
            return formatTime(n) + "ms";
        }
        final long n2 = n / 1000L;
        final long n3 = n2 / 60L;
        final Object[] array = new Object[] { new Long(n3), new Long(n2 % 60L) };
        return ExternallyControlExtension.MINUTE_SECONDS.format(array);
    }
    
    public static String formatTime(final long number) {
        String str = ExternallyControlExtension.TIME_FORMAT.format(number);
        final int n = 12 - str.length();
        if (n > 0) {
            final char[] array = new char[n];
            Arrays.fill(array, ' ');
            str = new String(array) + str;
        }
        return str;
    }
    
    public static String formatTime(final float n) {
        String str = ExternallyControlExtension.TIME_FORMAT.format(n);
        final int n2 = 12 - str.length();
        if (n2 > 0) {
            final char[] array = new char[n2];
            Arrays.fill(array, ' ');
            str = new String(array) + str;
        }
        return str;
    }
    
    public static String formatSize(final long number) {
        String str = ExternallyControlExtension.SIZE_FORMAT.format(number);
        final int n = 7 - str.length();
        if (n > 0) {
            final char[] array = new char[n];
            Arrays.fill(array, ' ');
            str = new String(array) + str;
        }
        return str;
    }
    
    public boolean dumpTraceStats(final DataOutputStream dataOutputStream) {
        if (this.registry != null) {
            try {
                final TraceStats traceStats = this.registry.getTraceStats();
                dataOutputStream.writeUTF(">SENDING<");
                Buffer buffer;
                if (traceStats == null) {
                    buffer = new Buffer(80);
                    buffer.append("no trace statistics available\n");
                }
                else {
                    buffer = new Buffer(512);
                    buffer.append("Transport Statistic [appender.doAppend(ITraceEvent)]\n");
                    buffer.append("Total number of dropped events: ");
                    buffer.append(String.valueOf(traceStats.getEventDropCount()));
                    buffer.append("\n");
                    buffer.append("Total number of events: ");
                    buffer.append(String.valueOf(traceStats.getEventCount()));
                    buffer.append("\n");
                    buffer.append("Shortest Time: ");
                    buffer.append(formatTime(traceStats.getEventMinTime()));
                    buffer.append("ms\n");
                    buffer.append("Average Time:  ");
                    buffer.append(formatTime(traceStats.getEventAverageTime()));
                    buffer.append("ms\n");
                    buffer.append("Longest Time:  ");
                    buffer.append(formatTime(traceStats.getEventMaxTime()));
                    buffer.append("ms\n");
                    buffer.append("Total Time:    ");
                    buffer.append(formatElapsedTime(traceStats.getEventTotalTime()));
                    buffer.append("\n");
                    buffer.append("Smallest Size: ");
                    buffer.append(formatSize(traceStats.getEventMinSize()));
                    buffer.append("\n");
                    buffer.append("Average Size:  ");
                    buffer.append(formatSize(Math.round(traceStats.getEventAveragSize())));
                    buffer.append("\n");
                    buffer.append("Biggest Size:  ");
                    buffer.append(formatSize(traceStats.getEventMaxSize()));
                    buffer.append("\n");
                    buffer.append("Total Size:    ");
                    buffer.append(formatSize(traceStats.getEventTotalSize()));
                    buffer.append("\n");
                }
                final char[] charArray = buffer.toCharArray();
                writeBlockwise(dataOutputStream, charArray, charArray.length, 0);
                return true;
            }
            catch (final Exception ex) {
                TraceServerLog.error("Command [StatsDump] failed.", ex);
            }
        }
        return false;
    }
    
    public void setPort(final int port) {
        this.port = port;
    }
    
    public int getPort() {
        return this.port;
    }
    
    public static void writeBlockwise(final DataOutputStream dataOutputStream, final char[] array, final int n, final int n2) throws IOException {
        final int i = n / 8192;
        final int n3 = n % 8192;
        for (int j = 0; j < i; ++j) {
            dataOutputStream.writeUTF("# buffer:" + n2 + ":" + j + ":size=" + 8192 + "\n");
            dataOutputStream.writeUTF(new String(array, j * 8192, 8192));
            dataOutputStream.flush();
        }
        dataOutputStream.writeUTF("# buffer:" + n2 + ":" + i + ":size=" + n3 + "\n");
        dataOutputStream.writeUTF(new String(array, i * 8192, n3));
        dataOutputStream.flush();
    }
    
    public static final void transferBytes(final InputStream inputStream, final long n, final OutputStream outputStream, final boolean b) throws IOException {
        final byte[] array = new byte[8192];
        int read = 0;
        int n2 = 0;
        while (n2 < n) {
            final int len = (int)Math.min(8192L, n - n2);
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
    
    static int toInt(final String s, final int n) {
        if (s != null) {
            final String trim = s.trim();
            try {
                return Integer.valueOf(trim).intValue();
            }
            catch (final NumberFormatException ex) {
                TraceServerLog.error("[" + trim + "] is not in proper int form.");
                ex.printStackTrace();
            }
        }
        return n;
    }
    
    static {
        SUPPORTED_COMMANDS = new String[] { "RegistryDump", "Mark", "VersionDump", "FileGet", "FilePut", "ScopesSet", "UserFunction", "StatsDump" };
        DECIMAL_FORMATS = new DecimalFormatSymbols();
        TIME_FORMAT = new DecimalFormat("#,##0.000");
        SIZE_FORMAT = new DecimalFormat("#,###,##0");
        MINUTE_SECONDS = new MessageFormat("{0}{1}");
        LIMITS = new double[] { 0.0, 1.0, 2.0 };
        MINUTES_PART = new String[] { "", "1 minute ", "{0,number} minutes " };
        SECONDS_PART = new String[] { "0 seconds", "1 second", "{1,number} seconds" };
        MINUTES_FORMAT = new ChoiceFormat(ExternallyControlExtension.LIMITS, ExternallyControlExtension.MINUTES_PART);
        SECONDS_FORMAT = new ChoiceFormat(ExternallyControlExtension.LIMITS, ExternallyControlExtension.SECONDS_PART);
        ExternallyControlExtension.MINUTE_SECONDS.setFormat(0, ExternallyControlExtension.MINUTES_FORMAT);
        ExternallyControlExtension.MINUTE_SECONDS.setFormat(1, ExternallyControlExtension.SECONDS_FORMAT);
        ExternallyControlExtension.DECIMAL_FORMATS.setDecimalSeparator(',');
        ExternallyControlExtension.DECIMAL_FORMATS.setGroupingSeparator('.');
        ExternallyControlExtension.TIME_FORMAT.setDecimalFormatSymbols(ExternallyControlExtension.DECIMAL_FORMATS);
        ExternallyControlExtension.SIZE_FORMAT.setDecimalFormatSymbols(ExternallyControlExtension.DECIMAL_FORMATS);
    }
    
    class HUP extends Thread
    {
        int port;
        ExternallyControlExtension er;
        boolean done;
        
        public HUP(final ExternallyControlExtension er, final int port) {
            this.done = false;
            this.er = er;
            this.port = port;
        }
        
        public void run() {
            this.done = false;
            while (!this.isInterrupted() && !this.done) {
                try {
                    final ServerSocket serverSocket = new ServerSocket(this.port);
                    while (true) {
                        final Socket accept = serverSocket.accept();
                        TraceServerLog.debug("Connected to client at " + accept.getInetAddress());
                        final Thread thread = new Thread(new HUPNode(accept, this.er));
                        thread.setName("DSITracer-ExtCtrl-Connection" + thread.getName());
                        thread.start();
                    }
                }
                catch (final BindException ex) {
                    TraceServerLog.error("ClientAppender activation failure.", ex);
                    this.done = true;
                }
                catch (final SocketException ex2) {
                    TraceServerLog.debug("Caught java.net.SocketException closing conneciton.");
                    this.done = true;
                }
                catch (final Exception ex3) {
                    TraceServerLog.error("Unexpected exception during HUP loop.", ex3);
                    this.done = true;
                }
            }
        }
    }
    
    class HUPNode implements Runnable
    {
        Socket socket;
        DataInputStream dis;
        DataOutputStream dos;
        ExternallyControlExtension er;
        
        public HUPNode(final Socket socket, final ExternallyControlExtension er) {
            this.socket = socket;
            this.er = er;
            try {
                this.dis = new DataInputStream(socket.getInputStream());
                this.dos = new DataOutputStream(socket.getOutputStream());
            }
            catch (final Exception ex) {
                TraceServerLog.error("Socket failure on creating HUPNode.", ex);
            }
        }
        
        private void sendOK() throws IOException {
            this.dos.writeUTF(">OK<");
        }
        
        private void sendFail() throws IOException {
            this.dos.writeUTF(">ERROR<");
        }
        
        public void run() {
            try {
                final String utf = this.dis.readUTF();
                TraceServerLog.debug("Got external command " + utf);
                if ("RegistryDump".equals(utf)) {
                    if (this.er.dumpRegistry(this.dos)) {
                        this.sendOK();
                    }
                    else {
                        this.sendFail();
                    }
                }
                else if (utf.startsWith("Mark")) {
                    final int index = utf.indexOf(58);
                    String substring = null;
                    if (index != -1) {
                        substring = utf.substring(index + 1);
                    }
                    if (this.er.addMarker(substring)) {
                        this.sendOK();
                    }
                    else {
                        this.sendFail();
                    }
                }
                else if ("VersionDump".equals(utf)) {
                    if (this.er.dumpVersion(this.dos)) {
                        this.sendOK();
                    }
                    else {
                        this.sendFail();
                    }
                }
                else if (utf.startsWith("FileGet")) {
                    final int index2 = utf.indexOf(58);
                    String arg2 = null;
                    if (index2 != -1) {
                        arg2 = utf.substring(index2 + 1);
                        if (ExternallyControlExtension.this.fileGet(arg2, this.dos)) {
                            this.sendOK();
                        }
                        else {
                            this.sendFail();
                        }
                    }
                    else {
                        this.sendFail();
                    }
                }
                else if (utf.startsWith("FilePut")) {
                    final int index3 = utf.indexOf(58);
                    String arg3 = null;
                    if (index3 != -1) {
                        arg3 = utf.substring(index3 + 1);
                        if (ExternallyControlExtension.this.filePut(arg3, this.dis)) {
                            this.sendOK();
                        }
                        else {
                            this.sendFail();
                        }
                    }
                    else {
                        this.sendFail();
                    }
                }
                else if (utf.startsWith("ScopesSet")) {
                    final int index4 = utf.indexOf(58);
                    String arg4 = null;
                    if (index4 != -1) {
                        arg4 = utf.substring(index4 + 1);
                        if (ExternallyControlExtension.this.setTraceScopes(arg4, this.dis)) {
                            this.sendOK();
                        }
                        else {
                            this.sendFail();
                        }
                    }
                    else {
                        this.sendFail();
                    }
                }
                else if (utf.startsWith("UserFunction")) {
                    final int index5 = utf.indexOf(58);
                    String s = null;
                    String substring2 = null;
                    if (index5 != -1) {
                        final int index6 = utf.indexOf(58, index5 + 1);
                        if (index6 != -1) {
                            s = utf.substring(index5 + 1, index6);
                            substring2 = utf.substring(index6 + 1);
                        }
                        else {
                            s = utf.substring(index5 + 1);
                        }
                        if (ExternallyControlExtension.this.executeUserFunction(s, substring2)) {
                            this.sendOK();
                        }
                        else {
                            this.sendFail();
                        }
                    }
                    else {
                        this.sendFail();
                    }
                }
                else if ("StatsDump".equals(utf)) {
                    if (this.er.dumpTraceStats(this.dos)) {
                        this.sendOK();
                    }
                    else {
                        this.sendFail();
                    }
                }
                else {
                    this.sendFail();
                    final StringBuffer sb = new StringBuffer("Supported commands: ");
                    for (int i = 0; i < ExternallyControlExtension.SUPPORTED_COMMANDS.length; ++i) {
                        if (i > 0) {
                            sb.append(", ");
                        }
                        sb.append(ExternallyControlExtension.SUPPORTED_COMMANDS[i]);
                    }
                    this.dos.writeUTF(sb.toString());
                }
                this.dos.close();
                this.dos = null;
            }
            catch (final Exception ex) {
                TraceServerLog.error("Unexpected exception. Exiting HUPNode.", ex);
                if (this.dos != null) {
                    try {
                        this.sendFail();
                    }
                    catch (final Exception ex2) {}
                }
            }
        }
    }
}
