/*
 * Decompiled with CFR 0.152.
 */
package java.io;

import com.ibm.oti.util.Msg;
import java.io.File;
import java.io.FileDescriptor;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.OutputStream;

public class FileOutputStream
extends OutputStream {
    FileDescriptor fd;

    static {
        FileOutputStream.oneTimeInitialization();
    }

    private static native void oneTimeInitialization();

    public FileOutputStream(File file) throws FileNotFoundException {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkWrite(file.getPath());
        }
        this.fd = new FileDescriptor();
        if (this.openImpl(file.properPath(true), false) != 0) {
            throw new FileNotFoundException(file.getPath());
        }
    }

    public FileOutputStream(FileDescriptor fileDescriptor) {
        if (fileDescriptor != null) {
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkWrite(fileDescriptor);
            }
        } else {
            throw new NullPointerException(Msg.getString("K006c"));
        }
        this.fd = fileDescriptor;
    }

    public FileOutputStream(String string) throws FileNotFoundException {
        this(string, false);
    }

    public FileOutputStream(String string, boolean bl) throws FileNotFoundException {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkWrite(string);
        }
        this.fd = new FileDescriptor();
        File file = new File(string);
        if (this.openImpl(file.properPath(true), bl) != 0) {
            throw new FileNotFoundException(string);
        }
    }

    public void close() throws IOException {
        this.closeImpl();
    }

    private native void closeImpl() throws IOException;

    protected void finalize() throws IOException {
        if (this.fd != null) {
            this.close();
        }
    }

    public final FileDescriptor getFD() throws IOException {
        if (this.fd != null) {
            return this.fd;
        }
        throw new IOException();
    }

    private native int openImpl(byte[] var1, boolean var2);

    public void write(byte[] byArray) throws IOException {
        this.write(byArray, 0, byArray.length);
    }

    public void write(byte[] byArray, int n, int n2) throws IOException {
        if (this.fd == null) {
            throw new IOException();
        }
        this.writeImpl(byArray, n, n2, this.getFD().descriptor);
    }

    private native void writeImpl(byte[] var1, int var2, int var3, long var4) throws IOException;

    public void write(int n) throws IOException {
        if (this.fd == null) {
            throw new IOException();
        }
        this.writeByteImpl(n, this.getFD().descriptor);
    }

    private native void writeByteImpl(int var1, long var2) throws IOException;
}

