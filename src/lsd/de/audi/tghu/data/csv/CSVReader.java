// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.data.csv;

import java.io.Reader;
import java.io.FileReader;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.BufferedReader;
import java.io.File;
import java.util.ArrayList;

public class CSVReader
{
    static final char QUOTE = '\"';
    static final char DEFAULT_DELIMITER = ';';
    private final ArrayList tmpColumnList;
    private final String delimiterSequence;
    private final char delimiterChar;
    private final String delimiterString;
    private final File file;
    private BufferedReader reader;
    
    public CSVReader(final File file) throws IllegalArgumentException, IOException {
        this(file, ';');
    }
    
    public CSVReader(final File file, final char delimiterChar) throws IllegalArgumentException, IOException {
        this.tmpColumnList = new ArrayList();
        if (file == null) {
            throw new IllegalArgumentException("Parameter csvFile is null!");
        }
        if (!file.exists()) {
            throw new FileNotFoundException("CSV file \"" + file + "\" not found!");
        }
        if (!file.isFile()) {
            throw new IOException("CSV file \"" + file + "\" is not a file!");
        }
        if (!file.canRead()) {
            throw new IOException("CSV file \"" + file + "\" is not readable!");
        }
        final String value = String.valueOf('\"');
        this.delimiterSequence = value + String.valueOf(delimiterChar) + value;
        this.delimiterChar = delimiterChar;
        this.delimiterString = String.valueOf(delimiterChar);
        this.file = file;
    }
    
    public String[] readLine() throws IOException {
        try {
            if (this.reader == null) {
                this.reader = new BufferedReader(new FileReader(this.file));
            }
            final String line = this.reader.readLine();
            if (line == null) {
                this.reader.close();
                return null;
            }
            return this.parseLine(line);
        }
        catch (final IOException ex) {
            if (this.reader != null) {
                this.reader.close();
            }
            throw ex;
        }
    }
    
    String[] parseLine(String string) {
        this.tmpColumnList.clear();
        String string2 = string.trim().substring(1, string.length() - 1);
        String[] stringArray = this.split(string2, 0);
        return this.undoEscapingSpecialCharacters(stringArray);
    }
    
    String undoEscapingSpecialCharacters(String string) {
        StringBuffer stringBuffer = new StringBuffer(string);
        for (int i = 0; i < stringBuffer.length(); ++i) {
            char c = stringBuffer.charAt(i);
            if (c == '\\') {
                char c2 = stringBuffer.charAt(i + 1);
                if (c2 == this.delimiterChar) {
                    stringBuffer.replace(i, i + 2, this.delimiterString);
                    continue;
                }
                if (c2 == '\\') {
                    stringBuffer.replace(i, i + 2, "\\");
                    continue;
                }
                if (c2 == 'n') {
                    stringBuffer.replace(i, i + 2, "\n");
                    continue;
                }
                if (c2 == 'r') {
                    stringBuffer.replace(i, i + 2, "\r");
                }
            }
        }
        return stringBuffer.toString();
    }
    
    private String[] undoEscapingSpecialCharacters(final String[] array) {
        for (int i = 0; i < array.length; ++i) {
            array[i] = this.undoEscapingSpecialCharacters(array[i]);
        }
        return array;
    }
    
    private String[] split(String str, int i) {
        boolean z = false;
        int iIndexOf = str.indexOf(this.delimiterSequence, i);
        if (iIndexOf == -1) {
            iIndexOf = str.length();
            z = true;
        }
        String substring = str.substring(i, iIndexOf);
        this.tmpColumnList.add(substring);
        if (z) {
            String[] strArr = new String[this.tmpColumnList.size()];
            this.tmpColumnList.toArray(strArr);
            return strArr;
        }
        return split(str, iIndexOf + this.delimiterSequence.length());
    }
}
