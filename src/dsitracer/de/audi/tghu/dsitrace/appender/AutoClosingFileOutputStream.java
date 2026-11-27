/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.OutputStream;

public class AutoClosingFileOutputStream
extends FileOutputStream {
    private String fFile;
    private OutputStream out;

    public AutoClosingFileOutputStream(String string, boolean bl) throws FileNotFoundException, IOException {
        super(string + '~', false);
        super.close();
        File file = new File(string + '~');
        file.delete();
        if (!bl) {
            file = new File(string);
            file.delete();
        }
        this.fFile = string;
    }

    public void close() throws IOException {
        this.flush();
    }

    public void flush() throws IOException {
        if (this.out != null) {
            this.out.close();
            this.out = null;
        }
    }

    public void write(byte[] byArray, int n, int n2) throws IOException {
        if (this.out == null) {
            this.out = new FileOutputStream(this.fFile, true);
        }
        this.out.write(byArray, n, n2);
    }

    public void write(int n) throws IOException {
        if (this.out == null) {
            this.out = new FileOutputStream(this.fFile, true);
        }
        this.out.write(n);
    }
}

