// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.fsc;

import java.io.FilenameFilter;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.net.SocketException;
import de.audi.atip.base.Framework;
import java.io.DataOutputStream;
import java.io.DataInputStream;
import java.net.Socket;

public class FSCConnection implements Runnable
{
    Socket socket;
    DataInputStream dis;
    DataOutputStream dos;
    private static String fscDir;
    public static final String fscDirWin = "C:/FSC/";
    public static final String fscDirQNX = "/HBpersistence/FSC/";
    public static final String fscSuffix = ".fsc";
    public static final byte msgTypeReadFSC = 1;
    public static final byte msgTypeWriteFSC = 2;
    public static final int FSCDataLength = 202;
    private static final String[] filler;
    
    public FSCConnection(final Socket socket) {
        final String property = System.getProperty("os.name");
        if (property == null || property.toLowerCase().indexOf("win") == -1) {
            System.out.println("FSCServer: detected QNX");
            FSCConnection.fscDir = "/HBpersistence/FSC/";
        }
        else {
            System.out.println("detected Windows");
            FSCConnection.fscDir = "C:/FSC/";
        }
        System.out.println("FSCServer: starting new FSC Connection...");
        this.socket = socket;
    }
    
    public void run() {
        try {
            this.dis = new DataInputStream(this.socket.getInputStream());
            this.dos = new DataOutputStream(this.socket.getOutputStream());
            this.answerFSCReadRequest();
            this.answerFSCWriteRequest();
            this.answerFSCReadRequest();
            Framework.getMessageDistributor().sendMessage(20);
        }
        catch (final SocketException ex) {
            System.out.println("FSCServer: Socket was closed by client...");
        }
        catch (final IOException ex2) {
            System.out.println("FSCServer: interrupted...connection thread is dead now");
            ex2.printStackTrace();
        }
        finally {
            try {
                dis.close();
                dos.close();
            }
            catch (final Exception ex3) {}
        }
        System.out.println("FSCServer: FSC Connection ends now");
    }
    
    private void answerFSCReadRequest() throws IOException {
        int read;
        final File[] fileList = this.getFileList();
        read = this.dis.read();
        System.out.println("FSCServer: received 1 byte = " + read);
        if (read == 1) {
            System.out.println("FSCServer: ...this means Read FSCS");
            this.sendFSCs(fileList, this.dos);
        }
        else {
            System.out.println("FSCServer: Unknown code in initial message, expected 0x1 and got: " + read);
        }
    }
    
    private void answerFSCWriteRequest() throws IOException {
        final int read = this.dis.read();
        System.out.println("FSCServer: received 1 byte = " + read);
        if (read == 2) {
            this.receiveFSCs(this.dis);
        }
        else {
            System.out.println("FSCServer: Unknown code in initial message, expected 0x2 and got: " + read);
        }
    }
    
    private void receiveFSCs(DataInputStream dataInputStream) {
        byte[] byArray = new byte[202];
        FileOutputStream fileOutputStream = null;
        try {
            int n = dataInputStream.read();
            System.out.println("FSCServer: received number of FSCs to transfer as: " + n);
            for (int i = 0; i < n; ++i) {
                dataInputStream.read(byArray);
                String string = this.getFilename(byArray);
                fileOutputStream = new FileOutputStream(fscDir + string + fscSuffix);
                fileOutputStream.write(byArray);
                System.out.println("FSCServer: written a new FSC to the file system");
                fileOutputStream.close();
            }
        }
        catch (FileNotFoundException fileNotFoundException) {
            fileNotFoundException.printStackTrace();
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
        finally {
            try {
                if (fileOutputStream != null) {
                    fileOutputStream.close();
                }
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }
    
    private String getFilename(byte[] byArray) {
        int n2 = 0;
        int n;
        n2 = n = byArray[2];
        n2 <<= 8;
        n = byArray[3];
        n2 |= n & 0xFF;
        n2 <<= 8;
        n = byArray[4];
        n2 |= n & 0xFF;
        n2 <<= 8;
        n = byArray[5];
        String string = Integer.toHexString(n2 |= n & 0xFF);
        if (string.length() < 8 && string.length() > 0) {
            string = filler[string.length() - 1] + string;
        }
        System.out.println("FSCServer: extracted filename: " + string);
        return string;
    }
    
    private void sendFSCs(File[] fileArray, DataOutputStream dataOutputStream) {
        byte[] byArray = new byte[202];
        int n = 0;
        FileInputStream fileInputStream = null;
        try {
            dataOutputStream.write(1);
            System.out.println("FSCServer: message type READFSCS written");
            if (fileArray != null) {
                dataOutputStream.write((byte)fileArray.length);
                System.out.println("FSCServer: number of fscs written: " + fileArray.length);
                for (int i = 0; i < fileArray.length; ++i) {
                    fileInputStream = new FileInputStream(fileArray[i]);
                    n = fileInputStream.read(byArray);
                    System.out.println("FSCServer: read from file: " + n + " bytes");
                    dataOutputStream.write(byArray);
                    System.out.println("FSCServer: byte array #" + i + " written");
                    System.out.println("FSCServer:  completed writing FSC number: " + i + "/" + fileArray.length);
                    fileInputStream.close();
                }
            } else {
                dataOutputStream.write(0);
                System.out.println("FSCServer: number of fscs written: 0");
            }
            dataOutputStream.flush();
        }
        catch (FileNotFoundException fileNotFoundException) {
            fileNotFoundException.printStackTrace();
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
        finally {
            try {
                if (fileInputStream != null) {
                    fileInputStream.close();
                }
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }
    
    private File[] getFileList() {
        File file = new File(fscDir);
        FilenameFilter filenameFilter = new FilenameFilter(){

            public boolean accept(File file, String string) {
                return string.endsWith(FSCConnection.fscSuffix);
            }
        };
        File[] fileArray = file.listFiles(filenameFilter);
        String[] stringArray = new String[fileArray.length];
        for (int i = 0; i < fileArray.length; ++i) {
            System.out.println("FSCServer: child #" + i + " = " + fileArray[i].getAbsolutePath());
            stringArray[i] = new String(fileArray[i].getAbsolutePath());
        }
        if (fileArray == null || fileArray.length == 0) {
            System.out.println("FSCServer: no FSCs found on target");
            return null;
        }
        return fileArray;
    }
    
    static {
        filler = new String[] { "0000000", "000000", "00000", "0000", "000", "00", "0" };
    }
}
