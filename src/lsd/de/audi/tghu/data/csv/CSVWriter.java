// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.data.csv;

import java.io.Writer;
import java.io.FileWriter;
import java.io.IOException;
import java.io.BufferedWriter;
import java.io.File;

public class CSVWriter
{
    private final File file;
    private final char delimiterChar;
    private boolean isNotFirstLine;
    private BufferedWriter writer;
    
    public CSVWriter(final File file) throws IOException {
        this(file, ';');
    }
    
    public CSVWriter(final File file, final char delimiterChar) throws IOException {
        this.isNotFirstLine = false;
        if (file == null) {
            throw new IllegalArgumentException("Parameter csvFile is null!");
        }
        file.createNewFile();
        if (!file.isFile()) {
            throw new IOException("CSV file \"" + file + "\" is not a file!");
        }
        this.delimiterChar = delimiterChar;
        this.file = file;
    }
    
    public void writeLine(final String[] array) throws IOException {
        try {
            if (this.writer == null) {
                this.writer = new BufferedWriter(new FileWriter(this.file));
            }
            if (this.isNotFirstLine) {
                this.writer.newLine();
            }
            this.writer.write(this.composeLine(array));
            this.isNotFirstLine = true;
        }
        catch (final IOException ex) {
            this.close();
            throw ex;
        }
    }
    
    public void close() throws IOException {
        if (this.writer != null) {
            this.writer.close();
        }
    }
    
    String composeLine(final String[] array) {
        final StringBuffer sb = new StringBuffer(this.calculateBufferSize(array));
        for (int i = 0; i < array.length; ++i) {
            sb.append(this.delimiterChar);
            sb.append('\"');
            sb.append(this.escapeSpecialCharacters(array[i]));
            sb.append('\"');
        }
        return sb.substring(1);
    }
    
    String escapeSpecialCharacters(final String s) {
        final StringBuffer sb = new StringBuffer(s.length() << 1);
        sb.append(s);
        for (int i = sb.length() - 1; i >= 0; --i) {
            final char char1 = sb.charAt(i);
            if (char1 == this.delimiterChar) {
                sb.insert(i, '\\');
            }
            else if (char1 == '\n') {
                sb.replace(i, i + 1, "\\n");
            }
            else if (char1 == '\r') {
                sb.replace(i, i + 1, "\\r");
            }
            else if (char1 == '\\') {
                sb.replace(i, i + 1, "\\\\");
            }
        }
        return sb.toString();
    }
    
    private int calculateBufferSize(final String[] array) {
        int n = 0;
        for (int i = 0; i < array.length; ++i) {
            n += array[i].length();
            n += 3;
        }
        return n + 20;
    }
}
