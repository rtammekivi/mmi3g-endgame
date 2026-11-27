// 
// Decompiled by Procyon v0.6.0
// 

package java.lang;

public final class Integer extends Number implements Comparable
{
    private static final long serialVersionUID = 1360826667806852920L;
    final int value;
    public static final int MAX_VALUE = 2147483647;
    public static final int MIN_VALUE = -2147483648;
    public static final Class TYPE;
    
    static {
        TYPE = new int[0].getClass().getComponentType();
    }
    
    public Integer(final int value) {
        this.value = value;
    }
    
    public Integer(final String s) throws NumberFormatException {
        this(parseInt(s));
    }
    
    public byte byteValue() {
        return (byte)this.value;
    }
    
    public int compareTo(final Integer n) {
        return (this.value > n.value) ? 1 : ((this.value < n.value) ? -1 : 0);
    }
    
    public int compareTo(final Object o) {
        return this.compareTo((Integer)o);
    }
    
    public static Integer decode(final String s) throws NumberFormatException {
        final int length = s.length();
        int n = 0;
        if (length == 0) {
            throw new NumberFormatException();
        }
        char c = s.charAt(n);
        final boolean b = c == '-';
        if (b) {
            if (length == 1) {
                throw new NumberFormatException(s);
            }
            c = s.charAt(++n);
        }
        int n2 = 10;
        if (c == '0') {
            if (++n == length) {
                return new Integer(0);
            }
            final char char1 = s.charAt(n);
            if (char1 == 'x' || char1 == 'X') {
                if (n == length) {
                    throw new NumberFormatException(s);
                }
                ++n;
                n2 = 16;
            }
            else {
                n2 = 8;
            }
        }
        else if (c == '#') {
            if (n == length) {
                throw new NumberFormatException(s);
            }
            ++n;
            n2 = 16;
        }
        return new Integer(parse(s, n, n2, b));
    }
    
    public double doubleValue() {
        return this.value;
    }
    
    public boolean equals(final Object o) {
        return o == this || (o instanceof Integer && this.value == ((Integer)o).value);
    }
    
    public float floatValue() {
        return (float)this.value;
    }
    
    public static Integer getInteger(final String s) {
        if (s == null || s.length() == 0) {
            return null;
        }
        final String property = System.getProperty(s);
        if (property == null) {
            return null;
        }
        try {
            return decode(property);
        }
        catch (final NumberFormatException ex) {
            return null;
        }
    }
    
    public static Integer getInteger(final String s, final int n) {
        if (s == null || s.length() == 0) {
            return new Integer(n);
        }
        final String property = System.getProperty(s);
        if (property == null) {
            return new Integer(n);
        }
        try {
            return decode(property);
        }
        catch (final NumberFormatException ex) {
            return new Integer(n);
        }
    }
    
    public static Integer getInteger(final String s, final Integer n) {
        if (s == null || s.length() == 0) {
            return n;
        }
        final String property = System.getProperty(s);
        if (property == null) {
            return n;
        }
        try {
            return decode(property);
        }
        catch (final NumberFormatException ex) {
            return n;
        }
    }
    
    public int hashCode() {
        return this.value;
    }
    
    public int intValue() {
        return this.value;
    }
    
    public long longValue() {
        return this.value;
    }
    
    public static int parseInt(final String s) throws NumberFormatException {
        return parseInt(s, 10);
    }
    
    public static int parseInt(final String s, final int n) throws NumberFormatException {
        if (s == null || n < 2 || n > 36) {
            throw new NumberFormatException();
        }
        final int length = s.length();
        int n2 = 0;
        if (length == 0) {
            throw new NumberFormatException(s);
        }
        final boolean b = s.charAt(n2) == '-';
        if (b && ++n2 == length) {
            throw new NumberFormatException(s);
        }
        return parse(s, n2, n, b);
    }
    
    private static int parse(final String s, int i, final int n, final boolean b) throws NumberFormatException {
        final int n2 = Integer.MIN_VALUE / n;
        int n3 = 0;
        final int length = s.length();
        while (i < length) {
            final int digit = Character.digit(s.charAt(i++), n);
            if (digit == -1) {
                throw new NumberFormatException(s);
            }
            if (n2 > n3) {
                throw new NumberFormatException(s);
            }
            final int n4 = n3 * n - digit;
            if (n4 > n3) {
                throw new NumberFormatException(s);
            }
            n3 = n4;
        }
        if (!b) {
            n3 = -n3;
            if (n3 < 0) {
                throw new NumberFormatException(s);
            }
        }
        return n3;
    }
    
    public short shortValue() {
        return (short)this.value;
    }
    
    public static String toBinaryString(int n) {
        int i = 1;
        int j = n;
        if (n < 0) {
            i = 32;
        }
        else {
            while ((j >>>= 1) != 0) {
                ++i;
            }
        }
        final char[] array = new char[i];
        do {
            array[--i] = (char)((n & 0x1) + 48);
            n >>>= 1;
        } while (i > 0);
        return new String(0, array.length, array);
    }
    
    public static String toHexString(int n) {
        int i = 1;
        int j = n;
        if (n < 0) {
            i = 8;
        }
        else {
            while ((j >>>= 4) != 0) {
                ++i;
            }
        }
        final char[] array = new char[i];
        do {
            int n2 = n & 0xF;
            if (n2 > 9) {
                n2 = n2 - 10 + 97;
            }
            else {
                n2 += 48;
            }
            array[--i] = (char)n2;
            n >>>= 4;
        } while (i > 0);
        return new String(0, array.length, array);
    }
    
    public static String toOctalString(int n) {
        int i = 1;
        int j = n;
        if (n < 0) {
            i = 11;
        }
        else {
            while ((j >>>= 3) != 0) {
                ++i;
            }
        }
        final char[] array = new char[i];
        do {
            array[--i] = (char)((n & 0x7) + 48);
            n >>>= 3;
        } while (i > 0);
        return new String(0, array.length, array);
    }
    
    public String toString() {
        return toString(this.value);
    }
    
    public static String toString(final int n) {
        return toString(n, 10);
    }
    
    public static String toString(int i, int n) {
        if (n < 2 || n > 36) {
            n = 10;
        }
        if (i == 0) {
            return "0";
        }
        int n2 = 2;
        int j = i;
        final boolean b = i < 0;
        if (!b) {
            n2 = 1;
            j = -i;
        }
        while ((i /= n) != 0) {
            ++n2;
        }
        final char[] array = new char[n2];
        do {
            int n3 = 0 - j % n;
            if (n3 > 9) {
                n3 = n3 - 10 + 97;
            }
            else {
                n3 += 48;
            }
            array[--n2] = (char)n3;
            j /= n;
        } while (j != 0);
        if (b) {
            array[0] = '-';
        }
        return new String(0, array.length, array);
    }
    
    public static Integer valueOf(final String s) throws NumberFormatException {
        return new Integer(parseInt(s));
    }
    
    public static Integer valueOf(final String s, final int n) throws NumberFormatException {
        return new Integer(parseInt(s, n));
    }
}
