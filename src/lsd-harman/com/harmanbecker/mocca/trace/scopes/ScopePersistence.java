/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.scopes;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;

public class ScopePersistence {
    private String location;
    private File persistFile;

    public ScopePersistence(String string) {
        this.location = "/HBpersistence/persistTrace" + string + ".bin";
        this.persistFile = new File(this.location);
    }

    public InputStream getInputStream() {
        if (!this.exists()) {
            return null;
        }
        FileInputStream fileInputStream = null;
        try {
            fileInputStream = new FileInputStream(this.persistFile);
        }
        catch (FileNotFoundException fileNotFoundException) {
            return null;
        }
        return fileInputStream;
    }

    public OutputStream getOutputStream() {
        FileOutputStream fileOutputStream;
        try {
            fileOutputStream = new FileOutputStream(this.location);
        }
        catch (FileNotFoundException fileNotFoundException) {
            return null;
        }
        return fileOutputStream;
    }

    public boolean remove() {
        File file = new File(this.location);
        if (file.exists()) {
            return file.delete();
        }
        return true;
    }

    public boolean exists() {
        return this.persistFile.exists();
    }
}

