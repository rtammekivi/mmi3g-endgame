// 
// Decompiled by Procyon v0.6.0
// 

package java.lang;

import java.io.IOException;
import java.io.OutputStream;
import java.io.PrintStream;
import java.util.Locale;
import java.io.UnsupportedEncodingException;
import com.ibm.oti.io.CharacterConverter;
import java.util.Comparator;
import java.io.Serializable;

public final class String implements Serializable, Comparable
{
    private static final long serialVersionUID = -6849794470754667710L;
    public static final Comparator CASE_INSENSITIVE_ORDER;
    private static final char[] ascii;
    private final char[] value;
    private final int offset;
    private final int count;
    private int hashCode;
    private static CharacterConverter DefaultConverter;
    private static CharacterConverter lastConverter;
    
    static {
        CASE_INSENSITIVE_ORDER = new CaseInsensitiveComparator();
        ascii = new char[128];
        for (int i = 0; i < String.ascii.length; ++i) {
            String.ascii[i] = (char)i;
        }
    }
    
    public String() {
        this.value = new char[0];
        this.offset = 0;
        this.count = 0;
    }
    
    private String(final String s, final char c) {
        this.offset = 0;
        this.value = new char[s.count + 1];
        this.count = s.count + 1;
        System.arraycopy(s.value, s.offset, this.value, 0, s.count);
        this.value[s.count] = c;
    }
    
    public String(final byte[] array) {
        this(array, 0, array.length);
    }
    
    public String(final byte[] array, final int n, final int n2) {
        if (n >= 0 && n2 >= 0 && n2 <= array.length - n) {
            this.offset = 0;
            this.value = defaultConverter().convert(array, n, n2);
            this.count = this.value.length;
            return;
        }
        throw new StringIndexOutOfBoundsException();
    }
    
    public String(final byte[] array, final int n, final int n2, final String s) throws UnsupportedEncodingException {
        if (s == null) {
            throw new NullPointerException();
        }
        if (n >= 0 && n2 >= 0 && n2 <= array.length - n) {
            this.offset = 0;
            this.value = this.getConverter(s).convert(array, n, n2);
            this.count = this.value.length;
            return;
        }
        throw new StringIndexOutOfBoundsException();
    }
    
    public String(final byte[] array, final String s) throws UnsupportedEncodingException {
        this(array, 0, array.length, s);
    }
    
    public String(final char[] array) {
        this(array, 0, array.length);
    }
    
    public String(final char[] array, final int n, final int count) {
        if (n >= 0 && count >= 0 && count <= array.length - n) {
            this.offset = 0;
            this.value = new char[count];
            this.count = count;
            try {
                System.arraycopy(array, n, this.value, 0, this.count);
                return;
            }
            catch (final IndexOutOfBoundsException ex) {
                throw new StringIndexOutOfBoundsException();
            }
        }
        throw new StringIndexOutOfBoundsException();
    }
    
    String(final int offset, final int count, final char[] value) {
        this.value = value;
        this.offset = offset;
        this.count = count;
    }
    
    public String(final String s) {
        this.value = s.value;
        this.offset = s.offset;
        this.count = s.count;
    }
    
    public String(final StringBuffer sb) {
        this.offset = 0;
        synchronized (sb) {
            this.value = sb.shareValue();
            this.count = sb.length();
        }
    }
    
    private String(String s, String s2) {
        if (s == null) {
            s = "null";
        }
        if (s2 == null) {
            s2 = "null";
        }
        final int count = s.count + s2.count;
        this.value = new char[count];
        this.offset = 0;
        System.arraycopy(s.value, s.offset, this.value, 0, s.count);
        System.arraycopy(s2.value, s2.offset, this.value, s.count, s2.count);
        this.count = count;
    }
    
    private String(String s, String s2, String s3) {
        if (s == null) {
            s = "null";
        }
        if (s2 == null) {
            s2 = "null";
        }
        if (s3 == null) {
            s3 = "null";
        }
        final int count = s.count + s2.count + s3.count;
        this.value = new char[count];
        this.offset = 0;
        System.arraycopy(s.value, s.offset, this.value, 0, s.count);
        System.arraycopy(s2.value, s2.offset, this.value, s.count, s2.count);
        System.arraycopy(s3.value, s3.offset, this.value, s.count + s2.count, s3.count);
        this.count = count;
    }
    
    private String(String s, final int n) {
        if (s == null) {
            s = "null";
        }
        final String value = valueOf(n);
        final int count = s.count + value.count;
        this.value = new char[count];
        this.offset = 0;
        System.arraycopy(s.value, s.offset, this.value, 0, s.count);
        System.arraycopy(value.value, value.offset, this.value, s.count, value.count);
        this.count = count;
    }
    
    public char charAt(final int n) {
        if (n >= 0 && n < this.count) {
            return this.value[this.offset + n];
        }
        throw new StringIndexOutOfBoundsException();
    }
    
    public int compareTo(final Object o) {
        return this.compareTo((String)o);
    }
    
    public int compareTo(final String s) {
        int i = this.offset;
        int offset = s.offset;
        final int n = this.offset + ((this.count < s.count) ? this.count : s.count);
        final char[] value = s.value;
        while (i < n) {
            final int n2 = this.value[i++] - value[offset++];
            if (n2 != 0) {
                return n2;
            }
        }
        return this.count - s.count;
    }
    
    public int compareToIgnoreCase(final String s) {
        int i = this.offset;
        int offset = s.offset;
        final int n = this.offset + ((this.count < s.count) ? this.count : s.count);
        final char[] value = s.value;
        while (i < n) {
            final char c = this.value[i++];
            final char c2 = value[offset++];
            if (c == c2) {
                continue;
            }
            final int n2 = Character.toLowerCase(Character.toUpperCase(c)) - Character.toLowerCase(Character.toUpperCase(c2));
            if (n2 != 0) {
                return n2;
            }
        }
        return this.count - s.count;
    }
    
    public String concat(final String s) {
        if (s.count > 0) {
            final char[] array = new char[this.count + s.count];
            if (this.count > 0) {
                System.arraycopy(this.value, this.offset, array, 0, this.count);
            }
            System.arraycopy(s.value, s.offset, array, this.count, s.count);
            return new String(0, array.length, array);
        }
        return this;
    }
    
    public static String copyValueOf(final char[] array) {
        return new String(array, 0, array.length);
    }
    
    public static String copyValueOf(final char[] array, final int n, final int n2) {
        return new String(array, n, n2);
    }
    
    private static CharacterConverter defaultConverter() {
        if (String.DefaultConverter == null) {
            final String property = System.getProperty("file.encoding");
            if (String.DefaultConverter == null) {
                String.DefaultConverter = CharacterConverter.getDefaultConverter(property).getModeless();
            }
        }
        return String.DefaultConverter;
    }
    
    public boolean endsWith(final String s) {
        return this.regionMatches(this.count - s.count, s, 0, s.count);
    }
    
    public boolean equals(final Object o) {
        if (o == this) {
            return true;
        }
        if (o instanceof String) {
            final String s = (String)o;
            return this.count == s.count && (this.hashCode == s.hashCode || this.hashCode == 0 || s.hashCode == 0) && this.regionMatches(0, s, 0, this.count);
        }
        return false;
    }
    
    public boolean equalsIgnoreCase(final String s) {
        if (s == this) {
            return true;
        }
        if (s == null || this.count != s.count) {
            return false;
        }
        int i = this.offset;
        int offset = s.offset;
        final int n = this.offset + this.count;
        final char[] value = s.value;
        while (i < n) {
            final char c2;
            final char c = c2 = this.value[i++];
            final char c3 = value[offset++];
            if (c2 != c3 && Character.toUpperCase(c) != Character.toUpperCase(c3) && Character.toLowerCase(c) != Character.toLowerCase(c3)) {
                return false;
            }
        }
        return true;
    }
    
    public byte[] getBytes() {
        return defaultConverter().convert(this.value, this.offset, this.count);
    }
    
    public byte[] getBytes(final String s) throws UnsupportedEncodingException {
        return this.getConverter(s).convert(this.value, this.offset, this.count);
    }
    
    private CharacterConverter getConverter(final String s) throws UnsupportedEncodingException {
        CharacterConverter lastConverter = String.lastConverter;
        if (lastConverter == null || !lastConverter.isCalled(s)) {
            final CharacterConverter converter = CharacterConverter.getConverter(s);
            if (converter == null) {
                throw new UnsupportedEncodingException(s);
            }
            lastConverter = (String.lastConverter = converter.getModeless());
        }
        return lastConverter;
    }
    
    public void getChars(final int n, final int n2, final char[] array, final int n3) {
        if (n >= 0 && n <= n2 && n2 <= this.count) {
            System.arraycopy(this.value, n + this.offset, array, n3, n2 - n);
            return;
        }
        throw new StringIndexOutOfBoundsException();
    }
    
    public int hashCode() {
        if (this.hashCode == 0) {
            this.hashCode = this.hashCodeImpl();
        }
        return this.hashCode;
    }
    
    private native int hashCodeImpl();
    
    public int indexOf(final int n) {
        return this.indexOf(n, 0);
    }
    
    public native int indexOf(final int p0, final int p1);
    
    public int indexOf(final String s) {
        return this.indexOf(s, 0);
    }
    
    public int indexOf(final String s, int n) {
        if (n < 0) {
            n = 0;
        }
        final int count = s.count;
        if (count <= 0) {
            return (n < this.count) ? n : this.count;
        }
        if (count + n > this.count) {
            return -1;
        }
        final char[] value = s.value;
        final int offset = s.offset;
        final char c = value[offset];
        final int n2 = offset + count;
        while (true) {
            final int index = this.indexOf(c, n);
            if (index == -1 || count + index > this.count) {
                return -1;
            }
            int n3 = this.offset + index;
            int n4 = offset;
            while (++n4 < n2 && this.value[++n3] == value[n4]) {}
            if (n4 == n2) {
                return index;
            }
            n = index + 1;
        }
    }
    
    public native String intern();
    
    public int lastIndexOf(final int n) {
        return this.lastIndexOf(n, this.count - 1);
    }
    
    public native int lastIndexOf(final int p0, final int p1);
    
    public int lastIndexOf(final String s) {
        return this.lastIndexOf(s, this.count);
    }
    
    public int lastIndexOf(final String s, int n) {
        final int count = s.count;
        if (count > this.count || n < 0) {
            return -1;
        }
        if (count <= 0) {
            return (n < this.count) ? n : this.count;
        }
        if (n > this.count - count) {
            n = this.count - count;
        }
        final char[] value = s.value;
        final int offset = s.offset;
        final char c = value[offset];
        final int n2 = offset + count;
        while (true) {
            final int lastIndex = this.lastIndexOf(c, n);
            if (lastIndex == -1) {
                return -1;
            }
            int n3 = this.offset + lastIndex;
            int n4 = offset;
            while (++n4 < n2 && this.value[++n3] == value[n4]) {}
            if (n4 == n2) {
                return lastIndex;
            }
            n = lastIndex - 1;
        }
    }
    
    public int length() {
        return this.count;
    }
    
    public native boolean regionMatches(final int p0, final String p1, final int p2, final int p3);
    
    public boolean regionMatches(final boolean b, int i, final String s, int n, final int n2) {
        if (!b) {
            return this.regionMatches(i, s, n, n2);
        }
        if (s == null) {
            throw new NullPointerException();
        }
        if (i < 0 || n2 > this.count - i) {
            return false;
        }
        if (n < 0 || n2 > s.count - n) {
            return false;
        }
        i += this.offset;
        n += s.offset;
        final int n3 = i + n2;
        final char[] value = s.value;
        while (i < n3) {
            final char c2;
            final char c = c2 = this.value[i++];
            final char c3 = value[n++];
            if (c2 != c3 && Character.toUpperCase(c) != Character.toUpperCase(c3) && Character.toLowerCase(c) != Character.toLowerCase(c3)) {
                return false;
            }
        }
        return true;
    }
    
    public String replace(final char c, final char c2) {
        int i = this.indexOf(c, 0);
        if (i == -1) {
            return this;
        }
        final char[] array = new char[this.count];
        System.arraycopy(this.value, this.offset, array, 0, this.count);
        do {
            array[i++] = c2;
            i = this.indexOf(c, i);
        } while (i != -1);
        return new String(0, this.count, array);
    }
    
    public boolean startsWith(final String s) {
        return this.startsWith(s, 0);
    }
    
    public boolean startsWith(final String s, final int n) {
        return this.regionMatches(n, s, 0, s.count);
    }
    
    public String substring(final int n) {
        if (n == 0) {
            return this;
        }
        if (n >= 0 && n <= this.count) {
            return new String(this.offset + n, this.count - n, this.value);
        }
        throw new StringIndexOutOfBoundsException(n);
    }
    
    public String substring(final int n, final int n2) {
        if (n == 0 && n2 == this.count) {
            return this;
        }
        if (n >= 0 && n <= n2 && n2 <= this.count) {
            return new String(this.offset + n, n2 - n, this.value);
        }
        throw new StringIndexOutOfBoundsException();
    }
    
    public char[] toCharArray() {
        final char[] array = new char[this.count];
        System.arraycopy(this.value, this.offset, array, 0, this.count);
        return array;
    }
    
    public String toLowerCase() {
        return this.toLowerCase(Locale.getDefault());
    }
    
    public String toLowerCase(final Locale locale) {
        for (int i = this.offset; i < this.offset + this.count; ++i) {
            final char c = this.value[i];
            if (c != Character.toLowerCase(c)) {
                final char[] array = new char[this.count];
                int j = i - this.offset;
                System.arraycopy(this.value, this.offset, array, 0, j);
                if (!"tr".equals(locale.getLanguage())) {
                    while (j < this.count) {
                        array[j++] = Character.toLowerCase(this.value[i++]);
                    }
                }
                else {
                    while (j < this.count) {
                        final char[] array2 = array;
                        final int n = j++;
                        final char c2 = this.value[i++];
                        array2[n] = ((c2 != 'I') ? Character.toLowerCase(c2) : '\u0131');
                    }
                }
                return new String(0, this.count, array);
            }
        }
        return this;
    }
    
    public String toString() {
        return this;
    }
    
    public String toUpperCase() {
        return this.toUpperCase(Locale.getDefault());
    }
    
    public String toUpperCase(final Locale locale) {
        int i = this.indexOf(223, 0);
        if (i == -1) {
            for (int j = this.offset; j < this.offset + this.count; ++j) {
                final char c = this.value[j];
                if (c != Character.toUpperCase(c)) {
                    final char[] array = new char[this.count];
                    int k = j - this.offset;
                    System.arraycopy(this.value, this.offset, array, 0, k);
                    if (!"tr".equals(locale.getLanguage())) {
                        while (k < this.count) {
                            array[k++] = Character.toUpperCase(this.value[j++]);
                        }
                    }
                    else {
                        while (k < this.count) {
                            final char[] array2 = array;
                            final int n = k++;
                            final char c2 = this.value[j++];
                            array2[n] = ((c2 != 'i') ? Character.toUpperCase(c2) : '\u0130');
                        }
                    }
                    return new String(0, this.count, array);
                }
            }
            return this;
        }
        int n2 = this.count + 1;
        while (i != -1) {
            ++n2;
            i = this.indexOf(223, i + 1);
        }
        final char[] array3 = new char[n2];
        int n3 = 0;
        if (!"tr".equals(locale.getLanguage())) {
            for (int l = this.offset; l < this.offset + this.count; ++l) {
                final char c3 = this.value[l];
                if (c3 != '\u00df') {
                    array3[n3++] = Character.toUpperCase(c3);
                }
                else {
                    array3[n3++] = 'S';
                    array3[n3++] = 'S';
                }
            }
        }
        else {
            for (int offset = this.offset; offset < this.offset + this.count; ++offset) {
                final char c4 = this.value[offset];
                if (c4 != '\u00df') {
                    array3[n3++] = ((c4 != 'i') ? Character.toUpperCase(c4) : '\u0130');
                }
                else {
                    array3[n3++] = 'S';
                    array3[n3++] = 'S';
                }
            }
        }
        return new String(0, n2, array3);
    }
    
    public String trim() {
        int i;
        int n2;
        int n;
        for (i = this.offset, n = (n2 = this.offset + this.count - 1); i <= n2; ++i) {
            if (this.value[i] > ' ') {
                break;
            }
        }
        while (n2 >= i && this.value[n2] <= ' ') {
            --n2;
        }
        if (i == this.offset && n2 == n) {
            return this;
        }
        return new String(i, n2 - i + 1, this.value);
    }
    
    public static String valueOf(final char[] array) {
        return new String(array, 0, array.length);
    }
    
    public static String valueOf(final char[] array, final int n, final int n2) {
        return new String(array, n, n2);
    }
    
    public static String valueOf(final char hashCode) {
        String s;
        if (hashCode < '\u0080') {
            s = new String(hashCode, 1, String.ascii);
        }
        else {
            s = new String(0, 1, new char[] { hashCode });
        }
        s.hashCode = hashCode;
        return s;
    }
    
    public static String valueOf(final double n) {
        return Double.toString(n);
    }
    
    public static String valueOf(final float n) {
        return Float.toString(n);
    }
    
    public static String valueOf(final int n) {
        return Integer.toString(n);
    }
    
    public static String valueOf(final long n) {
        return Long.toString(n);
    }
    
    public static String valueOf(final Object o) {
        return (o != null) ? o.toString() : "null";
    }
    
    public static String valueOf(final boolean b) {
        return b ? "true" : "false";
    }
    
    private static int indexOf(final String s, final String s2, final int n, final int n2, final char c) {
        final char[] value = s.value;
        final int offset = s.offset;
        final int count = s.count;
        final char[] value2 = s2.value;
        final int offset2 = s2.offset;
        final int n3 = s2.count - 1;
        final int n4 = offset + count;
        int i = offset + n3;
    Label_0174:
        while (i < n4) {
            if (c == value[i]) {
                for (int j = 0; j < n3; ++j) {
                    if (value2[j + offset2] != value[i + j - n3]) {
                        int n5 = 1;
                        if ((n & 1 << value[i]) == 0x0) {
                            n5 += j;
                        }
                        i += Math.max(n2, n5);
                        continue Label_0174;
                    }
                }
                return i - n3 - offset;
            }
            if ((n & 1 << value[i]) == 0x0) {
                i += n3;
            }
            ++i;
        }
        return -1;
    }
    
    char[] getValue() {
        return this.value;
    }
    
    static class ConsolePrintStream extends PrintStream
    {
        private static CharacterConverter converter;
        
        static {
            String property = System.getProperty("console.encoding");
            if (property == null) {
                property = "ISO8859_1";
            }
            ConsolePrintStream.converter = CharacterConverter.getDefaultConverter(property);
        }
        
        public ConsolePrintStream(final OutputStream outputStream) {
            super(outputStream, true);
        }
        
        public void print(String s) {
            if (s == null) {
                s = "null";
            }
            try {
                this.write(ConsolePrintStream.converter.convert(s.value, s.offset, s.count));
            }
            catch (final IOException ex) {
                this.setError();
            }
        }
    }
    
    private static final class CaseInsensitiveComparator implements Comparator, Serializable
    {
        static final long serialVersionUID = 8575799808933029326L;
        
        CaseInsensitiveComparator() {
        }
        
        public int compare(final Object o, final Object o2) {
            return ((String)o).compareToIgnoreCase((String)o2);
        }
    }
}
