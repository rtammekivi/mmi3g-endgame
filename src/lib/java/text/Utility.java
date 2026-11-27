// 
// Decompiled by Procyon v0.6.0
// 

package java.text;

import com.ibm.oti.util.Msg;

final class Utility
{
    static final char ESCAPE = '\ua5a5';
    static final byte ESCAPE_BYTE = -91;
    static final char[] HEX_DIGIT;
    
    static {
        HEX_DIGIT = new char[] { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F' };
    }
    
    static final boolean arrayEquals(final Object[] array, final Object o) {
        if (array == null) {
            return o == null;
        }
        if (!(o instanceof Object[])) {
            return false;
        }
        final Object[] array2 = (Object[])o;
        return array.length == array2.length && arrayRegionMatches(array, 0, array2, 0, array.length);
    }
    
    static final boolean arrayEquals(final int[] array, final Object o) {
        if (array == null) {
            return o == null;
        }
        if (!(o instanceof int[])) {
            return false;
        }
        final int[] array2 = (int[])o;
        return array.length == array2.length && arrayRegionMatches(array, 0, array2, 0, array.length);
    }
    
    static final boolean arrayEquals(final double[] array, final Object o) {
        if (array == null) {
            return o == null;
        }
        if (!(o instanceof double[])) {
            return false;
        }
        final double[] array2 = (double[])o;
        return array.length == array2.length && arrayRegionMatches(array, 0, array2, 0, array.length);
    }
    
    static final boolean arrayEquals(final Object o, final Object o2) {
        if (o == null) {
            return o2 == null;
        }
        if (o instanceof Object[]) {
            return arrayEquals((Object[])o, o2);
        }
        if (o instanceof int[]) {
            return arrayEquals((int[])o, o2);
        }
        if (o instanceof double[]) {
            return arrayEquals((int[])o, o2);
        }
        return o.equals(o2);
    }
    
    static final boolean arrayRegionMatches(final Object[] array, final int n, final Object[] array2, final int n2, final int n3) {
        final int n4 = n + n3;
        final int n5 = n2 - n;
        for (int i = n; i < n4; ++i) {
            if (!arrayEquals(array[i], array2[i + n5])) {
                return false;
            }
        }
        return true;
    }
    
    static final boolean arrayRegionMatches(final int[] array, final int n, final int[] array2, final int n2, final int n3) {
        final int n4 = n + n3;
        final int n5 = n2 - n;
        for (int i = n; i < n4; ++i) {
            if (array[i] != array2[i + n5]) {
                return false;
            }
        }
        return true;
    }
    
    static final boolean arrayRegionMatches(final double[] array, final int n, final double[] array2, final int n2, final int n3) {
        final int n4 = n + n3;
        final int n5 = n2 - n;
        for (int i = n; i < n4; ++i) {
            if (array[i] != array2[i + n5]) {
                return false;
            }
        }
        return true;
    }
    
    static final boolean objectEquals(final Object o, final Object o2) {
        if (o == null) {
            return o2 == null;
        }
        return o.equals(o2);
    }
    
    static final String arrayToRLEString(final short[] array) {
        final StringBuffer sb = new StringBuffer();
        sb.append((char)(array.length >> 16));
        sb.append((char)array.length);
        short n = array[0];
        int n2 = 1;
        for (int i = 1; i < array.length; ++i) {
            final short n3 = array[i];
            if (n3 == n && n2 < 65535) {
                ++n2;
            }
            else {
                encodeRun(sb, n, n2);
                n = n3;
                n2 = 1;
            }
        }
        encodeRun(sb, n, n2);
        return sb.toString();
    }
    
    static final String arrayToRLEString(final byte[] array) {
        final StringBuffer sb = new StringBuffer();
        sb.append((char)(array.length >> 16));
        sb.append((char)array.length);
        byte b = array[0];
        int n = 1;
        final byte[] array2 = new byte[2];
        for (int i = 1; i < array.length; ++i) {
            final byte b2 = array[i];
            if (b2 == b && n < 255) {
                ++n;
            }
            else {
                encodeRun(sb, b, n, array2);
                b = b2;
                n = 1;
            }
        }
        encodeRun(sb, b, n, array2);
        if (array2[0] != 0) {
            appendEncodedByte(sb, (byte)0, array2);
        }
        return sb.toString();
    }
    
    private static final void encodeRun(final StringBuffer sb, final short n, int n2) {
        if (n2 < 4) {
            for (int i = 0; i < n2; ++i) {
                if (n == 42405) {
                    sb.append('\ua5a5');
                }
                sb.append((char)n);
            }
        }
        else {
            if (n2 == 42405) {
                if (n == 42405) {
                    sb.append('\ua5a5');
                }
                sb.append((char)n);
                --n2;
            }
            sb.append('\ua5a5');
            sb.append((char)n2);
            sb.append((char)n);
        }
    }
    
    private static final void encodeRun(final StringBuffer sb, final byte b, int n, final byte[] array) {
        if (n < 4) {
            for (int i = 0; i < n; ++i) {
                if (b == -91) {
                    appendEncodedByte(sb, (byte)(-91), array);
                }
                appendEncodedByte(sb, b, array);
            }
        }
        else {
            if (n == -91) {
                if (b == -91) {
                    appendEncodedByte(sb, (byte)(-91), array);
                }
                appendEncodedByte(sb, b, array);
                --n;
            }
            appendEncodedByte(sb, (byte)(-91), array);
            appendEncodedByte(sb, (byte)n, array);
            appendEncodedByte(sb, b, array);
        }
    }
    
    private static final void appendEncodedByte(final StringBuffer sb, final byte b, final byte[] array) {
        if (array[0] != 0) {
            sb.append((char)(array[1] << 8 | (b & 0xFF)));
            array[0] = 0;
        }
        else {
            array[0] = 1;
            array[1] = b;
        }
    }
    
    static final short[] RLEStringToShortArray(final String s) {
        final int n = s.charAt(0) << 16 | s.charAt(1);
        final short[] array = new short[n];
        int n2 = 0;
        for (int i = 2; i < s.length(); ++i) {
            final char char1 = s.charAt(i);
            if (char1 == '\ua5a5') {
                final char char2 = s.charAt(++i);
                if (char2 == '\ua5a5') {
                    array[n2++] = (short)char2;
                }
                else {
                    final char c = char2;
                    final short n3 = (short)s.charAt(++i);
                    for (char c2 = '\0'; c2 < c; ++c2) {
                        array[n2++] = n3;
                    }
                }
            }
            else {
                array[n2++] = (short)char1;
            }
        }
        if (n2 != n) {
            throw new InternalError(Msg.getString("K0ab0"));
        }
        return array;
    }
    
    static final byte[] RLEStringToByteArray(final String s) {
        final int n = s.charAt(0) << 16 | s.charAt(1);
        final byte[] array = new byte[n];
        int n2 = 1;
        int char1 = 0;
        int n3 = 0;
        int n4 = 0;
        int n5 = 2;
        int i = 0;
        while (i < n) {
            byte b;
            if (n2 != 0) {
                char1 = s.charAt(n5++);
                b = (byte)(char1 >> 8);
                n2 = 0;
            }
            else {
                b = (byte)(char1 & 0xFF);
                n2 = 1;
            }
            switch (n3) {
                case 0: {
                    if (b == -91) {
                        n3 = 1;
                        continue;
                    }
                    array[i++] = b;
                    continue;
                }
                case 1: {
                    if (b == -91) {
                        array[i++] = -91;
                        n3 = 0;
                        continue;
                    }
                    final byte b2 = b;
                    n4 = b;
                    if (b2 < 0) {
                        n4 += 256;
                    }
                    n3 = 2;
                    continue;
                }
                case 2: {
                    for (int j = 0; j < n4; ++j) {
                        array[i++] = b;
                    }
                    n3 = 0;
                }
                default: {
                    continue;
                }
            }
        }
        if (n3 != 0) {
            throw new InternalError(Msg.getString("K0ab1"));
        }
        if (n5 != s.length()) {
            throw new InternalError(Msg.getString("K0ab2"));
        }
        return array;
    }
    
    static final String formatForSource(final String s) {
        final StringBuffer sb = new StringBuffer();
        int i = 0;
        while (i < s.length()) {
            if (i > 0) {
                sb.append("+\n");
            }
            sb.append("        \"");
            int n = 11;
            while (i < s.length() && n < 80) {
                final char char1 = s.charAt(i++);
                if (char1 < ' ' || char1 == '\"') {
                    sb.append('\\');
                    sb.append(Utility.HEX_DIGIT[(char1 & '\u01c0') >> 6]);
                    sb.append(Utility.HEX_DIGIT[(char1 & '8') >> 3]);
                    sb.append(Utility.HEX_DIGIT[char1 & '\u0007']);
                    n += 4;
                }
                else if (char1 <= '~') {
                    sb.append(char1);
                    ++n;
                }
                else {
                    sb.append("\\u");
                    sb.append(Utility.HEX_DIGIT[(char1 & '\uf000') >> 12]);
                    sb.append(Utility.HEX_DIGIT[(char1 & '\u0f00') >> 8]);
                    sb.append(Utility.HEX_DIGIT[(char1 & '\u00f0') >> 4]);
                    sb.append(Utility.HEX_DIGIT[char1 & '\u000f']);
                    n += 6;
                }
            }
            sb.append('\"');
        }
        return sb.toString();
    }
}
