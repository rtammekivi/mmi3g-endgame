// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.j9.bluez.crypto;

public class ASN1
{
    public static final int BIGINT = 1;
    public static final int BOOLEAN = 2;
    public static final int OIDSTR = 3;
    public static final int B8STR = 4;
    public static final int B16STR = 5;
    public static final int UTF8STR = 6;
    private static final int ANYSTR = 7;
    public static final int INTEGER = 8;
    public static final int APPSPEC = 100;
    public int mode;
    public byte[] data;
    public int tag;
    public int beg;
    public int len;
    public Object obj;
    
    public Object decodeObject() {
        if (this.mode == 7) {
            if (this.tag == 30) {
                this.mode = 5;
            }
            else if (this.tag == 12) {
                this.mode = 6;
            }
            else {
                this.mode = 4;
            }
        }
        return decodeObject(this.mode, this.data, this.beg, this.len);
    }
    
    public static Object decodeObject(final int n, final byte[] array, int i, int n2) {
        Object o = null;
        switch (n) {
            case 3: {
                final StringBuffer sb = new StringBuffer(4 * n2);
                if (n2 > 0) {
                    final StringBuffer sb2 = sb;
                    final long n3 = array[i] & 0xFF;
                    sb2.append(n3 / 40L);
                    sb.append('.');
                    sb.append(n3 % 40L);
                    int j = 1;
                    while (j < n2) {
                        long n4 = 0L;
                        byte b;
                        do {
                            final long n5 = n4 << 7;
                            b = array[++i];
                            n4 = (n5 | (long)(b & 0x7F));
                        } while (++j < n2 && b < 0);
                        sb.append('.');
                        sb.append(n4);
                    }
                }
                o = sb.toString();
                break;
            }
            case 2: {
                o = ((array[i] == 0) ? new Boolean(true) : new Boolean(false));
                break;
            }
            case 8: {
                int n6;
                for (n6 = 0, n2 += i; i < n2; n6 = (n6 << 8) + (array[i++] & 0xFF)) {}
                o = new Integer(n6);
                break;
            }
            case 1: {
                final byte[] array2 = new byte[n2];
                System.arraycopy(array, i, array2, 0, n2);
                o = new BigInteger(1, array2);
                break;
            }
            case 6: {
                final StringBuffer sb3 = new StringBuffer(n2);
                n2 += i;
                while (i < n2) {
                    int n7 = array[i];
                    if (n7 >= 224) {
                        n7 = ((n7 & 0xF) << 12 | (array[i + 1] & 0x3F) << 6 | (array[i + 2] & 0x3F));
                        i += 3;
                    }
                    else if (n7 >= 192 && n7 <= 240) {
                        n7 = ((n7 & 0x1F) << 6 | (array[i + 1] & 0x3F));
                        i += 2;
                    }
                    else {
                        ++i;
                    }
                    sb3.append((char)n7);
                }
                o = sb3.toString();
                break;
            }
            case 4:
            case 5: {
                final StringBuffer sb4 = new StringBuffer(n2);
                n2 += i;
                if (n == 4) {
                    while (i < n2) {
                        sb4.append((char)(array[i++] & 0xFF));
                    }
                }
                else {
                    while (i < n2) {
                        sb4.append((char)((array[i] & 0xFF) << 8 | (array[i + 1] & 0xFF)));
                        i += 2;
                    }
                }
                o = sb4.toString();
                break;
            }
        }
        return o;
    }
    
    public int encodeObject(final byte[] array, final int n) {
        return encodeObject(this.mode, this.obj, array, n);
    }
    
    public static int encodeObject(final int n, final Object o, final byte[] array, int n2) {
        switch (n) {
            case 8: {
                int i = ((Integer)o).intValue();
                final int n3 = n2;
                while (i != 0) {
                    if (--n2 >= 0) {
                        array[n2] = (byte)i;
                    }
                    i >>>= 8;
                }
                if ((n2 == n3 || array[n2] < 0) && --n2 >= 0) {
                    array[n2] = 0;
                    break;
                }
                break;
            }
            case 1: {
                final byte[] byteArray = ((BigInteger)o).toByteArray();
                n2 -= byteArray.length;
                if (n2 >= 0) {
                    System.arraycopy(byteArray, 0, array, n2, byteArray.length);
                    break;
                }
                break;
            }
            case 2: {
                if (--n2 >= 0) {
                    array[n2] = (byte)(((Boolean)o).booleanValue() ? -1 : 0);
                    break;
                }
                break;
            }
            case 3: {
                final String s = (String)o;
                int n4 = 1;
                int j = 0;
                int length = s.length();
                while (--length >= 0) {
                    final char char1 = s.charAt(length);
                    if (char1 == '.') {
                        if (n4 != 1) {
                            int n5 = 0;
                            while (j > 0) {
                                if (--n2 >= 0) {
                                    array[n2] = (byte)((j & 0x7F) | n5);
                                }
                                j >>= 7;
                                n5 = 128;
                            }
                            n4 = 1;
                            continue;
                        }
                    }
                    else if (char1 >= '0') {
                        if (char1 <= '9') {
                            j += n4 * (char1 - '0');
                            n4 *= 10;
                            continue;
                        }
                    }
                    throw new CL3Exception(-2147483645);
                }
                final int n6 = n2;
                array[n6] += (byte)(j * 40);
                break;
            }
            case 6: {
                final String s2 = (String)o;
                int length2 = s2.length();
                while (--length2 >= 0) {
                    final int n7 = s2.charAt(length2) & '\uffff';
                    if (n7 <= 127) {
                        if (--n2 < 0) {
                            continue;
                        }
                        array[n2] = (byte)n7;
                    }
                    else if (n7 <= 2047) {
                        n2 -= 2;
                        if (n2 >= 0) {
                            array[n2] = (byte)(0xC0 | n7 >> 6);
                        }
                        array[n2 + 1] = (byte)(0x80 | (n7 & 0x3F));
                    }
                    else {
                        if (n7 > 65535) {
                            continue;
                        }
                        n2 -= 3;
                        if (n2 >= 0) {
                            array[n2] = (byte)(0xE0 | n7 >> 12);
                        }
                        array[n2 + 1] = (byte)(0x80 | (n7 >> 6 & 0x3F));
                        array[n2 + 2] = (byte)(0x80 | (n7 & 0x3F));
                    }
                }
                break;
            }
            case 4:
            case 5: {
                final String s3 = (String)o;
                int length3 = s3.length();
                while (--length3 >= 0) {
                    final char char2 = s3.charAt(length3);
                    if (n == 5 && --n2 >= 0) {
                        array[n2] = (byte)(char2 >> 8);
                    }
                    if (--n2 >= 0) {
                        array[n2] = (byte)char2;
                    }
                }
                break;
            }
        }
        return n2;
    }
    
    public void setData(final byte[] data, final int beg, final int len) {
        this.data = data;
        this.beg = beg;
        this.len = len;
    }
    
    public ASN1(final byte[] array) {
        this(array, 0, array.length);
    }
    
    public ASN1(final byte[] array, final int n, final int n2) {
        this.setData(array, n, n2);
    }
    
    public ASN1(final int mode, final Object obj) {
        this.mode = mode;
        this.obj = obj;
    }
    
    public ASN1(final int mode) {
        this.mode = mode;
    }
    
    public ASN1() {
        this.mode = 0;
    }
    
    public static String toHex(final byte[] array, int i, int n) {
        n = ((n < 0) ? array.length : (n + i));
        final StringBuffer sb = new StringBuffer(n << 1);
        while (i < n) {
            sb.append("0123456789ABCDEF".charAt(array[i] >> 4 & 0xF));
            sb.append("0123456789ABCDEF".charAt(array[i++] & 0xF));
        }
        return sb.toString();
    }
    
    public static byte[] toByteArray(final String s) {
        final byte[] array = new byte[s.length() / 2];
        for (int i = 0; i < array.length; ++i) {
            array[i] = (byte)(hexDigit(s.charAt(2 * i)) << 4 | hexDigit(s.charAt(2 * i + 1)));
        }
        return array;
    }
    
    private static int hexDigit(final int n) {
        if (n >= 48 && n <= 57) {
            return n - 48;
        }
        if (n >= 65 && n <= 70) {
            return n - 55;
        }
        if (n >= 97 && n <= 102) {
            return n - 87;
        }
        return -1;
    }
    
    private static int rdLen(final byte[] array, int n, int length, final int[] array2) throws CL3Exception {
        if (length == 0) {
            length = array.length;
        }
        n += 2;
        if (n <= length) {
            int n2 = array[n - 1] & 0xFF;
            if (n2 == 128) {
                n2 = -n - 1;
            }
            if (n2 > 128) {
                int i = n;
                n += (n2 & 0x7F);
                if (n > length) {
                    throw new CL3Exception(-2147483627);
                }
                for (n2 = 0; i < n; n2 = (n2 << 8 | (array[i++] & 0xFF))) {}
            }
            if (n + n2 <= length) {
                if (array2 != null) {
                    array2[0] = n;
                }
                return n + n2;
            }
        }
        throw new CL3Exception(-2147483627);
    }
    
    public static int cntElements(final byte[] array, int i, final int n) {
        int n2 = 0;
        for (int n3 = i + n; i < n3; i = rdLen(array, i, n3, null), ++n2) {}
        return n2;
    }
    
    private static int format0(final String s, final int n, int i, final byte[] array, int n2, final ASN1[] array2) {
    Label_0896:
        while (i >= n) {
            final int n3 = -1;
            int n4 = -1;
            int n5 = n3;
            int mode = 0;
            final int n6 = 0;
            int n7 = 0;
            int n8 = n6;
            char c = s.charAt(i);
            int n9;
            if (c == ')') {
                n9 = i - 1;
                int j = 0;
                do {
                    final char char1 = s.charAt(i--);
                    if (char1 == ')') {
                        ++j;
                    }
                    else if (char1 == '(') {
                        --j;
                    }
                    if (i <= n) {
                        throw new CL3Exception(-2147483643);
                    }
                } while (j > 0);
                n4 = i + 2;
                c = s.charAt(i);
            }
            else {
                n9 = -1;
            }
            if (c == ']') {
                while (i >= n) {
                    c = s.charAt(i - 1);
                    if (c == '+') {
                        n8 |= 0x1;
                    }
                    else if (c == '&') {
                        n8 |= 0x8;
                    }
                    else if (c == 'b') {
                        mode = 2;
                    }
                    else if (c == 'j') {
                        mode = 8;
                    }
                    else if (c == 'i') {
                        mode = 1;
                    }
                    else if (c == 'o') {
                        mode = 3;
                    }
                    else if (c == 'a') {
                        mode = 4;
                    }
                    else if (c == 'w') {
                        mode = 5;
                    }
                    else {
                        if (c != 'u') {
                            break;
                        }
                        mode = 6;
                    }
                    --i;
                }
                int n10 = 1;
                while (--i >= n) {
                    c = s.charAt(i);
                    if (c < '0' || c > '9') {
                        break;
                    }
                    n5 = n10 * (c - '0');
                    n10 *= 10;
                }
                if (i <= n) {
                    throw new CL3Exception(-2147483643);
                }
                if (c != '[') {
                    throw new CL3Exception(-2147483643);
                }
                c = s.charAt(--i);
            }
            while (true) {
                if (c == '?') {
                    n8 |= 0x4;
                }
                else if (c == '@') {
                    n8 |= 0x2;
                }
                else if (c != ':') {
                    if (c == '*') {
                        if (n5 < 0) {
                            break;
                        }
                        n8 |= 0x10;
                    }
                    else if (c == 'X') {
                        if (n5 < 0) {
                            break;
                        }
                        n7 = ((array2[n5] == null) ? -1 : array2[n5].tag);
                    }
                    else {
                        if (i <= n) {
                            break;
                        }
                        n7 = (hexDigit(c) | hexDigit(s.charAt(--i)) << 4);
                        if (n7 < 0) {
                            break;
                        }
                    }
                    while (--i >= n && s.charAt(i) == ' ') {}
                    if ((n8 & 0x4) != 0x0) {
                        if (n5 < 0 || array2[n5] == null) {
                            continue Label_0896;
                        }
                        if ((((n8 & 0x8) != 0x0) ? array2[n5].obj : array2[n5].data) == null) {
                            continue Label_0896;
                        }
                    }
                    final int n11 = n2;
                    if (n4 >= 0) {
                        n2 = format0(s, n4, n9, array, n2, array2);
                    }
                    else if (n5 >= 0) {
                        final ASN1 asn1 = array2[n5];
                        if ((n8 & 0x8) != 0x0) {
                            if (mode != 0) {
                                asn1.mode = mode;
                            }
                            else if (asn1.mode == 0) {
                                continue Label_0896;
                            }
                            n2 = asn1.encodeObject(array, n2);
                        }
                        else {
                            if (asn1 == null) {
                                continue Label_0896;
                            }
                            if (asn1.data == null) {
                                continue Label_0896;
                            }
                            if ((n8 & 0x1) != 0x0) {
                                asn1.len = rdLen(asn1.data, asn1.beg, 0, null) - asn1.beg;
                            }
                            n2 -= asn1.len;
                            if (n2 >= 0 && (array != asn1.data || n2 != asn1.beg)) {
                                System.arraycopy(asn1.data, asn1.beg, array, n2, asn1.len);
                            }
                        }
                    }
                    else {
                        if (n8 != 0) {
                            continue Label_0896;
                        }
                        if (--n2 >= 0) {
                            array[n2] = (byte)n7;
                            continue Label_0896;
                        }
                        continue Label_0896;
                    }
                    if ((n8 & 0x11) != 0x0) {
                        continue Label_0896;
                    }
                    int k = n11 - n2;
                    if (k >= 128) {
                        int n12;
                        for (n12 = 128; k > 0; k >>= 8, ++n12) {
                            if (--n2 >= 0) {
                                array[n2] = (byte)k;
                            }
                        }
                        k = n12;
                    }
                    if (--n2 >= 0) {
                        array[n2] = (byte)k;
                    }
                    if (--n2 >= 0) {
                        array[n2] = (byte)n7;
                        continue Label_0896;
                    }
                    continue Label_0896;
                }
                if (--i <= n) {
                    break;
                }
                c = s.charAt(i);
            }
            throw new CL3Exception(-2147483643);
        }
        return n2;
    }
    
    public static int format(final String s, final byte[] array, final int n, final ASN1[] array2) {
        return format0(s, 0, s.length() - 1, array, (n < 0) ? array.length : n, array2);
    }
    
    private static int scanIndefinite(final byte[] array, int n, final byte[] array2, final int[] array3, final int n2) {
        int i = 1;
        int rdLen = array3[0];
        while (i > 0) {
            if (rdLen + 2 > n2) {
                throw new CL3Exception(-2147483627);
            }
            if (array2[rdLen] == 0 && array2[rdLen + 1] == 0) {
                --i;
                rdLen += 2;
            }
            else {
                rdLen = rdLen(array2, rdLen, n2, array3);
                if (rdLen < 0) {
                    rdLen = array3[0];
                    ++i;
                }
                else {
                    if (array == null) {
                        continue;
                    }
                    System.arraycopy(array2, array3[0], array, n, rdLen - array3[0]);
                    n += rdLen - array3[0];
                }
            }
        }
        array3[0] = rdLen;
        return (array == null) ? rdLen : n;
    }
    
    private static char getChar(final String s, final int n) {
        return (n >= s.length()) ? '\0' : s.charAt(n);
    }
    
    private static int scan0(final char c, final String s, int n, final byte[] data, int n2, final int n3, final ASN1[] array, final int[] array2) {
    Label_0984:
        while (true) {
            int n4 = 0;
            ASN1 asn1 = null;
            char char1;
            do {
                char1 = getChar(s, n++);
            } while (char1 == ' ');
            if (char1 == '\0' || char1 == ')') {
                if ((char1 ^ c) != 0x0) {
                    break;
                }
                if (n2 != n3) {
                    throw new CL3Exception(-2147483627);
                }
                return n;
            }
            else {
                int tag;
                if (char1 == '*') {
                    tag = -2;
                }
                else if (char1 == 'X') {
                    tag = -1;
                }
                else {
                    tag = (hexDigit(char1) << 4 | hexDigit(getChar(s, n++)));
                    if (tag < 0) {
                        break;
                    }
                }
                char c2;
                while (true) {
                    c2 = getChar(s, n++);
                    if (c2 == '?') {
                        n4 |= 0x4;
                    }
                    else if (c2 == '@') {
                        n4 |= 0x2;
                    }
                    else {
                        if (c2 != ':') {
                            break;
                        }
                        n4 |= 0x20;
                    }
                }
                if (c2 == '[') {
                    int n5 = 0;
                    while ((c2 = getChar(s, n++)) >= '0' && c2 <= '9') {
                        n5 = n5 * 10 + c2 - 48;
                    }
                    asn1 = array[n5];
                    if (asn1 == null) {
                        final int n6 = n5;
                        final ASN1 asn2 = new ASN1();
                        array[n6] = asn2;
                        asn1 = asn2;
                    }
                    array[n5].data = data;
                    while (true) {
                        if (c2 == '&') {
                            n4 |= 0x8;
                        }
                        else if (c2 == '+') {
                            n4 |= 0x1;
                        }
                        else {
                            if (c2 == ']') {
                                c2 = getChar(s, n++);
                                break;
                            }
                            if (c2 == 'b') {
                                asn1.mode = 2;
                            }
                            else if (c2 == 'j') {
                                asn1.mode = 8;
                            }
                            else if (c2 == 'i') {
                                asn1.mode = 1;
                            }
                            else if (c2 == 'o') {
                                asn1.mode = 3;
                            }
                            else if (c2 == 'a') {
                                asn1.mode = 4;
                            }
                            else if (c2 == 'w') {
                                asn1.mode = 5;
                            }
                            else if (c2 == 'u') {
                                asn1.mode = 6;
                            }
                            else {
                                if (c2 != 's') {
                                    break Label_0984;
                                }
                                asn1.mode = 7;
                            }
                        }
                        c2 = getChar(s, n++);
                    }
                }
                if (tag == -2) {
                    if (c2 != c) {
                        break;
                    }
                    if (asn1 != null) {
                        final ASN1 asn3 = asn1;
                        final ASN1 asn4 = asn1;
                        final int beg = n2;
                        asn4.beg = beg;
                        asn3.len = n3 - beg;
                    }
                    return n;
                }
                else {
                    if (c2 != '(') {
                        --n;
                    }
                    if ((n3 != 0 && n2 + 1 > n3) || (tag != -1 && tag != (data[n2] & 0xFF))) {
                        if ((n4 & 0x4) == 0x0) {
                            throw new CL3Exception(-2147483627);
                        }
                        if (asn1 != null) {
                            asn1.data = null;
                            final ASN1 asn5 = asn1;
                            final ASN1 asn6 = asn1;
                            final int tag2 = -1;
                            asn6.beg = tag2;
                            asn6.len = tag2;
                            asn5.tag = tag2;
                        }
                        if (c2 != '(') {
                            continue;
                        }
                        int i = 0;
                        while (i >= 0) {
                            final char char2 = getChar(s, n++);
                            if (char2 == ')') {
                                --i;
                            }
                            else if (char2 == '(') {
                                ++i;
                            }
                            else {
                                if (char2 == '\0') {
                                    break Label_0984;
                                }
                                continue;
                            }
                        }
                    }
                    else {
                        if (tag == -1) {
                            tag = (data[n2] & 0xFF);
                        }
                        if ((n4 & 0x26) == 0x0 && asn1 == null && c2 != '(') {
                            ++n2;
                        }
                        else {
                            final int beg2 = n2;
                            n2 = rdLen(data, n2, n3, array2);
                            if (n2 < 0) {
                                if ((n4 & 0x2) == 0x0) {
                                    throw new CL3Exception(-2147483627);
                                }
                                if (c2 != '(') {
                                    n2 = scanIndefinite(null, 0, data, array2, n3);
                                    if (asn1 == null) {
                                        continue;
                                    }
                                    asn1.tag = tag;
                                    asn1.beg = (((n4 & 0x1) != 0x0) ? beg2 : array2[0]);
                                    asn1.len = n2 - asn1.beg - 2;
                                }
                                else {
                                    final int scanIndefinite = scanIndefinite(data, beg2, data, array2, n3);
                                    if (asn1 != null) {
                                        asn1.tag = tag;
                                        asn1.beg = beg2;
                                        asn1.len = scanIndefinite - beg2;
                                    }
                                    n2 = array2[0];
                                    n = scan0(')', s, n, data, beg2, scanIndefinite, array, array2);
                                }
                            }
                            else {
                                if (n2 > n3) {
                                    throw new CL3Exception(-2147483627);
                                }
                                if (asn1 != null) {
                                    asn1.tag = tag;
                                    if ((n4 & 0x1) != 0x0) {
                                        final ASN1 asn7 = asn1;
                                        final int n7 = n2;
                                        final ASN1 asn8 = asn1;
                                        final int beg3 = beg2;
                                        asn8.beg = beg3;
                                        asn7.len = n7 - beg3;
                                    }
                                    else {
                                        final ASN1 asn9 = asn1;
                                        final int n8 = n2;
                                        final ASN1 asn10 = asn1;
                                        final int beg4 = array2[0];
                                        asn10.beg = beg4;
                                        asn9.len = n8 - beg4;
                                    }
                                    if ((n4 & 0x8) != 0x0 && asn1.mode != 0) {
                                        asn1.obj = asn1.decodeObject();
                                    }
                                }
                                if (c2 != '(') {
                                    continue;
                                }
                                n = scan0(')', s, n, data, array2[0], n2, array, array2);
                            }
                        }
                    }
                }
            }
        }
        throw new CL3Exception(-2147483643);
    }
    
    public static int scan(final String s, final byte[] array, final int n, int rdLen, final ASN1[] array2) {
        if (rdLen < 0) {
            rdLen = rdLen(array, n, 0, null);
        }
        else {
            rdLen += n;
        }
        scan0('\0', s, 0, array, n, rdLen, array2, new int[1]);
        return rdLen;
    }
    
    public int oidCRC() {
        if (this == null) {
            throw null;
        }
        int n = 0;
        for (int i = this.beg; i < i + this.len; n = (n >>> 16) + n * 61 + (this.data[i++] & 0xFF)) {}
        return n;
    }
}
