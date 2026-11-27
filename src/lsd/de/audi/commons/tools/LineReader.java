/*
 * Decompiled with CFR 0.152.
 */
package de.audi.commons.tools;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.LineNumberReader;
import java.io.UnsupportedEncodingException;

public class LineReader {
    private File file;
    private FileInputStream fileInputStream;
    private InputStreamReader inputStreamReader;
    private LineNumberReader reader;

    public LineReader(File file) throws FileNotFoundException, UnsupportedEncodingException {
        this.prepareReader(file);
    }

    public LineReader(String string) throws FileNotFoundException, UnsupportedEncodingException {
        this.file = new File(string);
        this.prepareReader(this.file);
    }

    private void prepareReader(File file) throws FileNotFoundException, UnsupportedEncodingException {
        this.fileInputStream = new FileInputStream(file);
        this.inputStreamReader = new InputStreamReader(this.fileInputStream, "CP1252");
        this.reader = new LineNumberReader(this.inputStreamReader);
    }

    public String readln() throws IOException {
        String string = this.reader.readLine();
        return string;
    }

    public int getLastReadLine() {
        return this.reader.getLineNumber() - 1;
    }

    public boolean ready() throws IOException {
        boolean bl = this.reader.ready();
        return bl;
    }

    public String getFileName() {
        return this.file.getName();
    }

    public void close() throws IOException {
        this.reader.close();
        this.inputStreamReader.close();
        this.fileInputStream.close();
    }
}

