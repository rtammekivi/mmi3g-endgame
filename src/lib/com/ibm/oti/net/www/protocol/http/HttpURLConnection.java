// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.net.www.protocol.http;

import java.io.ByteArrayOutputStream;
import java.net.PasswordAuthentication;
import com.ibm.oti.util.BASE64Encoder;
import java.net.Authenticator;
import java.net.InetAddress;
import java.util.Date;
import java.util.TimeZone;
import java.text.SimpleDateFormat;
import java.util.Locale;
import java.net.SocketPermission;
import java.security.Permission;
import java.io.FileNotFoundException;
import java.net.ProtocolException;
import com.ibm.oti.util.Msg;
import java.util.Properties;
import com.ibm.oti.vm.VM;
import java.security.PrivilegedAction;
import java.security.AccessController;
import com.ibm.oti.util.PriviAction;
import java.io.IOException;
import java.net.Socket;
import java.io.BufferedInputStream;
import java.net.URL;
import java.io.OutputStream;
import java.io.InputStream;

public class HttpURLConnection extends java.net.HttpURLConnection
{
    int httpVersion;
    private final int defaultPort;
    InputStream is;
    private InputStream uis;
    OutputStream socketOut;
    private HttpOutputStream os;
    private boolean sentRequest;
    boolean sendChunked;
    String proxyName;
    private int hostPort;
    boolean isTextFile;
    private int readTimeout;
    private static Header defaultReqHeader;
    private Header reqHeader;
    private Header resHeader;
    
    static {
        HttpURLConnection.defaultReqHeader = new Header();
    }
    
    protected HttpURLConnection(final URL url) {
        this(url, 80);
    }
    
    protected HttpURLConnection(final URL url, final int defaultPort) {
        super(url);
        this.httpVersion = 1;
        this.sentRequest = false;
        this.sendChunked = false;
        this.hostPort = -1;
        this.isTextFile = false;
        this.readTimeout = -1;
        this.defaultPort = defaultPort;
        this.reqHeader = (Header)HttpURLConnection.defaultReqHeader.clone();
        final String file = url.getFile();
        if (file.endsWith("/")) {
            this.isTextFile = true;
        }
        else {
            final int lastIndex = file.lastIndexOf(46);
            if (lastIndex >= 0) {
                final String lowerCase = file.substring(lastIndex + 1).toLowerCase();
                this.isTextFile = (lowerCase.equals("txt") || lowerCase.equals("html") || lowerCase.equals("htm"));
            }
        }
    }
    
    public void connect() throws IOException {
        if (super.connected) {
            return;
        }
        this.openNetworkInterfaceAndUpdateProxyInformation();
        final Socket openSocket = this.openSocket();
        if (this.readTimeout >= 0) {
            openSocket.setSoTimeout(this.readTimeout);
        }
        super.connected = true;
        this.socketOut = openSocket.getOutputStream();
        this.is = new BufferedInputStream(openSocket.getInputStream());
    }
    
    protected Socket openSocket() throws IOException {
        return new Socket(this.getHostName(), this.getHostPort());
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
            this.hostPort = Integer.parseInt(httpProxyParms[1]);
            AccessController.doPrivileged(new PrivilegedAction() {
                public Object run() {
                    final Properties properties = System.getProperties();
                    properties.setProperty("http.proxyHost", HttpURLConnection.this.proxyName);
                    properties.setProperty("http.proxyPort", httpProxyParms[1]);
                    return null;
                }
            });
        }
    }
    
    public void setReadTimeout(final int readTimeout) {
        if (readTimeout < 0) {
            throw new IllegalArgumentException(Msg.getString("K0036"));
        }
        this.readTimeout = readTimeout;
    }
    
    public void disconnect() {
        try {
            this.closeSocket();
        }
        catch (final IOException ex) {}
    }
    
    void closeSocket() throws IOException {
        if (this.is != null) {
            this.is.close();
        }
    }
    
    void endRequest() throws IOException {
        if (this.os != null) {
            this.os.close();
        }
        this.sentRequest = false;
    }
    
    public static String getDefaultRequestProperty(final String s) {
        return HttpURLConnection.defaultReqHeader.get(s);
    }
    
    public InputStream getErrorStream() {
        if (super.connected && super.method != "HEAD" && super.responseCode >= 400) {
            return this.uis;
        }
        return null;
    }
    
    public String getHeaderField(final int n) {
        try {
            this.getInputStream();
            return this.resHeader.get(n);
        }
        catch (final IOException ex) {
            return null;
        }
    }
    
    public String getHeaderField(final String s) {
        try {
            this.getInputStream();
            return this.resHeader.get(s);
        }
        catch (final IOException ex) {
            return null;
        }
    }
    
    public String getHeaderFieldKey(final int n) {
        try {
            this.getInputStream();
            return this.resHeader.getKey(n);
        }
        catch (final IOException ex) {
            return null;
        }
    }
    
    public InputStream getInputStream() throws IOException {
        if (!super.doInput) {
            throw new ProtocolException(Msg.getString("K008d"));
        }
        this.doRequest();
        if (super.responseCode >= 400 && !this.isTextFile) {
            throw new FileNotFoundException(super.url.toString());
        }
        return this.uis;
    }
    
    private InputStream getContentStream() throws IOException {
        if (this.uis != null) {
            return this.uis;
        }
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
    
    public OutputStream getOutputStream() throws IOException {
        if (!super.doOutput) {
            throw new ProtocolException(Msg.getString("K008e"));
        }
        if (this.sentRequest) {
            throw new ProtocolException(Msg.getString("K0090"));
        }
        if (this.os != null) {
            return this.os;
        }
        if (super.method == "GET") {
            this.setRequestMethod("POST");
        }
        if (super.method != "PUT" && super.method != "POST") {
            throw new ProtocolException(Msg.getString("K008f", super.method));
        }
        int int1 = -1;
        final String value = this.reqHeader.get("Content-Length");
        if (value != null) {
            int1 = Integer.parseInt(value);
        }
        final String value2 = this.reqHeader.get("Transfer-Encoding");
        if (this.httpVersion > 0 && value2 != null && "chunked".equals(value2.toLowerCase())) {
            this.sendChunked = true;
            int1 = -1;
        }
        if ((this.httpVersion > 0 && this.sendChunked) || int1 >= 0) {
            this.os = new HttpOutputStream(int1);
            this.doRequest();
            return this.os;
        }
        return this.os = new HttpOutputStream();
    }
    
    public Permission getPermission() throws IOException {
        return new SocketPermission(String.valueOf(this.getHostName()) + ":" + this.getHostPort(), "connect, resolve");
    }
    
    public String getRequestProperty(final String s) {
        if (super.connected) {
            throw new IllegalAccessError(Msg.getString("K0091"));
        }
        return this.reqHeader.get(s);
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
    
    private String requestString() {
        if (this.usingProxy() || this.proxyName != null) {
            return super.url.toString();
        }
        String file = super.url.getFile();
        if (file == null || file.length() == 0) {
            file = "/";
        }
        return file;
    }
    
    private boolean sendRequest() throws IOException {
        final byte[] request = this.createRequest();
        if (!super.connected) {
            this.connect();
        }
        this.socketOut.write(request);
        this.sentRequest = true;
        if (this.os != null && this.os.isCached()) {
            this.socketOut.write(this.os.toByteArray());
        }
        if (this.os == null || this.os.isCached()) {
            this.readServerResponse();
            return true;
        }
        return false;
    }
    
    void readServerResponse() throws IOException {
        this.socketOut.flush();
        do {
            super.responseCode = -1;
            super.responseMessage = null;
            this.resHeader = new Header();
            final String readln = this.readln();
            if (readln != null) {
                this.resHeader.setStatusLine(readln.trim());
                this.readHeaders();
            }
        } while (this.getResponseCode() == 100);
        if (super.method == "HEAD" || (super.responseCode >= 100 && super.responseCode < 200) || super.responseCode == 204 || super.responseCode == 304) {
            this.closeSocket();
            this.uis = new LimitedInputStream(0);
        }
    }
    
    public int getResponseCode() throws IOException {
        this.doRequest();
        if (super.responseCode != -1) {
            return super.responseCode;
        }
        final String statusLine = this.resHeader.getStatusLine();
        if (statusLine == null || !statusLine.startsWith("HTTP/")) {
            return -1;
        }
        statusLine.trim();
        final int n = statusLine.indexOf(" ") + 1;
        if (n == 0) {
            return -1;
        }
        if (statusLine.charAt(n - 2) != '1') {
            this.httpVersion = 0;
        }
        int length = n + 3;
        if (length > statusLine.length()) {
            length = statusLine.length();
        }
        super.responseCode = Integer.parseInt(statusLine.substring(n, length));
        if (length + 1 <= statusLine.length()) {
            super.responseMessage = statusLine.substring(length + 1);
        }
        return super.responseCode;
    }
    
    void readHeaders() throws IOException {
        String readln;
        while ((readln = this.readln()) != null && readln.length() > 1) {
            final int index = readln.indexOf(":");
            if (index < 0) {
                this.resHeader.add("", readln.trim());
            }
            else {
                this.resHeader.add(readln.substring(0, index), readln.substring(index + 1).trim());
            }
        }
    }
    
    private byte[] createRequest() throws IOException {
        final StringBuffer sb = new StringBuffer(256);
        sb.append(super.method);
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
            sb.append("User-Agent: ");
            final String systemProperty = this.getSystemProperty("http.agent");
            if (systemProperty == null) {
                sb.append("Java");
                sb.append(this.getSystemProperty("java.version"));
            }
            else {
                sb.append(systemProperty);
            }
            sb.append("\r\n");
        }
        if (this.reqHeader.get("Host") == null) {
            sb.append("Host: ");
            sb.append(super.url.getHost());
            final int port = super.url.getPort();
            if (port > 0 && port != this.defaultPort) {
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
                if (this.reqHeader.get("Content-Length") == null) {
                    sb.append("Content-Length: ");
                    sb.append(Integer.toString(this.os.size()));
                    sb.append("\r\n");
                }
            }
            else if (this.os.isChunked()) {
                sb.append("Transfer-Encoding: chunked\r\n");
            }
        }
        for (int i = 0; i < this.reqHeader.length(); ++i) {
            final String key = this.reqHeader.getKey(i);
            if (key != null) {
                final String lowerCase = key.toLowerCase();
                if ((this.os != null && !this.os.isChunked()) || (!lowerCase.equals("transfer-encoding") && !lowerCase.equals("content-length"))) {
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
    
    public static void setDefaultRequestProperty(final String s, final String s2) {
        HttpURLConnection.defaultReqHeader.add(s, s2);
    }
    
    public void setIfModifiedSince(final long ifModifiedSince) throws IllegalAccessError {
        super.setIfModifiedSince(ifModifiedSince);
        final SimpleDateFormat simpleDateFormat = new SimpleDateFormat("E, dd MMM yyyy HH:mm:ss 'GMT'", Locale.US);
        simpleDateFormat.setTimeZone(TimeZone.getTimeZone("GMT"));
        this.reqHeader.add("If-Modified-Since", simpleDateFormat.format(new Date(ifModifiedSince)));
    }
    
    public void setRequestProperty(final String s, final String s2) {
        if (super.connected) {
            throw new IllegalAccessError(Msg.getString("K0092"));
        }
        if (s == null) {
            throw new NullPointerException();
        }
        this.reqHeader.set(s, s2);
    }
    
    protected int getHostPort() {
        if (this.hostPort != -1) {
            return this.hostPort;
        }
        final String systemPropertyOrAlternative = this.getSystemPropertyOrAlternative("http.proxyPort", "proxyPort");
        if (systemPropertyOrAlternative != null && this.usingProxy()) {
            this.hostPort = Integer.parseInt(systemPropertyOrAlternative);
        }
        else {
            this.hostPort = super.url.getPort();
        }
        if (this.hostPort < 0) {
            this.hostPort = this.defaultPort;
        }
        return this.hostPort;
    }
    
    protected String getHostName() {
        if (this.proxyName != null) {
            return this.proxyName;
        }
        if (this.usingProxy()) {
            return this.proxyName = this.getSystemPropertyOrAlternative("http.proxyHost", "proxyHost");
        }
        return super.url.getHost();
    }
    
    private String getSystemPropertyOrAlternative(final String s, final String s2) {
        String s3 = this.getSystemProperty(s);
        if (s3 == null) {
            s3 = this.getSystemProperty(s2);
        }
        return s3;
    }
    
    private String getSystemProperty(final String s) {
        return (String)AccessController.doPrivileged(new PriviAction(s));
    }
    
    public boolean usingProxy() {
        final String systemProperty = this.getSystemProperty("http.proxySet");
        if (systemProperty != null) {
            return systemProperty.toLowerCase().equals("true");
        }
        final String systemProperty2 = this.getSystemProperty("proxySet");
        if (systemProperty2 != null) {
            return systemProperty2.toLowerCase().equals("true");
        }
        return this.getSystemProperty("http.proxyHost") != null || this.getSystemProperty("proxyHost") != null;
    }
    
    void doRequest() throws IOException {
        if (this.sentRequest) {
            if (this.resHeader == null && this.os != null) {
                this.os.close();
                this.readServerResponse();
                this.getContentStream();
            }
            return;
        }
        int n = 0;
        while (this.sendRequest()) {
            Label_0511: {
                if (super.responseCode == 401) {
                    final String value = this.resHeader.get("WWW-Authenticate");
                    if (value == null) {
                        break Label_0511;
                    }
                    final String substring = value.substring(0, value.indexOf(" "));
                    String substring2 = null;
                    final String s = "realm=\"";
                    final int index = value.indexOf(s);
                    if (index != -1) {
                        final int n2 = index + s.length();
                        final int index2 = value.indexOf(34, n2);
                        if (index2 != -1) {
                            substring2 = value.substring(n2, index2);
                        }
                    }
                    final PasswordAuthentication requestPasswordAuthentication = Authenticator.requestPasswordAuthentication(InetAddress.getByName(this.getHostName()), this.getHostPort(), super.url.getProtocol(), substring2, substring);
                    if (requestPasswordAuthentication == null) {
                        break Label_0511;
                    }
                    this.endRequest();
                    this.closeSocket();
                    super.connected = false;
                    this.setRequestProperty("Authorization", String.valueOf(substring) + " " + new String(BASE64Encoder.encode((String.valueOf(requestPasswordAuthentication.getUserName()) + ":" + new String(requestPasswordAuthentication.getPassword())).getBytes("ISO8859_1")), "ISO8859_1"));
                }
                else {
                    if (!this.getInstanceFollowRedirects() || (super.responseCode != 300 && super.responseCode != 301 && super.responseCode != 302 && super.responseCode != 303 && super.responseCode != 305) || this.os != null) {
                        break Label_0511;
                    }
                    if (++n > 4) {
                        throw new ProtocolException(Msg.getString("K0093"));
                    }
                    final String headerField = this.getHeaderField("Location");
                    if (headerField == null) {
                        break Label_0511;
                    }
                    if (super.responseCode == 305) {
                        int n3 = 0;
                        if (headerField.startsWith(String.valueOf(super.url.getProtocol()) + ':')) {
                            n3 = super.url.getProtocol().length() + 1;
                        }
                        if (headerField.startsWith("//", n3)) {
                            n3 += 2;
                        }
                        this.setProxy(headerField.substring(n3));
                    }
                    else {
                        super.url = new URL(super.url, headerField);
                        this.hostPort = -1;
                    }
                    this.endRequest();
                    this.closeSocket();
                    super.connected = false;
                }
                continue;
            }
            this.getContentStream();
            return;
        }
    }
    
    private void setProxy(final String proxyName) {
        final int index = proxyName.indexOf(58);
        if (index == -1) {
            this.proxyName = proxyName;
            this.hostPort = this.defaultPort;
        }
        else {
            this.proxyName = proxyName.substring(0, index);
            final String substring = proxyName.substring(index + 1);
            try {
                this.hostPort = Integer.parseInt(substring);
            }
            catch (final NumberFormatException ex) {
                throw new IllegalArgumentException(Msg.getString("K00af", substring));
            }
            if (this.hostPort < 0 || this.hostPort > 65535) {
                throw new IllegalArgumentException(Msg.getString("K00b0"));
            }
        }
    }
    
    private class HttpOutputStream extends OutputStream
    {
        static final int MAX = 1024;
        ByteArrayOutputStream cache;
        boolean writeToSocket;
        boolean closed;
        int limit;
        
        public HttpOutputStream() {
            this.cache = new ByteArrayOutputStream(1031);
            this.closed = false;
            this.limit = -1;
        }
        
        public HttpOutputStream(final int limit) {
            this.cache = new ByteArrayOutputStream(1031);
            this.closed = false;
            this.writeToSocket = true;
            this.limit = limit;
        }
        
        private void output(final String s) throws IOException {
            HttpURLConnection.this.socketOut.write(s.getBytes("ISO8859_1"));
        }
        
        private void sendCache(final boolean b) throws IOException {
            final int size = this.cache.size();
            if (size > 0 || b) {
                if (this.limit < 0) {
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
                }
                HttpURLConnection.this.socketOut.write(this.cache.toByteArray());
                this.cache.reset();
            }
        }
        
        public synchronized void flush() throws IOException {
            if (this.closed) {
                throw new IOException(Msg.getString("K0059"));
            }
            if (this.writeToSocket) {
                this.sendCache(false);
                HttpURLConnection.this.socketOut.flush();
            }
        }
        
        public synchronized void close() throws IOException {
            if (this.closed) {
                return;
            }
            this.closed = true;
            if (this.writeToSocket) {
                if (this.limit > 0) {
                    throw new IOException(Msg.getString("K00a4"));
                }
                this.sendCache(this.closed);
            }
        }
        
        public synchronized void write(final int n) throws IOException {
            if (this.closed) {
                throw new IOException(Msg.getString("K0059"));
            }
            if (this.limit >= 0) {
                if (this.limit == 0) {
                    throw new IOException(Msg.getString("K00b2"));
                }
                --this.limit;
            }
            this.cache.write(n);
            if (this.writeToSocket && this.cache.size() >= 1024) {
                this.sendCache(false);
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
            if (this.limit >= 0) {
                if (n2 > this.limit) {
                    throw new IOException(Msg.getString("K00b2"));
                }
                this.limit -= n2;
            }
            if (!this.writeToSocket || this.cache.size() + n2 < 1024) {
                this.cache.write(array, n, n2);
            }
            else {
                if (this.limit < 0) {
                    this.output(String.valueOf(Integer.toHexString(n2 + this.cache.size())) + "\r\n");
                }
                HttpURLConnection.this.socketOut.write(this.cache.toByteArray());
                this.cache.reset();
                HttpURLConnection.this.socketOut.write(array, n, n2);
                if (this.limit < 0) {
                    this.output("\r\n");
                }
            }
        }
        
        synchronized int size() {
            return this.cache.size();
        }
        
        synchronized byte[] toByteArray() {
            return this.cache.toByteArray();
        }
        
        boolean isCached() {
            return !this.writeToSocket;
        }
        
        boolean isChunked() {
            return this.writeToSocket && this.limit == -1;
        }
    }
    
    private class ChunkedInputStream extends InputStream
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
            HttpURLConnection.this.closeSocket();
        }
        
        public int available() throws IOException {
            final int available = HttpURLConnection.this.is.available();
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
                HttpURLConnection.this.readln();
            }
            String s = HttpURLConnection.this.readln();
            final int index = s.indexOf(59);
            if (index >= 0) {
                s = s.substring(0, index);
            }
            this.bytesRemaining = Integer.parseInt(s.trim(), 16);
            if (this.bytesRemaining == 0) {
                this.atEnd = true;
                HttpURLConnection.this.readHeaders();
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
            return HttpURLConnection.this.is.read();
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
            final int read = HttpURLConnection.this.is.read(array, n, bytesRemaining);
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
            final long skip = HttpURLConnection.this.is.skip(bytesRemaining);
            if (skip > 0L) {
                this.bytesRemaining -= (int)skip;
            }
            return skip;
        }
    }
    
    private class LimitedInputStream extends InputStream
    {
        int bytesRemaining;
        
        public LimitedInputStream(final int bytesRemaining) {
            this.bytesRemaining = bytesRemaining;
        }
        
        public void close() throws IOException {
            this.bytesRemaining = 0;
            HttpURLConnection.this.closeSocket();
        }
        
        public int available() throws IOException {
            final int available = HttpURLConnection.this.is.available();
            if (available > this.bytesRemaining) {
                return this.bytesRemaining;
            }
            return available;
        }
        
        public int read() throws IOException {
            if (this.bytesRemaining <= 0) {
                return -1;
            }
            final int read = HttpURLConnection.this.is.read();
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
            final int read = HttpURLConnection.this.is.read(array, n, bytesRemaining);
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
            final long skip = HttpURLConnection.this.is.skip(bytesRemaining);
            if (skip > 0L) {
                this.bytesRemaining -= (int)skip;
            }
            return skip;
        }
    }
}
