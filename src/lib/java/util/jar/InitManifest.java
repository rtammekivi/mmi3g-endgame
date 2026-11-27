// 
// Decompiled by Procyon v0.6.0
// 

package java.util.jar;

import java.io.UTFDataFormatException;
import com.ibm.oti.util.Util;
import java.util.Iterator;
import java.io.IOException;
import com.ibm.oti.util.Msg;
import java.util.List;
import java.util.ArrayList;
import java.security.PrivilegedAction;
import java.security.AccessController;
import com.ibm.oti.util.PriviAction;
import java.util.HashMap;
import java.io.InputStream;
import com.ibm.oti.vm.VM;
import java.util.Map;
import com.ibm.oti.io.CharacterConverter;
import java.io.ByteArrayOutputStream;

class InitManifest
{
    private static final boolean useNative;
    private byte[] inbuf;
    private int inbufCount;
    private int inbufPos;
    private byte[] buffer;
    private char[] charbuf;
    private ByteArrayOutputStream out;
    private String encoding;
    private CharacterConverter converter;
    private Map attributeNames;
    
    static {
        useNative = VM.useNatives();
    }
    
    InitManifest(final InputStream inputStream, final Attributes attributes, final Map map, final Map map2, final String s) throws IOException {
        this.inbuf = new byte[1024];
        this.inbufCount = 0;
        this.inbufPos = 0;
        this.buffer = new byte[5];
        this.charbuf = new char[0];
        this.out = new ByteArrayOutputStream(256);
        this.attributeNames = new HashMap();
        this.encoding = (String)AccessController.doPrivileged(new PriviAction("manifest.read.encoding"));
        if ("".equals(this.encoding)) {
            this.encoding = null;
        }
        final ArrayList list = new ArrayList();
        this.readLines(inputStream, list);
        final Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            this.addAttribute((String)iterator.next(), attributes);
        }
        if (s != null && attributes.getValue(s) == null) {
            throw new IOException(Msg.getString("K0009", s));
        }
        list.clear();
        byte[] nextChunk = null;
        while (true) {
            if (map2 == null) {
                if (!this.readLines(inputStream, list)) {
                    break;
                }
            }
            else {
                nextChunk = this.nextChunk(inputStream, list);
                if (nextChunk == null) {
                    break;
                }
            }
            final Iterator iterator2 = list.iterator();
            final String s2 = (String)iterator2.next();
            if (s2.length() < 7 || !s2.substring(0, 5).toLowerCase().equals("name:")) {
                throw new IOException(Msg.getString("K000a"));
            }
            final String substring = s2.substring(6, s2.length());
            final Attributes attributes2 = new Attributes(12);
            if (map2 != null) {
                map2.put(substring, nextChunk);
            }
            map.put(substring, attributes2);
            while (iterator2.hasNext()) {
                this.addAttribute((String)iterator2.next(), attributes2);
            }
            list.clear();
        }
    }
    
    private void addLine(final int n, final List list) throws IOException {
        if (this.encoding != null) {
            list.add(new String(this.buffer, 0, n, this.encoding));
        }
        else {
            if (this.converter == null) {
                try {
                    if (InitManifest.useNative) {
                        list.add(Util.convertFromUTF8(this.buffer, 0, n));
                    }
                    else {
                        if (this.charbuf.length < n) {
                            this.charbuf = new char[n];
                        }
                        list.add(Util.convertUTF8WithBuf(this.buffer, this.charbuf, 0, n));
                    }
                }
                catch (final UTFDataFormatException ex) {
                    this.converter = new CharacterConverter();
                }
            }
            if (this.converter != null) {
                if (this.charbuf.length < n) {
                    this.charbuf = new char[n];
                }
                this.converter.convert(this.buffer, 0, this.charbuf, 0, n);
                list.add(new String(this.charbuf, 0, n));
            }
        }
    }
    
    private byte[] nextChunk(final InputStream inputStream, final List list) throws IOException {
        if (this.inbufCount == -1) {
            return null;
        }
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        this.out.reset();
        while (true) {
            if (this.inbufPos == this.inbufCount) {
                if ((this.inbufCount = inputStream.read(this.inbuf)) == -1) {
                    if (this.out.size() == 0) {
                        return null;
                    }
                    if (n2 != 0) {
                        this.addLine(n, list);
                    }
                    return this.out.toByteArray();
                }
                else {
                    this.inbufPos = 0;
                }
            }
            byte b = this.inbuf[this.inbufPos++];
            if (n3 != 0) {
                if (b != 10) {
                    --this.inbufPos;
                    b = 13;
                }
                else {
                    if (this.out.size() == 0) {
                        continue;
                    }
                    this.out.write(13);
                }
                n3 = 0;
            }
            else if (b == 13) {
                n3 = 1;
                continue;
            }
            if (n2 != 0) {
                if (b == 32) {
                    this.out.write(b);
                    n2 = 0;
                    continue;
                }
                this.addLine(n, list);
                if (b == 10) {
                    this.out.write(b);
                    return this.out.toByteArray();
                }
                n = 0;
            }
            else if (b == 10) {
                if (this.out.size() == 0) {
                    continue;
                }
                this.out.write(b);
                n2 = 1;
                continue;
            }
            n2 = 0;
            this.out.write(b);
            if (n == this.buffer.length) {
                final byte[] buffer = new byte[this.buffer.length << 1];
                System.arraycopy(this.buffer, 0, buffer, 0, this.buffer.length);
                this.buffer = buffer;
            }
            this.buffer[n++] = b;
        }
    }
    
    private boolean readLines(final InputStream inputStream, final List list) throws IOException {
        if (this.inbufCount == -1) {
            return false;
        }
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        while (true) {
            if (this.inbufPos == this.inbufCount) {
                if ((this.inbufCount = inputStream.read(this.inbuf)) == -1) {
                    if (n2 != 0) {
                        this.addLine(n, list);
                    }
                    return list.size() != 0;
                }
                this.inbufPos = 0;
            }
            byte b = this.inbuf[this.inbufPos++];
            if (n3 != 0) {
                if (b != 10) {
                    --this.inbufPos;
                    b = 13;
                }
                n3 = 0;
            }
            else if (b == 13) {
                n3 = 1;
                continue;
            }
            if (n2 != 0) {
                if (b == 32) {
                    n2 = 0;
                    continue;
                }
                this.addLine(n, list);
                if (b == 10) {
                    return true;
                }
                n = 0;
            }
            else if (b == 10) {
                if (n == 0 && list.size() == 0) {
                    continue;
                }
                n2 = 1;
                continue;
            }
            n2 = 0;
            if (n == this.buffer.length) {
                final byte[] buffer = new byte[this.buffer.length << 1];
                System.arraycopy(this.buffer, 0, buffer, 0, this.buffer.length);
                this.buffer = buffer;
            }
            this.buffer[n++] = b;
        }
    }
    
    private void addAttribute(final String s, final Attributes attributes) throws IOException {
        final int index = s.indexOf(58);
        if (index < 1) {
            throw new IOException(Msg.getString("K000b", s));
        }
        final String substring = s.substring(0, index);
        Attributes.Name name = (Attributes.Name)this.attributeNames.get(substring);
        if (name == null) {
            try {
                name = new Attributes.Name(substring);
            }
            catch (final IllegalArgumentException ex) {
                throw new IOException(ex.toString());
            }
            this.attributeNames.put(substring, name);
        }
        if (index + 1 >= s.length() || s.charAt(index + 1) != ' ') {
            throw new IOException(Msg.getString("K000b", s));
        }
        attributes.put(name, s.substring(index + 2, s.length()));
    }
}
