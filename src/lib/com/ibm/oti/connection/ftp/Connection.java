/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.connection.ftp;

import com.ibm.oti.connection.ConnectionUtil;
import com.ibm.oti.connection.CreateConnection;
import com.ibm.oti.connection.DataConnection;
import com.ibm.oti.util.Msg;
import java.io.BufferedInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import javax.microedition.io.StreamConnection;
import javax.microedition.io.StreamConnectionNotifier;

public class Connection
extends DataConnection
implements CreateConnection {
    private String host;
    private String file;
    private String user = "anonymous";
    private String password = "";
    private int access;
    private InputStream ctrlInput;
    private InputStream inputStream;
    private OutputStream ctrlOutput;
    private OutputStream outputStream;
    private boolean streamOpen = false;
    private static final int FTP_DATAOPEN = 125;
    private static final int FTP_OPENDATA = 150;
    private static final int FTP_OK = 200;
    private static final int FTP_USERREADY = 220;
    private static final int FTP_TRANSFEROK = 226;
    private static final int FTP_LOGGEDIN = 230;
    private static final int FTP_FILEOK = 250;
    private static final int FTP_PASWD = 331;
    private static final int FTP_NOTFOUND = 550;

    public void close() throws IOException {
        this.host = null;
        if (this.streamOpen) return;
        if (this.inputStream != null) {
            this.inputStream.close();
            return;
        }
        this.outputStream.close();
    }

    public InputStream openInputStream() throws IOException {
        if (this.host == null) {
            throw new IOException((String)Msg.getString((String)"K00ac"));
        }
        if (this.access != 1) {
            throw new IOException((String)Msg.getString((String)"K00a9"));
        }
        this.streamOpen = true;
        return this.inputStream;
    }

    public OutputStream openOutputStream() throws IOException {
        if (this.host == null) {
            throw new IOException((String)Msg.getString((String)"K00ac"));
        }
        if (this.access != 2) {
            throw new IOException((String)Msg.getString((String)"K00aa"));
        }
        this.streamOpen = true;
        return this.outputStream;
    }

    private void disconnect(StreamConnection streamConnection, StreamConnectionNotifier streamConnectionNotifier) {
        try {
            if (streamConnection != null) {
                streamConnection.close();
            }
        }
        catch (Exception exception) {}
        try {
            if (this.ctrlInput != null) {
                this.ctrlInput.close();
            }
        }
        catch (Exception exception) {}
        try {
            if (this.ctrlOutput != null) {
                this.ctrlOutput.close();
            }
        }
        catch (Exception exception) {}
        try {
            if (streamConnectionNotifier == null) return;
            streamConnectionNotifier.close();
            return;
        }
        catch (Exception exception) {}
    }

    public void setParameters(String string, int n, boolean bl) throws IOException {
        String[][] stringArray = ConnectionUtil.NO_PARAMETERS;
        int n2 = string.indexOf((int)59);
        if (n2 != -1) {
            stringArray = ConnectionUtil.getParameters((String)string.substring((int)(n2 + 1)));
            string = string.substring((int)0, (int)n2);
        }
        this.setParameters((String)string, (String[][])stringArray, (int)n, (boolean)bl);
    }

    public void setParameters(String string, String[][] stringArray, int n, boolean bl) throws IOException {
        Object object;
        char c = 'I';
        int n2 = 0;
        while (n2 < stringArray.length) {
            object = stringArray[n2][0].toLowerCase();
            if (!((String)object).equals((Object)"type")) throw new IllegalArgumentException((String)Msg.getString((String)"K00a5", (Object)stringArray[n2][0]));
            if (stringArray[n2][1] == null) throw new IllegalArgumentException((String)Msg.getString((String)"K00a5", (Object)stringArray[n2][0]));
            if (stringArray[n2][1].length() > 1) throw new IllegalArgumentException((String)Msg.getString((String)"K0089", (Object)stringArray[n2][1]));
            char c2 = Character.toUpperCase((char)stringArray[n2][1].charAt((int)0));
            if (c2 != 'A' && c2 != 'I') {
                throw new IllegalArgumentException((String)Msg.getString((String)"K0089", (Object)stringArray[n2][1]));
            }
            c = (char)c2;
            ++n2;
        }
        this.access = n;
        if (n == 3) {
            throw new IllegalArgumentException((String)Msg.getString((String)"K00b4"));
        }
        if (string.startsWith((String)"//")) {
            n2 = string.indexOf((int)47, (int)2);
            if (n2 == -1) {
                throw new IllegalArgumentException((String)Msg.getString((String)"K00d6"));
            }
            object = string.substring((int)2, (int)n2);
            this.file = string.substring((int)n2);
            n2 = ((String)object).indexOf((int)64);
            if (n2 != -1) {
                String string2 = ((String)object).substring((int)0, (int)n2);
                object = ((String)object).substring((int)(n2 + 1));
                n2 = string2.indexOf((int)58);
                if (n2 != -1) {
                    this.user = string2.substring((int)0, (int)n2);
                    this.password = string2.substring((int)(n2 + 1));
                } else {
                    this.user = string2;
                }
            }
            this.host = ((String)object).indexOf((String)":") == -1 ? String.valueOf((Object)object) + ":21" : (String)object;
        } else {
            this.host = "localhost:21";
            this.file = string;
        }
        StreamConnection streamConnection = null;
        object = null;
        com.ibm.oti.connection.socket.Connection connection = new com.ibm.oti.connection.socket.Connection();
        connection.setParameters((String)("//" + this.host), (int)3, (boolean)false);
        this.ctrlOutput = connection.openOutputStream();
        this.ctrlInput = new BufferedInputStream((InputStream)connection.openInputStream());
        try {
            this.login();
            this.setType((char)c);
            if (n == 2) {
                this.cd();
            }
            object = new com.ibm.oti.connection.serversocket.Connection();
            ((com.ibm.oti.connection.serversocket.Connection)object).setParameters((String)"//:0;so_timeout=3000", (int)1, (boolean)true);
            this.port((int)((com.ibm.oti.connection.serversocket.Connection)object).getLocalPort(), (String)connection.getLocalAddress());
            if (n == 1) {
                this.getFile();
            } else {
                this.sendFile();
            }
            streamConnection = ((com.ibm.oti.connection.serversocket.Connection)object).acceptAndOpen();
        }
        catch (RuntimeException runtimeException) {
            this.disconnect((StreamConnection)connection, (StreamConnectionNotifier)object);
            throw runtimeException;
        }
        catch (IOException iOException) {
            this.disconnect((StreamConnection)connection, (StreamConnectionNotifier)object);
            throw iOException;
        }
        this.disconnect((StreamConnection)connection, (StreamConnectionNotifier)object);
        if (n == 1) {
            final InputStream inputStream = streamConnection.openInputStream();
            streamConnection.close();
            this.inputStream = new InputStream(){

                public int available() throws IOException {
                    return inputStream.available();
                }

                public int read() throws IOException {
                    return inputStream.read();
                }

                public int read(byte[] byArray, int n, int n2) throws IOException {
                    return inputStream.read((byte[])byArray, (int)n, (int)n2);
                }

                public long skip(long l) throws IOException {
                    return inputStream.skip((long)l);
                }

                public void close() throws IOException {
                    inputStream.close();
                }
            };
            return;
        }
        final OutputStream outputStream = streamConnection.openOutputStream();
        streamConnection.close();
        this.outputStream = new OutputStream(){

            public void write(int n) throws IOException {
                outputStream.write((int)n);
            }

            public void write(byte[] byArray, int n, int n2) throws IOException {
                outputStream.write((byte[])byArray, (int)n, (int)n2);
            }

            public void close() throws IOException {
                outputStream.close();
            }
        };
    }

    private int getReply() throws IOException {
        String string = this.readLine();
        if (string.length() < 4) throw new IOException((String)Msg.getString((String)"K00dd", (Object)string));
        String string2 = string.substring((int)0, (int)3);
        if (string.charAt((int)3) == '-') {
            while (this.readMultiLine((String)string2)) {
            }
        }
        try {
            return Integer.parseInt((String)string2);
        }
        catch (NumberFormatException numberFormatException) {}
        throw new IOException((String)Msg.getString((String)"K00dd", (Object)string));
    }

    private void login() throws IOException {
        int n = this.getReply();
        if (n != 220) {
            throw new IOException((String)Msg.getString((String)"K0097", (Object)this.host));
        }
        this.write((String)("USER " + this.user + "\r\n"));
        n = this.getReply();
        if (n != 331 && n != 230) {
            throw new IOException((String)Msg.getString((String)"K0098", (Object)this.host));
        }
        if (n != 331) return;
        this.write((String)("PASS " + this.password + "\r\n"));
        n = this.getReply();
        if (n == 200) return;
        if (n == 220) return;
        if (n == 230) return;
        throw new IOException((String)Msg.getString((String)"K0098", (Object)this.host));
    }

    private String readLine() throws IOException {
        int n;
        StringBuffer stringBuffer = new StringBuffer();
        while ((n = this.ctrlInput.read()) != 10) {
            stringBuffer.append((char)((char)n));
        }
        return stringBuffer.toString();
    }

    private boolean readMultiLine(String string) throws IOException {
        String string2 = this.readLine();
        if (string2.length() < 4) {
            return true;
        }
        if (!string2.substring((int)0, (int)3).equals((Object)string)) return true;
        if (string2.charAt((int)3) != ' ') return true;
        return false;
    }

    private void setType(char c) throws IOException {
        this.write((String)("TYPE " + c + "\r\n"));
        if (this.getReply() == 200) return;
        throw new IOException((String)Msg.getString((String)"K009b"));
    }

    private void cd() throws IOException {
        int n = this.file.lastIndexOf((int)47);
        if (n <= 0) return;
        String string = this.file.substring((int)0, (int)n);
        this.write((String)("CWD " + string + "\r\n"));
        int n2 = this.getReply();
        if (n2 != 250 && string.length() > 0 && string.charAt((int)0) == '/') {
            this.write((String)("CWD " + string.substring((int)1) + "\r\n"));
            n2 = this.getReply();
        }
        if (n2 == 250) return;
        throw new IOException((String)Msg.getString((String)"K0094"));
    }

    private void sendFile() throws IOException {
        String string = this.file;
        this.write((String)("STOR " + string.substring((int)(string.lastIndexOf((int)47) + 1)) + "\r\n"));
        int n = this.getReply();
        if (n == 150) return;
        if (n == 200) return;
        if (n == 125) return;
        throw new IOException((String)Msg.getString((String)"K009a"));
    }

    private void getFile() throws IOException {
        this.write((String)("RETR " + this.file + "\r\n"));
        int n = this.getReply();
        if (n == 550 && this.file.length() > 0 && this.file.charAt((int)0) == '/') {
            this.write((String)("RETR " + this.file.substring((int)1) + "\r\n"));
            n = this.getReply();
        }
        if (n == 150) return;
        if (n == 226) return;
        throw new IOException((String)Msg.getString((String)"K0096", (int)n));
    }

    private void port(int n, String string) throws IOException {
        string = string.replace((char)'.', (char)',');
        this.write((String)("PORT " + string + "," + (n >> 8) + ',' + (n & 0xFF) + "\r\n"));
        if (this.getReply() == 200) return;
        throw new IOException((String)Msg.getString((String)"K0099"));
    }

    private void write(String string) throws IOException {
        this.ctrlOutput.write((byte[])string.getBytes((String)"ISO8859_1"));
    }
}

