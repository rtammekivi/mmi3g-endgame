/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.slog;

import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.OutputStream;

public class SlogStream {
    private static final String SLOG = "/dev/slog";
    private OutputStream out;

    public SlogStream() {
        String string = System.getProperty("os.name").toLowerCase();
        if (string.indexOf("qnx") != -1 || string.indexOf("windows") != -1 || string.indexOf("nt") != -1) {
            this.openFile();
        }
    }

    public OutputStream getOutputStream() {
        return this.out;
    }

    public void close() {
        this.closeFile();
    }

    private void openFile() {
        try {
            this.out = new FileOutputStream(SLOG);
        }
        catch (FileNotFoundException fileNotFoundException) {
            this.out = null;
        }
    }

    private void closeFile() {
        if (this.out != null) {
            try {
                this.out.flush();
                this.out.close();
            }
            catch (IOException iOException) {
                // empty catch block
            }
            this.out = null;
        }
    }
}

