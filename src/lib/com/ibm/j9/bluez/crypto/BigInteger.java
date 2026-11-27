// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.j9.bluez.crypto;

final class BigInteger
{
    private static BigInteger ZERO;
    private static BigInteger ONE;
    private static int POS;
    private static int NEG;
    private static int MSDMASK;
    private int signNmsd;
    private int[] digits;
    
    static {
        BigInteger.ZERO = new BigInteger(0, new int[0]);
        BigInteger.ONE = valueOf(1);
        BigInteger.POS = 0;
        BigInteger.NEG = Integer.MIN_VALUE;
        BigInteger.MSDMASK = ~BigInteger.NEG;
    }
    
    private BigInteger(final int n, final int[] digits) {
        this.signNmsd = ((n == BigInteger.NEG) ? BigInteger.POS : n);
        this.digits = digits;
    }
    
    private BigInteger(final int n, int n2, final int[] array) {
        while (n2 >= 0 && array[n2] == 0) {
            --n2;
        }
        this.digits = ((n2 < 0) ? BigInteger.ZERO.digits : array);
        this.signNmsd = ((n2 < 0) ? 0 : (n | n2 + 1));
    }
    
    private static int multByDigit(final int[] array, final int[] array2, final int n, final int n2, final int n3) {
        long n4 = n3;
        final long n5 = n2;
        int i;
        long n6;
        for (i = 0; i <= n; array[i++] = (int)(n6 & 0x7FFFFFFFL), n4 = n6 >>> 31) {
            n6 = array2[i] * n5 + n4;
        }
        if (n4 != 0L) {
            array[i++] = (int)n4;
        }
        return i - 1;
    }
    
    BigInteger(final byte[] array) {
        this(0, array);
    }
    
    BigInteger(final int n, final byte[] array) {
        int n2 = 0;
        int length = array.length;
        long n3 = 0L;
        final int n4 = 8 * length;
        if (n4 == 0) {
            this.signNmsd = BigInteger.POS;
            this.digits = BigInteger.ZERO.digits;
            return;
        }
        this.digits = new int[(n4 + 31 - 1) / 31];
        final int n5 = n4 % 31;
        for (int i = (n5 == 0) ? 0 : (31 - n5), j = this.digits.length - 1; j >= 0; this.digits[j--] = ((int)(n3 >>> i - 31) & Integer.MAX_VALUE), i -= 31) {
            while (i < 31) {
                n3 = (n3 << 8 | ((length > 0) ? ((long)array[n2++] & 0xFFL) : 0L));
                i += 8;
                --length;
            }
        }
        final int n6 = (n4 - 1) % 31;
        final int n7 = this.digits[(n4 - 1) / 31] >> n6;
        if (n < 0 || (n == 0 && (n7 & 0x1) != 0x0)) {
            int length2 = this.digits.length;
            final int[] digits = this.digits;
            final int n8 = --length2;
            digits[n8] ^= (2 << n6) - 1;
            while (--length2 >= 0) {
                final int[] digits2 = this.digits;
                final int n9 = length2;
                digits2[n9] ^= Integer.MAX_VALUE;
            }
            this.signNmsd = (BigInteger.POS | this.digits.length);
            final BigInteger add = this.add(BigInteger.ONE);
            this.signNmsd = (BigInteger.NEG | add.signNmsd);
            this.digits = add.digits;
            return;
        }
        int length3 = this.digits.length;
        while (--length3 >= 0 && this.digits[length3] == 0) {}
        this.signNmsd = (BigInteger.POS | length3 + 1);
    }
    
    final int signum() {
        return (this.signNmsd == 0) ? 0 : ((this.signNmsd > 0) ? 1 : -1);
    }
    
    static BigInteger valueOf(final int n) {
        if (n == 0) {
            return BigInteger.ZERO;
        }
        if (n == 1 && BigInteger.ONE != null) {
            return BigInteger.ONE;
        }
        return new BigInteger((n < 0) ? (BigInteger.NEG | 0x1) : 1, new int[] { (n < 0) ? (-n) : n });
    }
    
    private boolean isOne() {
        return (this.signNmsd & BigInteger.MSDMASK) == 0x1 && this.digits[0] == 1 && this.signNmsd >= 0;
    }
    
    final int bitLength() {
        int n = 0;
        int n2 = this.signNmsd & BigInteger.MSDMASK;
        if (n2 != 0) {
            int i = this.digits[--n2];
            n = n2 * 31;
            while (i != 0) {
                if (i >= 256) {
                    i >>>= 8;
                    n += 8;
                }
                else {
                    i >>>= 1;
                    ++n;
                }
            }
        }
        return n;
    }
    
    public boolean equals(final Object o) {
        return o instanceof BigInteger && this.compareTo((BigInteger)o) == 0;
    }
    
    final int compareTo(final BigInteger bigInteger) {
        final int n = (this.signNmsd < 0) ? -1 : 1;
        if (n < 0 ^ bigInteger.signNmsd < 0) {
            return n;
        }
        return n * this.compareDigits(bigInteger);
    }
    
    private int compareDigits(final BigInteger bigInteger) {
        int n = this.signNmsd & BigInteger.MSDMASK;
        int n2 = n - (bigInteger.signNmsd & BigInteger.MSDMASK);
        if (n2 == 0) {
            while (--n >= 0) {
                n2 = this.digits[n] - bigInteger.digits[n];
                if (n2 != 0) {
                    break;
                }
            }
            if (n2 == 0) {
                return 0;
            }
        }
        return (n2 < 0) ? -1 : 1;
    }
    
    final BigInteger add(final BigInteger bigInteger) {
        return ((this.signNmsd ^ bigInteger.signNmsd) < 0) ? ((this.signNmsd < 0) ? subtract(BigInteger.NEG, this, bigInteger) : subtract(BigInteger.POS, this, bigInteger)) : add(this.signNmsd & BigInteger.NEG, this, bigInteger);
    }
    
    private static BigInteger add(final int n, final BigInteger bigInteger, final BigInteger bigInteger2) {
        final int[] digits = bigInteger.digits;
        final int[] digits2 = bigInteger2.digits;
        final int n2 = (bigInteger.signNmsd & BigInteger.MSDMASK) - 1;
        final int n3 = (bigInteger2.signNmsd & BigInteger.MSDMASK) - 1;
        if (n2 < 0) {
            return new BigInteger(n, n3, bigInteger2.digits);
        }
        if (n3 < 0) {
            return new BigInteger(n, n2, bigInteger.digits);
        }
        int n4;
        int[] array;
        int n5;
        if (n2 == n3) {
            n4 = n2;
            array = digits;
            n5 = n2 + 1;
        }
        else if (n2 < n3) {
            n4 = n2;
            array = digits2;
            n5 = n3 + 1;
        }
        else {
            n4 = n3;
            array = digits;
            n5 = n2 + 1;
        }
        final int n6 = n5 - 1;
        final int[] array2 = new int[n5 + 1];
        int n7 = 0;
        int i;
        for (i = 0; i <= n4; ++i) {
            final int n8 = digits[i] + digits2[i] + n7;
            array2[i] = (n8 & Integer.MAX_VALUE);
            n7 = n8 >>> 31;
        }
        while (n7 != 0 && i <= n6) {
            final int n9 = array[i] + n7;
            array2[i] = (n9 & Integer.MAX_VALUE);
            n7 = n9 >>> 31;
            ++i;
        }
        if (i <= n5 && n7 != 0) {
            array2[i++] = n7;
        }
        if (i <= n5 && i <= n6) {
            System.arraycopy(array, i, array2, i, n6 - i + 1);
        }
        return new BigInteger(n, n5, array2);
    }
    
    final BigInteger subtract(final BigInteger bigInteger) {
        return ((this.signNmsd ^ bigInteger.signNmsd) < 0) ? ((this.signNmsd < 0) ? add(BigInteger.NEG, this, bigInteger) : add(BigInteger.POS, this, bigInteger)) : subtract(this.signNmsd & BigInteger.NEG, this, bigInteger);
    }
    
    private static BigInteger subtract(final int n, final BigInteger bigInteger, final BigInteger bigInteger2) {
        int[] digits = bigInteger.digits;
        int[] digits2 = bigInteger2.digits;
        int n2 = (bigInteger.signNmsd & BigInteger.MSDMASK) - 1;
        int n3 = (bigInteger2.signNmsd & BigInteger.MSDMASK) - 1;
        if (n2 < 0) {
            return new BigInteger(BigInteger.NEG ^ n, n3, bigInteger2.digits);
        }
        if (n3 < 0) {
            return new BigInteger(n, n2, bigInteger.digits);
        }
        int n4 = n2 - n3;
        int n5;
        if (n4 == 0) {
            int i = n2;
            while (i >= 0) {
                n4 = digits[i] - digits2[i];
                if (n4 != 0) {
                    if (n4 < 0) {
                        final int[] array = digits2;
                        digits2 = digits;
                        digits = array;
                        n3 = n2;
                        break;
                    }
                    break;
                }
                else {
                    --i;
                }
            }
            if (i < 0) {
                return BigInteger.ZERO;
            }
            n5 = i;
        }
        else {
            if (n4 < 0) {
                final int[] array2 = digits2;
                digits2 = digits;
                digits = array2;
                final int n6 = n3;
                n3 = n2;
                n2 = n6;
            }
            n5 = n2;
        }
        final int n7 = (n3 < n5) ? n3 : n5;
        final int[] array3 = new int[n5 + 1];
        int n8 = 0;
        int j;
        for (j = 0; j <= n7; ++j) {
            final int n9 = digits[j] - digits2[j] - n8;
            array3[j] = (n9 & Integer.MAX_VALUE);
            n8 = n9 >>> 31;
        }
        while (n8 != 0 && j <= n5) {
            final int n10 = digits[j] - n8;
            array3[j] = (n10 & Integer.MAX_VALUE);
            n8 = n10 >>> 31;
            ++j;
        }
        if (j <= n5) {
            System.arraycopy(digits, j, array3, j, n5 - j + 1);
        }
        return new BigInteger((n4 & BigInteger.NEG) ^ n, n5, array3);
    }
    
    final BigInteger shiftRight(final int n) {
        if (n > 0) {
            int n2 = this.signNmsd & BigInteger.MSDMASK;
            if (n2 != 0) {
                int i = n / 31;
                if (i > --n2) {
                    return BigInteger.ZERO;
                }
                final int n3 = n2 - i;
                final int n4 = this.digits[n2];
                final int n5 = n % 31;
                final int[] array = new int[n3 - ((n4 >>> n5 == 0) ? 1 : 0) + 1];
                int n6 = this.digits[i++] >>> n5;
                int n7 = 0;
                while (i <= n2) {
                    final int n8 = this.digits[i];
                    array[n7] = (n6 | (n8 << 31 - n5 & Integer.MAX_VALUE));
                    n6 = n8 >>> n5;
                    ++n7;
                    ++i;
                }
                if (n6 != 0) {
                    array[n7++] = n6;
                }
                return new BigInteger((this.signNmsd & BigInteger.NEG) | n7, array);
            }
        }
        return this;
    }
    
    final BigInteger shiftLeft(final int n) {
        if (n > 0) {
            final int n2 = (this.signNmsd & BigInteger.MSDMASK) - 1;
            if (n2 >= 0) {
                final int n3 = n / 31;
                final int n4 = n % 31;
                final int n5 = 31 - n4;
                final int[] digits = this.digits;
                final int[] array = new int[n2 + n3 + ((digits[n2] >>> n5 != 0) ? 1 : 0) + 1];
                int n6 = 0;
                int i;
                for (i = 0; i <= n2; ++i) {
                    final int n7 = digits[i];
                    array[n3 + i] = ((n7 << n4 & Integer.MAX_VALUE) | n6);
                    n6 = n7 >>> n5;
                }
                if (n6 != 0) {
                    array[n3 + i++] = n6;
                }
                return new BigInteger((this.signNmsd & BigInteger.NEG) | n3 + i, array);
            }
        }
        return this;
    }
    
    final BigInteger multiply(final BigInteger bigInteger) {
        return multiply(this, bigInteger, null);
    }
    
    private static BigInteger multiply(final BigInteger bigInteger, final BigInteger bigInteger2, final BigInteger bigInteger3) {
        int[] digits = bigInteger.digits;
        int[] digits2 = bigInteger2.digits;
        int n = (bigInteger.signNmsd & BigInteger.MSDMASK) - 1;
        if (n >= 0) {
            int n2 = (bigInteger2.signNmsd & BigInteger.MSDMASK) - 1;
            if (n2 >= 0) {
                if (n < n2) {
                    final int n3 = n;
                    n = n2;
                    n2 = n3;
                    final int[] array = digits;
                    digits = digits2;
                    digits2 = array;
                }
                int n4 = n + n2 + 1;
                int[] digits3;
                if (bigInteger3 != null) {
                    digits3 = bigInteger3.digits;
                    if (digits3.length <= n4) {
                        n4 = digits3.length - 1;
                    }
                }
                else {
                    digits3 = new int[n4 + 1];
                }
                long n5 = 0L;
                long n6 = 0L;
                for (int i = 0; i <= n4; digits3[i++] = ((int)n5 & Integer.MAX_VALUE), n5 = (n5 >>> 31) + (n6 << 32), n6 = 0L) {
                    int n7;
                    int j;
                    int n8;
                    if (i <= n2) {
                        n7 = i;
                        j = 0;
                        n8 = i;
                    }
                    else if (i <= n) {
                        n7 = i;
                        j = 0;
                        n8 = n2;
                    }
                    else {
                        n7 = n;
                        j = i - n;
                        n8 = n2;
                    }
                    while (j <= n8) {
                        n5 += digits[n7] * (long)digits2[j];
                        if (n5 < 0L) {
                            ++n6;
                            n5 &= Long.MAX_VALUE;
                        }
                        --n7;
                        ++j;
                    }
                }
                if (bigInteger3 != null) {
                    while (n4 >= 0 && bigInteger3.digits[n4] == 0) {
                        --n4;
                    }
                    bigInteger3.signNmsd = (((bigInteger.signNmsd ^ bigInteger2.signNmsd) & BigInteger.NEG) | n4 + 1);
                    return bigInteger3;
                }
                return new BigInteger((bigInteger.signNmsd ^ bigInteger2.signNmsd) & BigInteger.NEG, n4, digits3);
            }
        }
        if (bigInteger3 != null) {
            bigInteger3.signNmsd = BigInteger.POS;
            return bigInteger3;
        }
        return BigInteger.ZERO;
    }
    
    final BigInteger divide(final BigInteger bigInteger) {
        return (BigInteger)divide(this, bigInteger, 1);
    }
    
    final BigInteger remainder(final BigInteger bigInteger) {
        return (BigInteger)divide(this, bigInteger, 2);
    }
    
    private static Object divide(final BigInteger bigInteger, final BigInteger bigInteger2, final int n) {
        if ((bigInteger2.signNmsd & BigInteger.MSDMASK) == 0x0) {
            throw new ArithmeticException("BigInteger divide by zero");
        }
        BigInteger bigInteger4;
        BigInteger bigInteger3;
        if ((bigInteger.signNmsd & BigInteger.MSDMASK) == 0x0) {
            bigInteger3 = (bigInteger4 = BigInteger.ZERO);
        }
        else {
            final int n2 = bigInteger.signNmsd & BigInteger.NEG;
            final int n3 = (bigInteger2.signNmsd < 0) ? (n2 ^ BigInteger.NEG) : n2;
            final int compareDigits = bigInteger.compareDigits(bigInteger2);
            if (compareDigits == 0) {
                bigInteger4 = ((n3 < 0) ? valueOf(-1) : BigInteger.ONE);
                bigInteger3 = BigInteger.ZERO;
            }
            else if (compareDigits < 0) {
                bigInteger4 = BigInteger.ZERO;
                bigInteger3 = bigInteger;
            }
            else {
                if ((bigInteger2.signNmsd & BigInteger.MSDMASK) != 0x1) {
                    return divBig(bigInteger, bigInteger2, n, n3, n2, false);
                }
                if (bigInteger2.digits[0] != 1) {
                    return (n == 2) ? modSmall(bigInteger, bigInteger2.digits[0], n2) : divSmall(bigInteger, bigInteger2.digits[0], n, n3, n2, false);
                }
                bigInteger4 = new BigInteger(n3, (bigInteger.signNmsd & BigInteger.MSDMASK) - 1, bigInteger.digits);
                bigInteger3 = BigInteger.ZERO;
            }
        }
        return resultDivMod(bigInteger4, bigInteger3, n);
    }
    
    private static Object resultDivMod(final BigInteger bigInteger, final BigInteger bigInteger2, final int n) {
        if (n == 1) {
            return bigInteger;
        }
        if (n == 2) {
            return bigInteger2;
        }
        return new BigInteger[] { bigInteger, bigInteger2 };
    }
    
    private static Object divSmall(final BigInteger bigInteger, final int n, final int n2, final int n3, final int n4, final boolean b) {
        final int[] digits = bigInteger.digits;
        final int n5 = (bigInteger.signNmsd & BigInteger.MSDMASK) - 1;
        final int n6 = n5 + ((digits[n5] / n > 0) ? 0 : -1);
        final int[] array = b ? bigInteger.digits : new int[n6 + 1];
        final int divideByDigit = divideByDigit(array, digits, n5, n);
        BigInteger bigInteger2 = null;
        BigInteger zero = null;
        if ((n2 & 0x1) != 0x0) {
            bigInteger2 = new BigInteger(n3, n6, array);
        }
        if ((n2 & 0x2) != 0x0) {
            if (b) {
                bigInteger.signNmsd = (n4 | ((divideByDigit > 0) ? 1 : 0));
                bigInteger.digits[0] = divideByDigit;
                zero = bigInteger;
            }
            else if (divideByDigit != 0) {
                final int[] array2 = { divideByDigit };
                zero = new BigInteger(n4 | array2.length, array2);
            }
            else {
                zero = BigInteger.ZERO;
            }
        }
        return resultDivMod(bigInteger2, zero, n2);
    }
    
    private static BigInteger modSmall(final BigInteger bigInteger, final int n, final int n2) {
        final int modulusByDigit = modulusByDigit(bigInteger.digits, (bigInteger.signNmsd & BigInteger.MSDMASK) - 1, n);
        if (modulusByDigit == 0) {
            return BigInteger.ZERO;
        }
        final int[] array = { modulusByDigit };
        return new BigInteger(n2 | array.length, array);
    }
    
    private static int[] normalize(final int[] array, final int n, final int n2, final boolean b) {
        final int[] array2 = (b && n + 1 < array.length) ? array : new int[n + 2];
        long n3 = 0L;
        int i;
        for (i = 0; i <= n; ++i) {
            final int[] array3 = array2;
            final int n4 = i;
            final long n5 = n3 | (long)array[i] << n2;
            array3[n4] = ((int)n5 & Integer.MAX_VALUE);
            n3 = n5 >>> 31;
        }
        array2[i] = (int)n3;
        return array2;
    }
    
    private static Object divBig(final BigInteger bigInteger, final BigInteger bigInteger2, final int n, final int n2, final int n3, final boolean b) {
        final int[] digits = bigInteger.digits;
        int[] array = bigInteger2.digits;
        int n4 = (bigInteger.signNmsd & BigInteger.MSDMASK) - 1;
        if (n4 < 0) {
            if (b) {
                bigInteger.signNmsd = BigInteger.POS;
                return null;
            }
            final BigInteger zero = BigInteger.ZERO;
            return resultDivMod(zero, zero, n);
        }
        else {
            final int n5 = (bigInteger2.signNmsd & BigInteger.MSDMASK) - 1;
            if (n5 == 0) {
                return divSmall(bigInteger, array[0], n, n2, n3, b);
            }
            int[] array2 = null;
            int n6 = 0;
            long n7 = array[n5];
            int n8 = n4 - n5;
            final boolean b2 = (n & 0x1) != 0x0;
            while (n7 < 1073741824L) {
                ++n6;
                n7 <<= 1;
            }
            final int[] normalize = normalize(digits, n4, n6, b);
            ++n4;
            if (n6 != 0) {
                array = normalize(array, n5, n6, false);
            }
            final long n9 = array[n5];
            final long n10 = array[n5 - 1];
            int i;
            for (i = n4; i > n5; --i) {
                final long n11 = normalize[i];
                final long n12 = (n11 << 31) + normalize[i - 1];
                long n13 = (n11 == n9) ? 2147483647L : (n12 / n9);
                for (long n14 = (n12 - n13 * n9 << 31) + normalize[i - 2], n15 = n10 * n13; n15 > n14; n15 -= n10, n14 += n9 << 31, --n13) {}
                final int divSub = divSub(normalize, i - n5 - 1, array, n5, n13);
                if (b2 && divSub != 0) {
                    if (array2 == null) {
                        array2 = new int[n8 + 1];
                    }
                    array2[n8] = divSub;
                }
                --n8;
            }
            BigInteger bigInteger3 = null;
            BigInteger bigInteger4 = null;
            if ((n & 0x1) != 0x0) {
                bigInteger3 = ((array2 == null) ? BigInteger.ZERO : new BigInteger(n2 | array2.length, array2));
            }
            if ((n & 0x2) != 0x0) {
                int n16 = i;
                long n17 = 0L;
                while (i >= 0) {
                    final int[] array3 = normalize;
                    final int n18 = i;
                    n17 = (n17 << 31 | (long)normalize[i]);
                    array3[n18] = (int)(n17 >> n6 & 0x7FFFFFFFL);
                    --i;
                }
                while (n16 >= 0 && normalize[n16] == 0) {
                    --n16;
                }
                if (b) {
                    bigInteger.signNmsd = (n3 | n16 + 1);
                    bigInteger.digits = normalize;
                    bigInteger4 = bigInteger;
                }
                else {
                    bigInteger4 = new BigInteger(n3, n16, normalize);
                }
            }
            return resultDivMod(bigInteger3, bigInteger4, n);
        }
    }
    
    private static int divSub(final int[] array, final int n, final int[] array2, final int n2, final long n3) {
        if (n3 == 0L) {
            return 0;
        }
        int n4 = n;
        long n5 = 0L;
        for (int i = 0; i <= n2; ++i) {
            final int n6 = n4;
            final int n7 = array[n6];
            long n8 = n5 + array2[i] * n3;
            if ((array[n6] = n7 - ((int)n8 & Integer.MAX_VALUE)) < 0) {
                final int n9 = n4;
                array[n9] &= Integer.MAX_VALUE;
                n8 += 2147483648L;
            }
            n5 = n8 >>> 31;
            ++n4;
        }
        if (n5 != 0L) {
            final int n10 = n4;
            if ((array[n10] -= (int)n5) < 0) {
                final int n11 = n4;
                array[n11] += (int)2147483648L;
                long n12 = 0L;
                int n13 = n;
                for (int j = 0; j <= n2; ++j) {
                    final int n14 = n13;
                    final long n15 = n12 + (array[n13] + (long)array2[j]);
                    array[n14] = ((int)n15 & Integer.MAX_VALUE);
                    n12 = n15 >>> 31;
                    ++n13;
                }
                if (n12 != 0L) {
                    array[n13] = (array[n13] + (int)n12 & Integer.MAX_VALUE);
                }
                return (int)(n3 - 1L);
            }
        }
        return (int)n3;
    }
    
    private static int divideByDigit(final int[] array, final int[] array2, int i, final int n) {
        long n2 = 0L;
        while (i >= 0) {
            final long n3 = array2[i] + (n2 << 31);
            if (i < array.length) {
                array[i] = (int)(n3 / n);
            }
            n2 = n3 % n;
            --i;
        }
        return (int)n2;
    }
    
    private static int modulusByDigit(final int[] array, int i, final int n) {
        long n2 = 0L;
        while (i >= 0) {
            n2 = (array[i] + (n2 << 31)) % n;
            --i;
        }
        return (int)n2;
    }
    
    final BigInteger modPow(final BigInteger bigInteger, final BigInteger bigInteger2) {
        if (bigInteger.signNmsd < 0) {
            throw new ArithmeticException("Negative exponent");
        }
        if ((this.signNmsd & BigInteger.MSDMASK) == 0x0 || this.isOne() || bigInteger.isOne()) {
            return this;
        }
        if ((bigInteger.signNmsd & BigInteger.MSDMASK) == 0x0) {
            return BigInteger.ONE;
        }
        final int n = this.signNmsd & BigInteger.MSDMASK;
        final int bitLength = bigInteger.bitLength();
        int n4;
        if (bigInteger2 != null) {
            final int n2 = bigInteger2.signNmsd & BigInteger.MSDMASK;
            final long n3 = ((n > n2) ? n : n2) * 2L + n2 + 2L;
            n4 = (int)n3 + 1;
            if (n3 > 2147483647L) {
                throw new ArithmeticException("Overflow in power");
            }
        }
        else {
            final long n5 = (long)n << bitLength;
            n4 = (int)n5 + 1;
            if (bitLength >= 31 || n5 > 2147483647L) {
                throw new ArithmeticException("Overflow in power");
            }
        }
        BigInteger bigInteger3 = new BigInteger(BigInteger.POS | 0x1, new int[n4]);
        BigInteger bigInteger4 = new BigInteger(BigInteger.POS | n4 - 1, new int[n4]);
        BigInteger bigInteger5 = new BigInteger(this.signNmsd, new int[n4]);
        BigInteger bigInteger6 = new BigInteger(BigInteger.POS | n4 - 1, new int[n4]);
        System.arraycopy(this.digits, 0, bigInteger5.digits, 0, n);
        bigInteger3.digits[0] = 1;
        int n6 = 0;
        while (true) {
            if ((bigInteger.digits[n6 / 31] >> n6 % 31 & 0x1) != 0x0) {
                final BigInteger multiply = multiply(bigInteger5, bigInteger3, bigInteger4);
                if (bigInteger2 != null) {
                    divBig(multiply, bigInteger2, 2, BigInteger.POS, multiply.signNmsd & BigInteger.NEG, true);
                    if ((multiply.signNmsd & BigInteger.MSDMASK) == 0x0) {
                        return BigInteger.ZERO;
                    }
                }
                bigInteger4 = bigInteger3;
                bigInteger3 = multiply;
            }
            if (++n6 >= bitLength) {
                return bigInteger3;
            }
            final BigInteger multiply2 = multiply(bigInteger5, bigInteger5, bigInteger6);
            if (bigInteger2 != null && (multiply2.signNmsd & BigInteger.MSDMASK) != 0x0) {
                divBig(multiply2, bigInteger2, 2, BigInteger.POS, multiply2.signNmsd & BigInteger.NEG, true);
            }
            bigInteger6 = bigInteger5;
            bigInteger5 = multiply2;
        }
    }
    
    final BigInteger modInverse(final BigInteger bigInteger) {
        BigInteger add = (BigInteger)extendedEuclid(this, bigInteger, 1);
        if (add.signNmsd < 0) {
            add = bigInteger.add(add);
        }
        return add.remainder(bigInteger);
    }
    
    final BigInteger gcd(final BigInteger bigInteger) {
        return (BigInteger)extendedEuclid(this, bigInteger, 0);
    }
    
    private static Object extendedEuclid(final BigInteger bigInteger, final BigInteger bigInteger2, final int n) {
        BigInteger one = BigInteger.ONE;
        BigInteger bigInteger3 = bigInteger;
        BigInteger zero = BigInteger.ZERO;
        BigInteger subtract2;
        for (BigInteger bigInteger4 = bigInteger2; (bigInteger4.signNmsd & BigInteger.MSDMASK) != 0x0; bigInteger4 = subtract2) {
            final BigInteger divide = bigInteger3.divide(bigInteger4);
            final BigInteger subtract = one.subtract(divide.multiply(zero));
            subtract2 = bigInteger3.subtract(divide.multiply(bigInteger4));
            one = zero;
            bigInteger3 = bigInteger4;
            zero = subtract;
        }
        if (n == 0) {
            return bigInteger3;
        }
        if (n != 1) {
            return new BigInteger[] { one, bigInteger3.subtract(bigInteger.multiply(one)).divide(bigInteger2), bigInteger3 };
        }
        if (!bigInteger3.isOne()) {
            throw new ArithmeticException("Multiplicative inverse does not exist");
        }
        return one;
    }
    
    final byte[] toByteArray() {
        if (this.bitLength() == 0) {
            return new byte[1];
        }
        BigInteger add = this;
        long n = 0L;
        if (this.signNmsd < 0) {
            add = add.add(BigInteger.ONE);
            n = -1L;
        }
        int i = (add.bitLength() + 1 + 8 - 1) / 8;
        int n2 = 0;
        final byte[] array = new byte[i];
        long n3 = 0L;
        final int n4 = add.signNmsd & BigInteger.MSDMASK;
        int n5 = ((i << 3) - 1) / 31;
        int j = (i << 3) - (n5 + 1) * 31;
        while (i > 0) {
            n3 <<= 31;
            if (n5 >= 0 && n5 < n4) {
                n3 |= add.digits[n5];
            }
            --n5;
            for (j += 31; j >= 8; j -= 8, --i) {
                array[n2++] = (byte)(n3 >> j - 8 ^ n);
            }
        }
        return array;
    }
    
    public long longValue() {
        final int n = this.signNmsd & BigInteger.MSDMASK;
        if (n == 0) {
            return 0L;
        }
        long n2 = 0L;
        for (int i = n - 1; i >= 0; --i) {
            n2 = (n2 << 31 | (long)this.digits[i]);
        }
        return (this.signNmsd < 0) ? (-n2) : n2;
    }
    
    public int intValue() {
        return (int)this.longValue();
    }
    
    final int getLowestSetBit() {
        if ((this.signNmsd & BigInteger.MSDMASK) == 0x0) {
            return -1;
        }
        final int n = this.signNmsd & BigInteger.MSDMASK;
        int i = 0;
        int n2 = this.digits[i];
        while (i < n) {
            n2 = this.digits[i];
            if (n2 != 0) {
                break;
            }
            ++i;
        }
        int n3;
        for (n3 = i * 31; (n2 & 0x1) == 0x0; n2 >>= 1, ++n3) {}
        return n3;
    }
}
