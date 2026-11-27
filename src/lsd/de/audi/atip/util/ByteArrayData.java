/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.util;

import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.io.UnsupportedEncodingException;
import java.util.Enumeration;
import java.util.Properties;

public class ByteArrayData {
    public static final String DEFAULT_ENCODING = "UTF-8";
    String charset;
    int nr;
    int[] offset;
    byte[] data;
    String[] cache;

    public ByteArrayData(String string) {
        this.charset = string;
    }

    public ByteArrayData() {
        this(DEFAULT_ENCODING);
    }

    public ByteArrayData(InputStream inputStream, String string) throws IOException {
        this(string);
        this.read(inputStream);
    }

    public ByteArrayData(InputStream inputStream) throws IOException {
        this(inputStream, DEFAULT_ENCODING);
    }

    public ByteArrayData(String[] stringArray) {
        this(DEFAULT_ENCODING);
        this.cache = stringArray;
    }

    void clearCache() {
        this.cache = new String[this.nr];
    }

    public void read(InputStream inputStream) throws IOException {
        DataInputStream dataInputStream = new DataInputStream(inputStream);
        this.nr = dataInputStream.readInt();
        if (this.nr >= 0) {
            this.offset = new int[this.nr + 1];
            for (int i = 0; i <= this.nr; ++i) {
                this.offset[i] = dataInputStream.readInt();
            }
            if (this.offset[this.nr] > 0) {
                this.data = new byte[this.offset[this.nr]];
                dataInputStream.readFully(this.data);
                this.clearCache();
            } else {
                dataInputStream.close();
                throw new IOException("Stream data corrupted!");
            }
            dataInputStream.close();
        } else {
            dataInputStream.close();
            throw new IOException("Stream data corrupted!");
        }
    }

    public void readFromProperties(InputStream inputStream) throws IOException {
        Properties properties;
        properties = new Properties();
        properties.load(inputStream);
        int n2 = 16;
        int n;
        Enumeration enumeration = properties.keys();
        while (enumeration.hasMoreElements()) {
            try {
                n = Integer.parseInt((String)enumeration.nextElement());
                if (!(n <= n2)) {
                    n2 = n;
                }
            }
            catch (NumberFormatException numberFormatException) {
                n = 0;
            }
        }
        this.cache = new String[n2 + 1];
        enumeration = properties.keys();
        while (enumeration.hasMoreElements()) {
            try {
                String string2 = (String)enumeration.nextElement();
                String string = properties.getProperty(string2);
                this.cache[Integer.parseInt((String)string2)] = string;
            }
            catch (NumberFormatException numberFormatException) {
                n = 0;
            }
        }
    }

    public static final void write(OutputStream outputStream, String[] stringArray) throws IOException, UnsupportedEncodingException {
        ByteArrayData.write(outputStream, stringArray, DEFAULT_ENCODING);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static void write(OutputStream outputStream, String[] stringArray, String string) throws IOException, UnsupportedEncodingException {
        if (outputStream == null) {
            return;
        }
        int n = stringArray.length;
        int n2 = 0;
        byte[][] byArrayArray = new byte[n][];
        int[] nArray = new int[n + 1];
        for (int i = 0; i < n; ++i) {
            nArray[i] = n2;
            if (stringArray[i] == null) {
                byArrayArray[i] = "".getBytes();
            } else {
                byArrayArray[i] = stringArray[i].getBytes(string);
            }
            n2 += byArrayArray[i].length;
        }
        nArray[n] = n2;
        DataOutputStream dataOutputStream = null;
        try {
            int n3;
            dataOutputStream = new DataOutputStream(outputStream);
            dataOutputStream.writeInt(n);
            for (n3 = 0; n3 <= n; ++n3) {
                dataOutputStream.writeInt(nArray[n3]);
            }
            for (n3 = 0; n3 < n; ++n3) {
                dataOutputStream.write(byArrayArray[n3]);
            }
        }
        finally {
            if (dataOutputStream != null) {
                dataOutputStream.flush();
            }
        }
    }

    public String getString(int n) throws UnsupportedEncodingException {
        if (n < this.cache.length) {
            if (this.cache[n] == null) {
                this.cache[n] = new String(this.data, this.offset[n], this.offset[n + 1] - this.offset[n], this.charset);
            }
            return this.cache[n];
        }
        return null;
    }

    public String[] getStringArray() throws UnsupportedEncodingException {
        for (int i = 0; i < this.nr; ++i) {
            this.getString(i);
        }
        return this.cache;
    }
}

