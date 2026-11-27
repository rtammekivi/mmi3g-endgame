/*
 * Decompiled with CFR 0.152.
 */
package java.util;

import com.ibm.oti.util.PriviAction;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.io.OutputStreamWriter;
import java.io.PrintStream;
import java.io.PrintWriter;
import java.security.AccessController;
import java.security.PrivilegedAction;
import java.util.Date;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Iterator;
import java.util.MapEntry;

public class Properties
extends Hashtable {
    private static final long serialVersionUID = 4112578634029874840L;
    protected Properties defaults;
    private static final int NONE = 0;
    private static final int SLASH = 1;
    private static final int UNICODE = 2;
    private static final int CONTINUE = 3;
    private static final int KEY_DONE = 4;
    private static final int IGNORE = 5;
    private static String lineSeparator;

    public Properties() {
    }

    public Properties(Properties properties) {
        this.defaults = properties;
    }

    private void dumpString(StringBuffer stringBuffer, String string, boolean bl) {
        int n = 0;
        if (!bl && n < string.length() && string.charAt((int)n) == ' ') {
            stringBuffer.append((String)"\\ ");
            ++n;
        }
        while (n < string.length()) {
            char c = string.charAt((int)n);
            switch (c) {
                case '\t': {
                    stringBuffer.append((String)"\\t");
                    break;
                }
                case '\n': {
                    stringBuffer.append((String)"\\n");
                    break;
                }
                case '\f': {
                    stringBuffer.append((String)"\\f");
                    break;
                }
                case '\r': {
                    stringBuffer.append((String)"\\r");
                    break;
                }
                default: {
                    if ("\\#!=:".indexOf((int)c) >= 0 || bl && c == ' ') {
                        stringBuffer.append((char)'\\');
                    }
                    if (c >= ' ' && c <= '~') {
                        stringBuffer.append((char)c);
                        break;
                    }
                    String string2 = Integer.toHexString((int)c);
                    stringBuffer.append((String)"\\u");
                    int n2 = 0;
                    while (n2 < 4 - string2.length()) {
                        stringBuffer.append((String)"0");
                        ++n2;
                    }
                    stringBuffer.append((String)string2);
                }
            }
            ++n;
        }
    }

   	public String getProperty(String name) {
   		Object result = get(name);
   		String property = result instanceof String ? (String) result : null;
   		if (property == null && defaults != null) {
   			property = defaults.getProperty(name);
   		}
   		return property;
   	}

    public String getProperty(String string, String string2) {
        String string3;
        Object object = this.get((Object)string);
        String string4 = string3 = object instanceof String ? (String)object : null;
        if (string3 == null && this.defaults != null) {
            string3 = this.defaults.getProperty((String)string);
        }
        if (string3 != null) return string3;
        return string2;
    }

    public void list(PrintStream printStream) {
        if (printStream == null) {
            throw new NullPointerException();
        }
        StringBuffer stringBuffer = new StringBuffer((int)80);
        Enumeration enumeration = this.propertyNames();
        while (enumeration.hasMoreElements()) {
            String string = (String)enumeration.nextElement();
            stringBuffer.append((String)string);
            stringBuffer.append((char)'=');
            String string2 = (String)this.get((Object)string);
            Properties properties = this.defaults;
            while (string2 == null) {
                string2 = (String)properties.get((Object)string);
                properties = properties.defaults;
            }
            if (string2.length() > 40) {
                stringBuffer.append((String)string2.substring((int)0, (int)37));
                stringBuffer.append((String)"...");
            } else {
                stringBuffer.append((String)string2);
            }
            printStream.println((String)stringBuffer.toString());
            stringBuffer.setLength((int)0);
        }
    }

    public void list(PrintWriter printWriter) {
        if (printWriter == null) {
            throw new NullPointerException();
        }
        StringBuffer stringBuffer = new StringBuffer((int)80);
        Enumeration enumeration = this.propertyNames();
        while (enumeration.hasMoreElements()) {
            String string = (String)enumeration.nextElement();
            stringBuffer.append((String)string);
            stringBuffer.append((char)'=');
            String string2 = (String)this.get((Object)string);
            Properties properties = this.defaults;
            while (string2 == null) {
                string2 = (String)properties.get((Object)string);
                properties = properties.defaults;
            }
            if (string2.length() > 40) {
                stringBuffer.append((String)string2.substring((int)0, (int)37));
                stringBuffer.append((String)"...");
            } else {
                stringBuffer.append((String)string2);
            }
            printWriter.println((String)stringBuffer.toString());
            stringBuffer.setLength((int)0);
        }
    }

    public synchronized void load(InputStream inputStream) throws IOException {
        int n = 0;
        int n2 = 0;
        int n3 = 0;
        char[] cArray = new char[40];
        int n4 = 0;
        int n5 = -1;
        boolean bl = true;
        byte[] byArray = new byte[256];
        int n6 = 0;
        int n7 = 0;
        block17: while (true) {
            Object object;
            if (n7 == n6) {
                n6 = inputStream.read((byte[])byArray);
                if (n6 == -1) {
                    if (n5 < 0) return;
                    String string = new String((char[])cArray, (int)0, (int)n4);
                    this.put((Object)string.substring((int)0, (int)n5), (Object)string.substring((int)n5));
                    return;
                }
                n7 = 0;
            }
            int n8 = (int)(byArray[n7++] & 0xFF);
            if (n4 == cArray.length) {
                object = new char[cArray.length << 1];
                System.arraycopy((Object)cArray, (int)0, (Object)object, (int)0, (int)n4);
                cArray = (char[])object;
            }
            if (n == 2) {
                int n9 = Character.digit((char)n8, (int)16);
                if (n9 >= 0) {
                    n2 = (n2 << 4) + n9;
                    if (++n3 < 4) continue;
                }
                n = 0;
                cArray[n4++] = (char)n2;
                if (n8 != 10) continue;
            }
            if (n == 1) {
                n = 0;
                switch (n8) {
                    case 13: {
                        n = 3;
                        continue block17;
                    }
                    case 10: {
                        n = 5;
                        continue block17;
                    }
                    case 98: {
                        n8 = 8;
                        break;
                    }
                    case 102: {
                        n8 = 12;
                        break;
                    }
                    case 110: {
                        n8 = 10;
                        break;
                    }
                    case 114: {
                        n8 = 13;
                        break;
                    }
                    case 116: {
                        n8 = 9;
                        break;
                    }
                    case 117: {
                        n = 2;
                        n3 = 0;
                        n2 = 0;
                        continue block17;
                    }
                }
            } else {
                switch (n8) {
                    case 33: 
                    case 35: {
                        if (!bl) break;
                        do {
                            if (n7 != n6) continue;
                            n6 = inputStream.read((byte[])byArray);
                            if (n6 == -1) {
                                n7 = -1;
                                continue block17;
                            }
                            n7 = 0;
                        } while ((n8 = (int)((char)byArray[n7++])) != 13 && n8 != 10);
                        continue block17;
                    }
                    case 10: {
                        if (n == 3) {
                            n = 5;
                            continue block17;
                        }
                    }
                    case 13: {
                        n = 0;
                        bl = true;
                        if (n4 > 0) {
                            if (n5 == -1) {
                                n5 = n4;
                            }
                            object = (Object)new String((char[])cArray, (int)0, (int)n4);
                            this.put((Object)((String)object).substring((int)0, (int)n5), (Object)((String)object).substring((int)n5));
                        }
                        n5 = -1;
                        n4 = 0;
                        continue block17;
                    }
                    case 92: {
                        if (n == 4) {
                            n5 = n4;
                        }
                        n = 1;
                        continue block17;
                    }
                    case 58: 
                    case 61: {
                        if (n5 != -1) break;
                        n = 0;
                        n5 = n4;
                        continue block17;
                    }
                }
                if (Character.isWhitespace((char)n8)) {
                    if (n == 3) {
                        n = 5;
                    }
                    if (n4 == 0 || n4 == n5 || n == 5) continue;
                    if (n5 == -1) {
                        n = 4;
                        continue;
                    }
                }
                if (n == 5 || n == 3) {
                    n = 0;
                }
            }
            bl = false;
            if (n == 4) {
                n5 = n4;
                n = 0;
            }
            cArray[n4++] = (char)n8;
        }
    }

    public Enumeration propertyNames() {
        if (this.defaults == null) {
            return this.keys();
        }
        Hashtable hashtable = new Hashtable((int)(this.defaults.size() + this.size()));
        Enumeration enumeration = this.defaults.propertyNames();
        while (enumeration.hasMoreElements()) {
            hashtable.put((Object)enumeration.nextElement(), (Object)hashtable);
        }
        enumeration = this.keys();
        while (enumeration.hasMoreElements()) {
            hashtable.put((Object)enumeration.nextElement(), (Object)hashtable);
        }
        return hashtable.keys();
    }

    public void save(OutputStream outputStream, String string) {
        try {
            this.store((OutputStream)outputStream, (String)string);
            return;
        }
        catch (IOException iOException) {}
    }

    public synchronized Object setProperty(String string, String string2) {
        return this.put((Object)string, (Object)string2);
    }

    public synchronized void store(OutputStream outputStream, String string) throws IOException {
        if (lineSeparator == null) {
            lineSeparator = (String)AccessController.doPrivileged((PrivilegedAction)new PriviAction((String)"line.separator"));
        }
        StringBuffer stringBuffer = new StringBuffer((int)200);
        OutputStreamWriter outputStreamWriter = new OutputStreamWriter((OutputStream)outputStream, (String)"ISO8859_1");
        if (string != null) {
            outputStreamWriter.write((String)("#" + string + lineSeparator));
        }
        outputStreamWriter.write((String)("#" + new Date() + lineSeparator));
        Iterator iterator = this.entrySet().iterator();
        while (iterator.hasNext()) {
            MapEntry mapEntry = (MapEntry)iterator.next();
            String string2 = (String)mapEntry.getKey();
            this.dumpString((StringBuffer)stringBuffer, (String)string2, (boolean)true);
            stringBuffer.append((char)'=');
            this.dumpString((StringBuffer)stringBuffer, (String)((String)mapEntry.getValue()), (boolean)false);
            stringBuffer.append((String)lineSeparator);
            outputStreamWriter.write((String)stringBuffer.toString());
            stringBuffer.setLength((int)0);
        }
        outputStreamWriter.flush();
    }
}

