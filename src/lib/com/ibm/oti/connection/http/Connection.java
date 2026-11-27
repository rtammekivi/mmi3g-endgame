// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.connection.http;

import java.io.ByteArrayOutputStream;
import java.util.Properties;
import com.ibm.oti.vm.VM;
import java.io.BufferedInputStream;
import java.security.PrivilegedAction;
import java.security.AccessController;
import com.ibm.oti.util.PriviAction;
import com.ibm.oti.connection.ConnectionUtil;
import com.ibm.oti.util.Util;
import com.ibm.oti.util.Msg;
import java.io.IOException;
import java.io.OutputStream;
import java.io.InputStream;
import javax.microedition.io.HttpConnection;
import javax.microedition.io.StreamConnection;
import com.ibm.oti.connection.CreateConnection;
import com.ibm.oti.connection.DataConnection;

public class Connection extends DataConnection implements CreateConnection, StreamConnection, HttpConnection
{
    private static boolean allowProxyParameter;
    private static final int UNOPENED = 0;
    private static final int OPEN = 1;
    private static final int CLOSED = 2;
    int access;
    String host;
    String file;
    int httpVersion;
    boolean sentRequest;
    boolean conClosed;
    String method;
    int responseCode;
    String responseMessage;
    Header reqHeader;
    Header resHeader;
    boolean timeout;
    InputStream is;
    InputStream uis;
    OutputStream socketOut;
    HttpOutputStream os;
    String proxyName;
    int port;
    int proxyPort;
    boolean followRedirects;
    boolean sendChunked;
    String socketOptions;
    StreamConnection socket;
    boolean connected;
    private int inputStatus;
    private int outputStatus;
    
    static {
        Connection.allowProxyParameter = false;
    }
    
    public Connection() {
        this.httpVersion = 1;
        this.sentRequest = false;
        this.conClosed = false;
        this.method = "GET";
        this.responseCode = -1;
        this.reqHeader = new Header(false);
        this.followRedirects = true;
        this.sendChunked = false;
        this.socketOptions = "";
        this.connected = false;
        this.inputStatus = 0;
        this.outputStatus = 0;
    }
    
    public void close() throws IOException {
        this.conClosed = true;
        if (this.inputStatus != 1 && (this.os == null || this.os.closed)) {
            if (this.os != null) {
                this.os.close();
            }
            if (this.uis != null) {
                this.uis.close();
            }
            this.closeSocket();
        }
    }
    
    void closeConnection() throws IOException {
        this.conClosed = true;
        this.closeSocket();
    }
    
    void closeSocket() throws IOException {
        if (this.is != null) {
            this.is.close();
        }
        if (this.socketOut != null) {
            this.socketOut.close();
        }
        if (this.socket != null) {
            this.socket.close();
        }
    }
    
    public long getDate() throws IOException {
        return this.getHeaderFieldDate("Date", 0L);
    }
    
    public long getExpiration() throws IOException {
        return this.getHeaderFieldDate("Expires", 0L);
    }
    
    public String getFile() {
        if (this.file == null) {
            return null;
        }
        final int index = this.file.indexOf(63);
        if (index != -1) {
            return this.file.substring(0, index);
        }
        final int index2 = this.file.indexOf(35);
        if (index2 == -1) {
            return this.file;
        }
        return this.file.substring(0, index2);
    }
    
    public String getHeaderField(final int n) throws IOException {
        if (this.conClosed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        this.doRequest();
        return this.resHeader.get(n + 1);
    }
    
    public String getHeaderField(final String s) throws IOException {
        if (this.conClosed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        this.doRequest();
        if (s == null) {
            return null;
        }
        return this.resHeader.get(s);
    }
    
    public long getHeaderFieldDate(final String s, final long n) throws IOException {
        final String headerField = this.getHeaderField(s);
        if (headerField == null) {
            return n;
        }
        return Util.parseDate(headerField);
    }
    
    public int getHeaderFieldInt(final String s, final int n) throws IOException {
        try {
            return Integer.parseInt(this.getHeaderField(s));
        }
        catch (final NumberFormatException ex) {
            return n;
        }
    }
    
    public String getHeaderFieldKey(final int n) throws IOException {
        if (this.conClosed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        this.doRequest();
        return this.resHeader.getKey(n + 1);
    }
    
    public String getHost() {
        return this.host;
    }
    
    public long getLastModified() throws IOException {
        return this.getHeaderFieldDate("Last-Modified", 0L);
    }
    
    public int getPort() {
        return this.port;
    }
    
    public String getProtocol() {
        return "http";
    }
    
    public String getQuery() {
        if (this.file == null) {
            return null;
        }
        final int index = this.file.indexOf(63);
        if (index == -1) {
            return null;
        }
        final String substring = this.file.substring(index + 1);
        final int index2 = substring.indexOf(35);
        if (index2 == -1) {
            return substring;
        }
        return substring.substring(0, index2);
    }
    
    public String getRef() {
        if (this.file == null) {
            return null;
        }
        final int index = this.file.indexOf(35);
        if (index == -1) {
            return null;
        }
        return this.file.substring(index + 1);
    }
    
    public String getRequestMethod() {
        return this.method;
    }
    
    public String getRequestProperty(final String s) {
        return this.reqHeader.get(s);
    }
    
    public int getResponseCode() throws IOException {
        if (this.conClosed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        this.doRequest();
        if (this.responseCode != -1) {
            return this.responseCode;
        }
        final String value = this.resHeader.get(0);
        if (value == null || !value.startsWith("HTTP/")) {
            return -1;
        }
        value.trim();
        final int n = value.indexOf(" ") + 1;
        if (n == 0) {
            return -1;
        }
        if (value.charAt(n - 2) != '1') {
            this.httpVersion = 0;
        }
        int length = n + 3;
        if (length > value.length()) {
            length = value.length();
        }
        this.responseCode = Integer.parseInt(value.substring(n, length));
        if (length + 1 <= value.length()) {
            this.responseMessage = value.substring(length + 1);
        }
        return this.responseCode;
    }
    
    public String getResponseMessage() throws IOException {
        if (this.conClosed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        if (this.responseMessage != null) {
            return this.responseMessage;
        }
        this.getResponseCode();
        return this.responseMessage;
    }
    
    public String getURL() {
        final StringBuffer sb = new StringBuffer(this.getProtocol());
        sb.append(':');
        if (this.host != null) {
            sb.append("//");
            sb.append(this.host);
        }
        if (this.port != this.getDefaultPort()) {
            sb.append(':');
            sb.append(this.port);
        }
        if (this.file != null) {
            sb.append(this.file);
        }
        return sb.toString();
    }
    
    public void setRequestMethod(final String method) throws IOException {
        if (this.sentRequest) {
            throw new IOException(Msg.getString("K0037"));
        }
        if (this.os != null) {
            return;
        }
        if (!method.equals("GET") && !method.equals("HEAD") && !method.equals("POST")) {
            throw new IOException(Msg.getString("K00ad"));
        }
        this.method = method;
    }
    
    public void setRequestProperty(final String s, final String s2) throws IOException {
        if (this.sentRequest) {
            throw new IOException(Msg.getString("K0037"));
        }
        if (this.os != null) {
            return;
        }
        this.reqHeader.add(s, s2);
    }
    
    public void setSocketParameters(final String socketOptions) {
        if (!socketOptions.startsWith(";")) {
            throw new IllegalArgumentException();
        }
        this.socketOptions = socketOptions;
    }
    
    public void setConnectionParameters(final String s) {
        final String[][] parameters = ConnectionUtil.getParameters(s);
        final int[] array = { 0 };
        for (int i = 0; i < parameters.length; ++i) {
            final String s2 = parameters[i][0];
            parameters[i][0] = parameters[i][0].toLowerCase();
            if (parameters[i][0].equals("proxy") && parameters[i][1] != null) {
                this.setProxy(parameters[i][1]);
            }
            else if (ConnectionUtil.intParam("httpversion", parameters[i], 1, array)) {
                if (array[0] > 1) {
                    throw new IllegalArgumentException(Msg.getString("K009f", s2, parameters[i][1]));
                }
                this.httpVersion = array[0];
            }
            else if (parameters[i][0].equals("followredirects") && parameters[i][1] != null) {
                final String lowerCase = parameters[i][1].toLowerCase();
                if (lowerCase.equals("false")) {
                    this.followRedirects = false;
                }
                else if (!lowerCase.equals("true")) {
                    throw new IllegalArgumentException(Msg.getString("K00b5", parameters[i][1]));
                }
            }
            else {
                if (!parameters[i][0].equals("chunked") || parameters[i][1] == null) {
                    throw new IllegalArgumentException(Msg.getString("K00a5", s2));
                }
                final String lowerCase2 = parameters[i][1].toLowerCase();
                if (lowerCase2.equals("true")) {
                    this.sendChunked = true;
                }
                else if (!lowerCase2.equals("false")) {
                    throw new IllegalArgumentException(Msg.getString("K00b5", parameters[i][1]));
                }
            }
        }
    }
    
    public void setParameters(String string, final int access, final boolean timeout) throws IOException {
        if (Connection.allowProxyParameter) {
            final String[][] no_PARAMETERS = ConnectionUtil.NO_PARAMETERS;
            final int index = string.indexOf(59);
            if (index != -1) {
                final String[][] parameters = ConnectionUtil.getParameters(string.substring(index + 1));
                final StringBuffer sb = new StringBuffer(string.substring(0, index));
                for (int i = 0; i < parameters.length; ++i) {
                    if (parameters[i][0].equals("j9proxy")) {
                        this.setProxy(parameters[i][1]);
                    }
                    else {
                        sb.append(';');
                        sb.append(parameters[i][0]);
                        if (parameters[i][1] != null) {
                            sb.append('=');
                            sb.append(parameters[i][1]);
                        }
                    }
                }
                string = sb.toString();
            }
        }
        this.access = access;
        this.timeout = timeout;
        this.parseURL(string);
        final String proxyName = (String)AccessController.doPrivileged(new PriviAction("http.proxyHost"));
        final String s = (String)AccessController.doPrivileged(new PriviAction("http.proxyPort"));
        if (proxyName != null) {
            this.proxyName = proxyName;
            if (s != null) {
                this.proxyPort = Integer.parseInt(s);
            }
            else {
                this.proxyPort = 80;
            }
        }
    }
    
    private void setProxy(final String proxyName) {
        final int index = proxyName.indexOf(58);
        if (index == -1) {
            this.proxyName = proxyName;
            this.proxyPort = 80;
        }
        else {
            this.proxyName = proxyName.substring(0, index);
            final String substring = proxyName.substring(index + 1);
            try {
                this.proxyPort = Integer.parseInt(substring);
            }
            catch (final NumberFormatException ex) {
                throw new IllegalArgumentException(Msg.getString("K00af", substring));
            }
            if (this.proxyPort < 0 || this.proxyPort > 65535) {
                throw new IllegalArgumentException(Msg.getString("K00b0"));
            }
        }
    }
    
    protected int getDefaultPort() {
        return 80;
    }
    
    private void parseURL(String substring) {
        if (!substring.startsWith("//")) {
            this.file = substring;
            return;
        }
        substring = substring.substring(2);
        final int index = substring.indexOf(47);
        String substring2;
        if (index == -1) {
            substring2 = substring;
        }
        else {
            substring2 = substring.substring(0, index);
            this.file = substring.substring(index);
        }
        final int index2 = substring2.indexOf(58);
        if (index2 != -1) {
            this.host = substring2.substring(0, index2);
            final String substring3 = substring2.substring(index2 + 1);
            try {
                this.port = Integer.parseInt(substring3);
            }
            catch (final NumberFormatException ex) {
                throw new IllegalArgumentException(Msg.getString("K00b1"));
            }
            if (this.port < 0 || this.port > 65535) {
                throw new IllegalArgumentException(Msg.getString("K0325", this.port));
            }
        }
        else {
            if (substring2.length() > 0) {
                this.host = substring2;
            }
            this.port = this.getDefaultPort();
        }
    }
    
    void doRequest() throws IOException {
        if (this.sentRequest) {
            if (this.resHeader == null && this.os != null) {
                this.os.sendCache(true);
                this.readServerResponse();
                this.getContentStream();
            }
            return;
        }
        int n = 0;
        try {
            while (true) {
                this.sendRequest();
                if (this.os != null && this.os.isChunked()) {
                    this.os.sendCache(true);
                }
                this.readServerResponse();
                if (!this.followRedirects || (this.responseCode != 300 && this.responseCode != 301 && this.responseCode != 302 && this.responseCode != 303 && this.responseCode != 305) || this.os != null) {
                    break;
                }
                if (++n > 4) {
                    throw new IOException(Msg.getString("K0093"));
                }
                final String value = this.resHeader.get("Location");
                if (value == null) {
                    break;
                }
                if (value.startsWith(String.valueOf(this.getProtocol()) + ':')) {
                    final int n2 = this.getProtocol().length() + 1;
                    if (this.responseCode == 305) {
                        if (value.startsWith("//", n2)) {
                            this.setProxy(value.substring(n2 + 2));
                        }
                        else {
                            this.setProxy(value.substring(n2));
                        }
                    }
                    else {
                        this.parseURL(value.substring(n2));
                    }
                }
                else if (this.responseCode == 305) {
                    if (value.startsWith("//")) {
                        this.setProxy(value.substring(2));
                    }
                    else {
                        this.setProxy(value);
                    }
                }
                else {
                    this.parseURL(value);
                }
                this.closeSocket();
                this.connected = false;
            }
            this.getContentStream();
        }
        catch (final RuntimeException ex) {
            try {
                this.closeSocket();
            }
            catch (final Exception ex2) {}
            throw ex;
        }
        catch (final IOException ex3) {
            try {
                this.closeSocket();
            }
            catch (final Exception ex4) {}
            throw ex3;
        }
    }
    
    void readHeaders(final Header header) throws IOException {
        String readln;
        while ((readln = this.readln()) != null && readln.length() > 1) {
            final int index = readln.indexOf(":");
            if (index < 0) {
                header.add(null, readln.trim());
            }
            else {
                header.add(readln.substring(0, index), readln.substring(index + 1).trim());
            }
        }
    }
    
    private byte[] createRequest() throws IOException {
        final StringBuffer sb = new StringBuffer(256);
        sb.append(this.method);
        sb.append(' ');
        sb.append(this.requestString());
        sb.append(' ');
        sb.append("HTTP/1.");
        if (this.httpVersion == 0) {
            sb.append("0\r\n");
        }
        else {
            sb.append("1\r\n");
        }
        if (this.reqHeader.get("User-Agent") == null) {
            final String s = (String)AccessController.doPrivileged(new PriviAction("http.agent"));
            if (s != null) {
                sb.append("User-Agent: ");
                sb.append(s);
                sb.append("\r\n");
            }
        }
        if (this.reqHeader.get("Host") == null) {
            sb.append("Host: ");
            sb.append(this.getHost());
            final int port = this.getPort();
            if (port != 80) {
                sb.append(':');
                sb.append(Integer.toString(port));
            }
            sb.append("\r\n");
        }
        if (this.httpVersion > 0 && this.reqHeader.get("Connection") == null) {
            sb.append("Connection: close\r\n");
        }
        if (this.os != null) {
            if (this.reqHeader.get("Content-Type") == null) {
                sb.append("Content-Type: application/x-www-form-urlencoded\r\n");
            }
            if (this.os.isCached()) {
                sb.append("Content-Length: ");
                sb.append(Integer.toString(this.os.size()));
                sb.append("\r\n");
            }
            else if (this.os.isChunked()) {
                sb.append("Transfer-Encoding: chunked\r\n");
            }
        }
        for (int i = 0; i < this.reqHeader.length(); ++i) {
            final String key = this.reqHeader.getKey(i);
            if (key != null) {
                final String lowerCase = key.toLowerCase();
                if (!lowerCase.equals("content-length") && ((this.os != null && !this.os.isChunked()) || !lowerCase.equals("transfer-encoding"))) {
                    sb.append(key);
                    sb.append(": ");
                    sb.append(this.reqHeader.get(i));
                    sb.append("\r\n");
                }
            }
        }
        sb.append("\r\n");
        return sb.toString().getBytes("ISO8859_1");
    }
    
    void sendRequest() throws IOException {
        final byte[] request = this.createRequest();
        this.connect();
        byte[] byteArray = null;
        if (this.os != null && this.os.isCached()) {
            byteArray = this.os.toByteArray();
        }
        this.socketOut.write(request);
        if (byteArray != null) {
            this.socketOut.write(byteArray);
        }
        if (this.os == null || byteArray != null) {
            this.socketOut.flush();
        }
        this.sentRequest = true;
    }
    
    void readServerResponse() throws IOException {
        this.is = new BufferedInputStream(this.socket.openInputStream());
        do {
            this.responseCode = -1;
            this.responseMessage = null;
            this.resHeader = new Header(true);
            final String readln = this.readln();
            if (readln != null) {
                this.resHeader.add(null, readln.trim());
                this.readHeaders(this.resHeader);
            }
        } while (this.getResponseCode() == 100);
    }
    
    String readln() throws IOException {
        int n = 0;
        final StringBuffer sb = new StringBuffer(80);
        int i = this.is.read();
        if (i < 0) {
            return null;
        }
        while (i != 10) {
            if (n != 0) {
                sb.append('\r');
                n = 0;
            }
            if (i == 13) {
                n = 1;
            }
            else {
                sb.append((char)i);
            }
            i = this.is.read();
            if (i < 0) {
                break;
            }
        }
        return sb.toString();
    }
    
    protected void connect() throws IOException {
        if (this.connected) {
            return;
        }
        this.socket = this.openSocket(this.timeout, this.socketOptions);
        this.connected = true;
        this.socketOut = this.socket.openOutputStream();
    }
    
    protected StreamConnection openSocket(final boolean b, final String s) throws IOException {
        this.openNetworkInterfaceAndUpdateProxyInformation();
        final String string = "//" + this.getHostName() + ":" + this.getHostPort() + s;
        final com.ibm.oti.connection.socket.Connection connection = new com.ibm.oti.connection.socket.Connection();
        connection.setParameters(string, 3, b);
        return connection;
    }
    
    protected void openNetworkInterfaceAndUpdateProxyInformation() {
        final String s = (String)AccessController.doPrivileged(new PriviAction("http.proxyHost"));
        final String s2 = (String)AccessController.doPrivileged(new PriviAction("http.proxyPort"));
        if (s == null || s2 == null) {
            final String[] httpProxyParms = VM.getHttpProxyParms();
            if (httpProxyParms == null) {
                return;
            }
            this.proxyName = httpProxyParms[0];
            this.proxyPort = Integer.parseInt(httpProxyParms[1]);
            AccessController.doPrivileged(new PrivilegedAction() {
                public Object run() {
                    final Properties properties = System.getProperties();
                    properties.setProperty("http.proxyHost", Connection.this.proxyName);
                    properties.setProperty("http.proxyPort", httpProxyParms[1]);
                    return null;
                }
            });
        }
    }
    
    public InputStream openInputStream() throws IOException {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkConnect(this.getHost(), this.getHostPort());
        }
        if (this.conClosed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        if (this.inputStatus != 0) {
            throw new IOException(Msg.getString("K0192"));
        }
        this.doRequest();
        this.inputStatus = 1;
        return new InputStream() {
            public int available() throws IOException {
                if (Connection.this.inputStatus == 2) {
                    throw new IOException(Msg.getString("K0059"));
                }
                return Connection.this.uis.available();
            }
            
            public int read() throws IOException {
                if (Connection.this.inputStatus == 2) {
                    throw new IOException(Msg.getString("K0059"));
                }
                return Connection.this.uis.read();
            }
            
            public int read(final byte[] array, final int n, final int n2) throws IOException {
                if (Connection.this.inputStatus == 2) {
                    throw new IOException(Msg.getString("K0059"));
                }
                return Connection.this.uis.read(array, n, n2);
            }
            
            public long skip(final int n) throws IOException {
                if (Connection.this.inputStatus == 2) {
                    throw new IOException(Msg.getString("K0059"));
                }
                return Connection.this.uis.skip(n);
            }
            
            public void close() throws IOException {
                if (Connection.this.inputStatus != 2) {
                    Connection.access$1(Connection.this, 2);
                    Connection.this.closeSocket();
                }
            }
        };
    }
    
    private InputStream getContentStream() throws IOException {
        final String value = this.resHeader.get("Transfer-Encoding");
        if (value != null && value.toLowerCase().equals("chunked")) {
            return this.uis = new ChunkedInputStream();
        }
        final String value2 = this.resHeader.get("Content-Length");
        if (value2 != null) {
            try {
                return this.uis = new LimitedInputStream(Integer.parseInt(value2));
            }
            catch (final NumberFormatException ex) {}
        }
        return this.uis = this.is;
    }
    
    public OutputStream openOutputStream() throws IOException {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkConnect(this.getHost(), this.getHostPort());
        }
        if (this.conClosed) {
            throw new IOException(Msg.getString("K00ac"));
        }
        if (this.access != 2 && this.access != 3) {
            throw new IOException(Msg.getString("K00aa"));
        }
        if (this.sentRequest && this.os == null) {
            throw new IOException(Msg.getString("K0037"));
        }
        if (this.outputStatus != 0) {
            throw new IOException(Msg.getString("K0192"));
        }
        if (this.os == null) {
            String s = this.reqHeader.get("Transfer-Encoding");
            if (s != null) {
                s = s.toLowerCase();
            }
            this.os = new HttpOutputStream(this.sendChunked || "chunked".equals(s));
        }
        this.outputStatus = 1;
        return new OutputStream() {
            public void write(final int n) throws IOException {
                if (Connection.this.outputStatus == 2) {
                    throw new IOException(Msg.getString("K0059"));
                }
                Connection.this.os.write(n);
            }
            
            public void write(final byte[] array, final int n, final int n2) throws IOException {
                if (Connection.this.outputStatus == 2) {
                    throw new IOException(Msg.getString("K0059"));
                }
                Connection.this.os.write(array, n, n2);
            }
            
            public void flush() throws IOException {
                if (Connection.this.outputStatus == 2) {
                    throw new IOException(Msg.getString("K0059"));
                }
                Connection.this.os.flush();
            }
            
            public void close() throws IOException {
                if (Connection.this.outputStatus != 2) {
                    Connection.access$3(Connection.this, 2);
                    Connection.this.os.close();
                }
            }
        };
    }
    
    private String requestString() {
        if (this.proxyName != null) {
            return this.getURL();
        }
        return (this.file == null) ? "/" : this.file;
    }
    
    protected String getHostName() {
        if (this.proxyName != null) {
            return this.proxyName;
        }
        return this.getHost();
    }
    
    protected int getHostPort() {
        if (this.proxyName != null) {
            return this.proxyPort;
        }
        return this.getPort();
    }
    
    public long getLength() {
        try {
            final String headerField = this.getHeaderField("Content-Length");
            if (headerField == null) {
                return -1L;
            }
            return Long.parseLong(headerField);
        }
        catch (final IOException ex) {
            return -1L;
        }
        catch (final NumberFormatException ex2) {
            return -1L;
        }
    }
    
    public String getEncoding() {
        try {
            return this.getHeaderField("Content-Encoding");
        }
        catch (final IOException ex) {
            return null;
        }
    }
    
    public String getType() {
        try {
            return this.getHeaderField("Content-Type");
        }
        catch (final IOException ex) {
            return null;
        }
    }
    
    protected boolean isClosed() {
        return this.conClosed;
    }
    
    public static void allowProxyParameter() {
        Connection.allowProxyParameter = true;
    }
    
    static /* synthetic */ void access$1(final Connection connection, final int inputStatus) {
        connection.inputStatus = inputStatus;
    }
    
    static /* synthetic */ void access$3(final Connection connection, final int outputStatus) {
        connection.outputStatus = outputStatus;
    }
    
    private final class HttpOutputStream extends OutputStream
    {
        static final int MAX = 1024;
        ByteArrayOutputStream cache;
        boolean chunked;
        boolean closed;
        
        public HttpOutputStream(final boolean chunked) {
            this.cache = new ByteArrayOutputStream(1031);
            this.closed = false;
            this.chunked = chunked;
        }
        
        private void output(final String s) throws IOException {
            Connection.this.socketOut.write(s.getBytes("ISO8859_1"));
        }
        
        synchronized void sendCache(final boolean b) throws IOException {
            if (this.cache == null) {
                return;
            }
            final int size = this.cache.size();
            if (size > 0 || b) {
                if (size > 0) {
                    this.output(String.valueOf(Integer.toHexString(size)) + "\r\n");
                    this.cache.write(13);
                    this.cache.write(10);
                }
                if (b) {
                    this.cache.write(48);
                    this.cache.write(13);
                    this.cache.write(10);
                    this.cache.write(13);
                    this.cache.write(10);
                }
                Connection.this.socketOut.write(this.cache.toByteArray());
                if (b) {
                    Connection.this.socketOut.flush();
                    this.chunked = false;
                    this.cache = null;
                }
                else {
                    this.cache.reset();
                }
            }
        }
        
        public synchronized void flush() throws IOException {
            if (this.closed) {
                throw new IOException(Msg.getString("K0059"));
            }
            if (!Connection.this.sentRequest) {
                this.chunked = true;
                Connection.this.sendRequest();
            }
            this.sendCache(false);
            Connection.this.socketOut.flush();
        }
        
        public synchronized void close() throws IOException {
            if (this.closed) {
                return;
            }
            this.closed = true;
            IOException ex = null;
            try {
                if (this.chunked) {
                    if (Connection.this.sentRequest && Connection.this.socketOut != null) {
                        this.sendCache(this.closed);
                    }
                }
                else if (!Connection.this.sentRequest) {
                    Connection.this.sendRequest();
                }
            }
            catch (final IOException ex2) {
                ex = ex2;
            }
            if (Connection.this.conClosed) {
                if (Connection.this.socketOut != null) {
                    Connection.this.socketOut.close();
                }
                if (Connection.this.socket != null) {
                    Connection.this.socket.close();
                }
            }
            if (ex != null) {
                throw ex;
            }
        }
        
        public synchronized void write(final int n) throws IOException {
            if (this.closed) {
                throw new IOException(Msg.getString("K0059"));
            }
            if (this.cache != null) {
                this.cache.write(n);
                if (this.chunked && this.cache.size() >= 1024) {
                    this.sendCache(false);
                }
            }
        }
        
        public synchronized void write(final byte[] array, final int n, final int n2) throws IOException {
            if (this.closed) {
                throw new IOException(Msg.getString("K0059"));
            }
            if (array == null) {
                throw new NullPointerException();
            }
            if (n < 0 || n2 < 0 || n > array.length || array.length - n < n2) {
                throw new ArrayIndexOutOfBoundsException(Msg.getString("K002f"));
            }
            if (!this.chunked || this.cache.size() + n2 < 1024) {
                if (this.cache != null) {
                    this.cache.write(array, n, n2);
                }
            }
            else {
                if (this.chunked) {
                    if (!Connection.this.sentRequest) {
                        Connection.this.sendRequest();
                    }
                    this.output(String.valueOf(Integer.toHexString(n2 + this.cache.size())) + "\r\n");
                }
                Connection.this.socketOut.write(this.cache.toByteArray());
                this.cache.reset();
                Connection.this.socketOut.write(array, n, n2);
                if (this.chunked) {
                    this.output("\r\n");
                }
            }
        }
        
        synchronized int size() {
            return this.cache.size();
        }
        
        synchronized byte[] toByteArray() {
            final byte[] byteArray = this.cache.toByteArray();
            this.cache = null;
            return byteArray;
        }
        
        boolean isCached() {
            return !this.chunked;
        }
        
        boolean isChunked() {
            return this.chunked;
        }
    }
    
    private final class ChunkedInputStream extends InputStream
    {
        int bytesRemaining;
        boolean atEnd;
        
        public ChunkedInputStream() throws IOException {
            this.bytesRemaining = -1;
            this.atEnd = false;
            this.readChunkSize();
        }
        
        public void close() throws IOException {
            this.atEnd = true;
            Connection.this.closeSocket();
        }
        
        public int available() throws IOException {
            final int available = Connection.this.is.available();
            if (available > this.bytesRemaining) {
                return this.bytesRemaining;
            }
            return available;
        }
        
        private void readChunkSize() throws IOException {
            if (this.atEnd) {
                return;
            }
            if (this.bytesRemaining == 0) {
                Connection.this.readln();
            }
            String s = Connection.this.readln();
            final int index = s.indexOf(";");
            if (index >= 0) {
                s = s.substring(0, index);
            }
            this.bytesRemaining = Integer.parseInt(s.trim(), 16);
            if (this.bytesRemaining == 0) {
                this.atEnd = true;
                final Connection this$0 = Connection.this;
                this$0.readHeaders(this$0.resHeader);
            }
        }
        
        public int read() throws IOException {
            if (this.bytesRemaining <= 0) {
                this.readChunkSize();
            }
            if (this.atEnd) {
                return -1;
            }
            --this.bytesRemaining;
            return Connection.this.is.read();
        }
        
        public int read(final byte[] array, final int n, int bytesRemaining) throws IOException {
            if (array == null) {
                throw new NullPointerException();
            }
            if (n < 0 || bytesRemaining < 0 || n > array.length || array.length - n < bytesRemaining) {
                throw new ArrayIndexOutOfBoundsException();
            }
            if (this.bytesRemaining <= 0) {
                this.readChunkSize();
            }
            if (this.atEnd) {
                return -1;
            }
            if (bytesRemaining > this.bytesRemaining) {
                bytesRemaining = this.bytesRemaining;
            }
            final int read = Connection.this.is.read(array, n, bytesRemaining);
            if (read > 0) {
                this.bytesRemaining -= read;
            }
            return read;
        }
        
        public long skip(int bytesRemaining) throws IOException {
            if (this.atEnd) {
                return -1L;
            }
            if (this.bytesRemaining <= 0) {
                this.readChunkSize();
            }
            if (bytesRemaining > this.bytesRemaining) {
                bytesRemaining = this.bytesRemaining;
            }
            final long skip = Connection.this.is.skip(bytesRemaining);
            if (skip > 0L) {
                this.bytesRemaining -= (int)skip;
            }
            return skip;
        }
    }
    
    private final class LimitedInputStream extends InputStream
    {
        int bytesRemaining;
        
        public LimitedInputStream(final int bytesRemaining) {
            this.bytesRemaining = bytesRemaining;
        }
        
        public void close() throws IOException {
            this.bytesRemaining = 0;
            Connection.this.closeSocket();
        }
        
        public int available() throws IOException {
            final int available = Connection.this.is.available();
            if (available > this.bytesRemaining) {
                return this.bytesRemaining;
            }
            return available;
        }
        
        public int read() throws IOException {
            if (this.bytesRemaining <= 0) {
                return -1;
            }
            final int read = Connection.this.is.read();
            --this.bytesRemaining;
            return read;
        }
        
        public int read(final byte[] array, final int n, int bytesRemaining) throws IOException {
            if (array == null) {
                throw new NullPointerException();
            }
            if (n < 0 || bytesRemaining < 0 || n > array.length || array.length - n < bytesRemaining) {
                throw new ArrayIndexOutOfBoundsException();
            }
            if (this.bytesRemaining <= 0) {
                return -1;
            }
            if (bytesRemaining > this.bytesRemaining) {
                bytesRemaining = this.bytesRemaining;
            }
            final int read = Connection.this.is.read(array, n, bytesRemaining);
            if (read > 0) {
                this.bytesRemaining -= read;
            }
            return read;
        }
        
        public long skip(int bytesRemaining) throws IOException {
            if (this.bytesRemaining <= 0) {
                return -1L;
            }
            if (bytesRemaining > this.bytesRemaining) {
                bytesRemaining = this.bytesRemaining;
            }
            final long skip = Connection.this.is.skip(bytesRemaining);
            if (skip > 0L) {
                this.bytesRemaining -= (int)skip;
            }
            return skip;
        }
    }
}
