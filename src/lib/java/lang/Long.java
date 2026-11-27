// 
// Decompiled by Procyon v0.6.0
// 

package java.lang;

public final class Long extends Number implements Comparable
{
    private static final long serialVersionUID = 4290774380558885855L;
    final long value;
    public static final long MAX_VALUE = 9223372036854775807L;
    public static final long MIN_VALUE = -9223372036854775808L;
    public static final Class TYPE;
    
    static {
        TYPE = new long[0].getClass().getComponentType();
    }
    
    public Long(final long value) {
        this.value = value;
    }
    
    public Long(final String s) throws NumberFormatException {
        this(parseLong(s));
    }
    
    public byte byteValue() {
        return (byte)this.value;
    }
    
    public int compareTo(final Long n) {
        return (this.value > n.value) ? 1 : ((this.value < n.value) ? -1 : 0);
    }
    
    public int compareTo(final Object o) {
        return this.compareTo((Long)o);
    }
    
    public static Long decode(final String s) throws NumberFormatException {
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
                return new Long(0L);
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
        return new Long(parse(s, n, n2, b));
    }
    
    public double doubleValue() {
        return (double)this.value;
    }
    
    public boolean equals(final Object o) {
        return o == this || (o instanceof Long && this.value == ((Long)o).value);
    }
    
    public float floatValue() {
        return (float)this.value;
    }
    
    public static Long getLong(final String s) {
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
    
    public static Long getLong(final String s, final long n) {
        if (s == null || s.length() == 0) {
            return new Long(n);
        }
        final String property = System.getProperty(s);
        if (property == null) {
            return new Long(n);
        }
        try {
            return decode(property);
        }
        catch (final NumberFormatException ex) {
            return new Long(n);
        }
    }
    
    public static Long getLong(final String s, final Long n) {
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
        final long value = this.value;
        return (int)(value ^ value >>> 32);
    }
    
    public int intValue() {
        return (int)this.value;
    }
    
    public long longValue() {
        return this.value;
    }
    
    public static long parseLong(final String s) throws NumberFormatException {
        return parseLong(s, 10);
    }
    
    public static long parseLong(final String s, final int n) throws NumberFormatException {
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
    
   	private static long parse(String string, int offset, int radix,
   			boolean negative) {
   		long max = Long.MIN_VALUE / radix;
   		long result = 0, length = string.length();
   		while (offset < length) {
   			int digit = Character.digit(string.charAt(offset++), radix);
   			if (digit == -1)
   				throw new NumberFormatException(string);
   			if (max > result)
   				throw new NumberFormatException(string);
   			long next = result * radix - digit;
   			if (next > result)
   				throw new NumberFormatException(string);
   			result = next;
   		}
   		if (!negative) {
   			result = -result;
   			if (result < 0)
   				throw new NumberFormatException(string);
   		}
   		return result;
   	}
    
    public short shortValue() {
        return (short)this.value;
    }
    
    public static String toBinaryString(long n) {
        int i = 1;
        long n2 = n;
        if (n < 0L) {
            i = 64;
        }
        else {
            while ((n2 >>= 1) != 0L) {
                ++i;
            }
        }
        final char[] array = new char[i];
        do {
            array[--i] = (char)((n & 0x1L) + 48L);
            n >>= 1;
        } while (i > 0);
        return new String(0, array.length, array);
    }
    
    public static String toHexString(long n) {
        int i = 1;
        long n2 = n;
        if (n < 0L) {
            i = 16;
        }
        else {
            while ((n2 >>= 4) != 0L) {
                ++i;
            }
        }
        final char[] array = new char[i];
        do {
            int n3 = (int)(n & 0xFL);
            if (n3 > 9) {
                n3 = n3 - 10 + 97;
            }
            else {
                n3 += 48;
            }
            array[--i] = (char)n3;
            n >>= 4;
        } while (i > 0);
        return new String(0, array.length, array);
    }
    
    public static String toOctalString(long n) {
        int i = 1;
        long n2 = n;
        if (n < 0L) {
            i = 22;
        }
        else {
            while ((n2 >>>= 3) != 0L) {
                ++i;
            }
        }
        final char[] array = new char[i];
        do {
            array[--i] = (char)((n & 0x7L) + 48L);
            n >>>= 3;
        } while (i > 0);
        return new String(0, array.length, array);
    }
    
    public String toString() {
        return toString(this.value);
    }
    
    public static String toString(final long n) {
        return toString(n, 10);
    }
    
    public static String toString(long n, int n2) {
        if (n2 < 2 || n2 > 36) {
            n2 = 10;
        }
        if (n == 0L) {
            return "0";
        }
        int n3 = 2;
        long n4 = n;
        final boolean b = n < 0L;
        if (!b) {
            n3 = 1;
            n4 = -n;
        }
        while ((n /= n2) != 0L) {
            ++n3;
        }
        final char[] array = new char[n3];
        do {
            int n5 = 0 - (int)(n4 % n2);
            if (n5 > 9) {
                n5 = n5 - 10 + 97;
            }
            else {
                n5 += 48;
            }
            array[--n3] = (char)n5;
            n4 /= n2;
        } while (n4 != 0L);
        if (b) {
            array[0] = '-';
        }
        return new String(0, array.length, array);
    }
    
    public static Long valueOf(final String s) throws NumberFormatException {
        return new Long(parseLong(s));
    }
    
    public static Long valueOf(final String s, final int n) throws NumberFormatException {
        return new Long(parseLong(s, n));
    }
}
