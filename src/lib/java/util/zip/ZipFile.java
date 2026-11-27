/*
 * Decompiled with CFR 0.152.
 */
package java.util.zip;

import com.ibm.oti.util.Msg;
import com.ibm.oti.util.Util;
import java.io.ByteArrayInputStream;
import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.security.AccessController;
import java.security.PrivilegedAction;
import java.util.Enumeration;
import java.util.NoSuchElementException;
import java.util.zip.ZipConstants;
import java.util.zip.ZipEntry;
import java.util.zip.ZipException;

public class ZipFile
implements ZipConstants {
    private String fileName;
    long descriptor = -1L;
    private int size = -1;
    private int mode;
    public static final int OPEN_READ = 1;
    public static final int OPEN_DELETE = 4;

    static {
        ZipFile.ntvinit();
    }

    public ZipFile(File file) throws ZipException, IOException {
        this(file.getPath());
    }

    public ZipFile(File file, int n) throws IOException {
        if (n == 1 || n == 5) {
            this.fileName = file.getPath();
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkRead(this.fileName);
                if ((n & 4) != 0) {
                    securityManager.checkDelete(this.fileName);
                }
            }
        } else {
            throw new IllegalArgumentException();
        }
        this.mode = n;
        this.openZip(this.fileName);
    }

    public ZipFile(String string) throws IOException {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(string);
        }
        this.fileName = string;
        this.openZip(this.fileName);
    }

    private void openZip(String string) throws IOException {
        int n = this.openZipImpl(Util.getBytes(this.fileName));
        if (n != 0) {
            switch (n) {
                case 1: {
                    throw new ZipException(Msg.getString("K01c3", this.fileName));
                }
                case 2: {
                    throw new ZipException(Msg.getString("K01c4", this.fileName));
                }
            }
            throw new OutOfMemoryError();
        }
    }

    protected void finalize() throws IOException {
        this.close();
    }

    public void close() throws IOException {
        if (this.fileName != null) {
            this.closeZipImpl();
            if ((this.mode & 4) != 0) {
                AccessController.doPrivileged(new PrivilegedAction(){

                    public Object run() {
                        new File(ZipFile.this.fileName).delete();
                        return null;
                    }
                });
            }
        }
    }

    public Enumeration entries() {
        return new ZFEnum();
    }

    public ZipEntry getEntry(String string) {
        if (string != null) {
            ZipEntry zipEntry = this.getEntryImpl(this.descriptor, string);
            return zipEntry;
        }
        throw new NullPointerException();
    }

    public InputStream getInputStream(ZipEntry zipEntry) throws IOException {
        byte[] byArray = this.inflateEntryImpl2(this.descriptor, zipEntry.getName());
        if (byArray == null) {
            return null;
        }
        return new ByteArrayInputStream(byArray);
    }

    public String getName() {
        return this.fileName;
    }

    private synchronized native int openZipImpl(byte[] var1);

    private synchronized native void closeZipImpl() throws IOException;

    private native ZipEntry getEntryImpl(long var1, String var3);

    private native byte[] inflateEntryImpl2(long var1, String var3) throws ZipException;

    public int size() {
        if (this.size != -1) {
            return this.size;
        }
        this.size = 0;
        Enumeration enumeration = this.entries();
        while (enumeration.hasMoreElements()) {
            ++this.size;
            enumeration.nextElement();
        }
        return this.size;
    }

    private static native void ntvinit();

    class ZFEnum
    implements Enumeration {
        private long nextEntryPointer;
        private ZipEntry current;

        ZFEnum() {
            this.nextEntryPointer = this.resetZip(ZipFile.this.descriptor);
            this.current = this.getNextEntry(ZipFile.this.descriptor, this.nextEntryPointer);
        }

        private native long resetZip(long var1);

        private native ZipEntry getNextEntry(long var1, long var3);

        public boolean hasMoreElements() {
            if (ZipFile.this.descriptor == -1L) {
                throw new IllegalStateException();
            }
            return this.current != null;
        }

        public Object nextElement() {
            if (this.current == null) {
                throw new NoSuchElementException();
            }
            ZipEntry zipEntry = this.current;
            this.current = this.getNextEntry(ZipFile.this.descriptor, this.nextEntryPointer);
            return zipEntry;
        }
    }
}

