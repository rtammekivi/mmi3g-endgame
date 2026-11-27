// 
// Decompiled by Procyon v0.6.0
// 

package java.math;

import java.io.ObjectInputStream;
import java.io.IOException;
import java.io.ObjectOutputStream;
import java.util.Random;
import java.io.ObjectStreamField;

public class BigInteger extends Number implements Comparable
{
    private static final long serialVersionUID = -8287574255936472291L;
    private long[] data;
    private static final BigInteger NEGATIVE_ONE;
    public static final BigInteger ZERO;
    public static final BigInteger ONE;
    private static final ObjectStreamField[] serialPersistentFields;
    
    static {
        NEGATIVE_ONE = new BigInteger(new long[] { -1L });
        ZERO = valueOf(0L);
        ONE = valueOf(1L);
        serialPersistentFields = new ObjectStreamField[] { new ObjectStreamField("bitCount", Integer.TYPE), new ObjectStreamField("bitLength", Integer.TYPE), new ObjectStreamField("firstNonzeroByteNum", Integer.TYPE), new ObjectStreamField("lowestSetBit", Integer.TYPE), new ObjectStreamField("magnitude", byte[].class), new ObjectStreamField("signum", Integer.TYPE) };
    }
    
    private BigInteger(final long[] data) {
        this.data = data;
    }
    
    public BigInteger(final int n, final Random random) {
        if (n < 0) {
            throw new IllegalArgumentException();
        }
        this.randomData(n, random);
    }
    
    public BigInteger(final int n, final int n2, final Random random) {
        if (n < 2) {
            throw new ArithmeticException();
        }
        do {
            this.randomData(n, random);
            final long[] data = this.data;
            final int n3 = 0;
            data[n3] |= 0x1L;
        } while (!this.isProbablePrime(n2, random));
    }
    
    private void randomData(final int n, final Random random) {
        int n2 = (n + 64) / 64;
        this.data = new long[n2];
        int n3 = n % 64;
        if (n3 == 0) {
            if (n == 0) {
                return;
            }
            --n2;
            n3 = 64;
        }
        for (int i = 0; i < n2; ++i) {
            long nextLong;
            do {
                final long[] data = this.data;
                final int n4 = i;
                nextLong = random.nextLong();
                data[n4] = nextLong;
            } while (nextLong == 0L);
        }
        final int n5 = this.getHighestSetBit() % 64 + 1;
        if (n5 > n3) {
            final long[] data2 = this.data;
            final int n6 = n2 - 1;
            data2[n6] >>>= n5 - n3;
        }
        else if (n5 < n3) {
            final long[] data3 = this.data;
            final int n7 = n2 - 1;
            data3[n7] <<= n3 - n5;
        }
        this.normalize();
    }
    
    private BigInteger normalize() {
        int length;
        for (length = this.data.length; length >= 2 && ((this.data[length - 1] == 0L && this.data[length - 2] >= 0L) || (this.data[length - 1] == -1L && this.data[length - 2] < 0L)); --length) {}
        if (length < this.data.length) {
            System.arraycopy(this.data, 0, this.data = new long[length], 0, length);
        }
        return this;
    }
    
    public BigInteger(final byte[] array) {
        final int length = array.length;
        if (length == 0) {
            throw new NumberFormatException();
        }
        final long n = (array[0] < 0) ? 255L : 0L;
        final int n2 = length / 8 + 1;
        this.data = new long[n2];
        int i = 0;
        int j = length - 1;
        int n3 = 0;
        while (j >= 0) {
            final long[] data = this.data;
            final int n4 = i;
            data[n4] |= ((long)array[j] & 0xFFL) << (n3 << 3);
            n3 = (n3 + 1) % 8;
            if (n3 == 0) {
                ++i;
            }
            --j;
        }
        while (i < n2) {
            final long[] data2 = this.data;
            final int n5 = i;
            data2[n5] |= n << (n3 << 3);
            n3 = (n3 + 1) % 8;
            if (n3 == 0) {
                ++i;
            }
        }
        this.normalize();
    }
    
    public BigInteger(final int n, final byte[] array) {
        this.fromBytes(n, array);
    }
    
    private void fromBytes(final int n, final byte[] array) {
        if (n == 0) {
            int length = array.length;
            while (--length >= 0) {
                if (array[length] != 0) {
                    throw new NumberFormatException();
                }
            }
            this.data = BigInteger.ZERO.data;
        }
        else {
            if (n < -1 || n > 1) {
                throw new NumberFormatException();
            }
            int n2;
            if (array.length == 0) {
                n2 = 1;
            }
            else {
                n2 = (array.length + ((array[0] < 0) ? 1 : 0)) / 8 + 1;
            }
            this.data = new long[n2];
            int n3 = 0;
            int n4 = 0;
            int length2 = array.length;
            while (--length2 >= 0) {
                final long[] data = this.data;
                final int n5 = n3;
                data[n5] |= ((long)array[length2] & 0xFFL) << (n4 << 3);
                n4 = (n4 + 1) % 8;
                if (n4 == 0) {
                    ++n3;
                }
            }
            this.normalize();
            if (n < 0) {
                this.data = com.ibm.oti.util.math.BigInteger.negImpl(this.data);
            }
        }
    }
    
    public byte[] toByteArray() {
        final int length = this.data.length;
        int n = length << 3;
        byte[] array = new byte[n--];
        for (int i = 0; i < length; ++i) {
            long n2 = this.data[i];
            for (int j = 0; j < 8; ++j) {
                array[n--] = (byte)n2;
                n2 >>>= 8;
            }
        }
        int n3;
        int n4;
        for (n3 = 0, n4 = length << 3; n3 <= n4 - 2 && ((array[n3] == 0 && array[n3 + 1] >= 0) || (array[n3] == -1 && array[n3 + 1] < 0)); ++n3) {}
        if (n3 > 0) {
            final byte[] array2 = array;
            array = new byte[n4 - n3];
            System.arraycopy(array2, n3, array, 0, n4 - n3);
        }
        return array;
    }
    
    public boolean isProbablePrime(final int n) {
        return this.isProbablePrime(n, new Random());
    }
    
    private boolean isProbablePrime(final int n, final Random random) {
        if (n < 1) {
            return true;
        }
        final BigInteger abs = this.abs();
        if (abs.data.length == 1) {
            if (abs.data[0] == 1L) {
                return false;
            }
            if (abs.data[0] == 2L) {
                return true;
            }
        }
        if ((abs.data[0] & 0x1L) == 0x0L) {
            return false;
        }
        final int n2 = abs.getHighestSetBit() + 1;
        if (n2 <= 3) {
            return true;
        }
        final BigInteger subtract = abs.subtract(BigInteger.ONE);
        int lowestSetBit = subtract.getLowestSetBit();
        if (lowestSetBit == -1) {
            lowestSetBit = 0;
        }
        final BigInteger shiftRight = subtract.shiftRight(lowestSetBit);
        for (int n3 = n / 2 + 1, i = 0; i < n3; ++i) {
            BigInteger bigInteger;
            do {
                bigInteger = new BigInteger(n2 - 1, random);
            } while (bigInteger.equals(BigInteger.ZERO));
            int n4 = 0;
            BigInteger bigInteger2 = bigInteger.modPow(shiftRight, abs);
            while (true) {
                final boolean equals = bigInteger2.equals(BigInteger.ONE);
                if ((n4 == 0 && equals) || bigInteger2.equals(subtract)) {
                    break;
                }
                if (n4 > 0 && equals) {
                    return false;
                }
                if (++n4 >= lowestSetBit) {
                    return false;
                }
                bigInteger2 = bigInteger2.multiply(bigInteger2).mod(abs);
            }
        }
        return true;
    }
    
    public boolean equals(final Object o) {
        if (!(o instanceof BigInteger)) {
            return false;
        }
        final BigInteger bigInteger = (BigInteger)o;
        if (this.data.length != bigInteger.data.length) {
            return false;
        }
        for (int i = 0; i < this.data.length; ++i) {
            if (this.data[i] != bigInteger.data[i]) {
                return false;
            }
        }
        return true;
    }
    
    public int compareTo(final BigInteger bigInteger) {
        final int length = this.data.length;
        final int length2 = bigInteger.data.length;
        final boolean b = this.data[length - 1] < 0L;
        final boolean b2 = bigInteger.data[length2 - 1] < 0L;
        if (b != b2) {
            return b2 ? 1 : -1;
        }
        if (length != length2) {
            if (!b) {
                return (length > length2) ? 1 : -1;
            }
            return (length > length2) ? -1 : 1;
        }
        else {
            if (this.data[length - 1] != bigInteger.data[length - 1]) {
                return (this.data[length - 1] > bigInteger.data[length - 1]) ? 1 : -1;
            }
            int i = length - 2;
            while (i >= 0) {
                if (this.data[i] != bigInteger.data[i]) {
                    final boolean b3 = this.data[i] < 0L;
                    if (b3 == bigInteger.data[i] < 0L) {
                        return (this.data[i] > bigInteger.data[i]) ? 1 : -1;
                    }
                    return b3 ? 1 : -1;
                }
                else {
                    --i;
                }
            }
            return 0;
        }
    }
    
    public int compareTo(final Object o) {
        if (!(o instanceof BigInteger)) {
            throw new ClassCastException();
        }
        return this.compareTo((BigInteger)o);
    }
    
    public int intValue() {
        return (int)this.data[0];
    }
    
    public long longValue() {
        return this.data[0];
    }
    
    public static BigInteger valueOf(final long n) {
        return new BigInteger(new long[] { n });
    }
    
    public BigInteger add(final BigInteger bigInteger) {
        return new BigInteger(com.ibm.oti.util.math.BigInteger.addImpl(this.data, bigInteger.data));
    }
    
    public BigInteger negate() {
        return new BigInteger(com.ibm.oti.util.math.BigInteger.negImpl(this.data));
    }
    
    public int signum() {
        final long[] data = this.data;
        if (data[data.length - 1] < 0L) {
            return -1;
        }
        final long[] data2 = this.data;
        if (data2[data2.length - 1] == 0L && this.data.length == 1) {
            return 0;
        }
        return 1;
    }
    
    public BigInteger abs() {
        final long[] data = this.data;
        if (data[data.length - 1] < 0L) {
            return this.negate();
        }
        return this;
    }
    
    public BigInteger pow(int i) {
        if (i < 0) {
            throw new ArithmeticException();
        }
        long[] array = this.data;
        long[] array2 = BigInteger.ONE.data;
        while (i != 0) {
            if ((i & 0x1) == 0x1) {
                array2 = com.ibm.oti.util.math.BigInteger.mulImpl(array2, array);
            }
            array = com.ibm.oti.util.math.BigInteger.mulImpl(array, array);
            i >>>= 1;
        }
        return new BigInteger(array2);
    }
    
    public BigInteger modPow(BigInteger negate, final BigInteger bigInteger) {
        if (bigInteger.signum() <= 0) {
            throw new ArithmeticException();
        }
        long[] array = this.data;
        if (negate.signum() < 0) {
            negate = negate.negate();
            array = this.modInverse(bigInteger).data;
        }
        final long[] data = negate.data;
        final long[] data2 = bigInteger.data;
        long[] array2 = BigInteger.ONE.data;
        final int length = data.length;
        if (length == 1 && data[0] == 0L) {
            array2 = com.ibm.oti.util.math.BigInteger.remImpl(array2, data2);
        }
        else {
            for (int i = 0; i < length; ++i) {
                long n = data[i];
                for (int j = 0; j < 64; ++j) {
                    if ((n & 0x1L) == 0x1L) {
                        array2 = com.ibm.oti.util.math.BigInteger.remImpl(com.ibm.oti.util.math.BigInteger.mulImpl(array2, array), data2);
                    }
                    array = com.ibm.oti.util.math.BigInteger.remImpl(com.ibm.oti.util.math.BigInteger.mulImpl(array, array), data2);
                    n >>>= 1;
                }
            }
        }
        if (array2[array2.length - 1] < 0L) {
            return new BigInteger(com.ibm.oti.util.math.BigInteger.addImpl(array2, data2));
        }
        return new BigInteger(array2);
    }
    
    public BigInteger gcd(final BigInteger bigInteger) {
        long[] array = null;
        switch (this.signum()) {
            case 0: {
                return bigInteger.abs();
            }
            case -1: {
                array = com.ibm.oti.util.math.BigInteger.negImpl(this.data);
                break;
            }
            default: {
                array = this.data;
                break;
            }
        }
        long[] array2 = null;
        switch (bigInteger.signum()) {
            case 0: {
                return this.abs();
            }
            case -1: {
                array2 = com.ibm.oti.util.math.BigInteger.negImpl(bigInteger.data);
                break;
            }
            default: {
                array2 = bigInteger.data;
                break;
            }
        }
        while (array.length != 1 || array[0] != 0L) {
            final long[] remImpl = com.ibm.oti.util.math.BigInteger.remImpl(array2, array);
            array2 = array;
            array = remImpl;
        }
        return new BigInteger(array2);
    }
    
    public BigInteger modInverse(final BigInteger bigInteger) {
        if (bigInteger.compareTo(BigInteger.ZERO) > 0) {
            BigInteger bigInteger2 = BigInteger.ONE;
            BigInteger bigInteger3 = BigInteger.ZERO;
            BigInteger one = this;
            BigInteger subtract = bigInteger;
            do {
                final BigInteger divide = one.divide(subtract);
                final BigInteger bigInteger4 = bigInteger2;
                final BigInteger bigInteger5 = divide;
                final BigInteger bigInteger6 = bigInteger3;
                bigInteger2 = bigInteger3;
                bigInteger3 = bigInteger4.subtract(bigInteger5.multiply(bigInteger6));
                final BigInteger bigInteger7 = one;
                final BigInteger bigInteger8 = divide;
                final BigInteger bigInteger9 = subtract;
                one = subtract;
                subtract = bigInteger7.subtract(bigInteger8.multiply(bigInteger9));
            } while (!subtract.equals(BigInteger.ZERO));
            if (one.equals(BigInteger.NEGATIVE_ONE)) {
                bigInteger2 = bigInteger2.negate();
                one = BigInteger.ONE;
            }
            if (one.equals(BigInteger.ONE)) {
                if (bigInteger2.compareTo(BigInteger.ZERO) < 0) {
                    return bigInteger2.add(bigInteger);
                }
                return bigInteger2;
            }
        }
        throw new ArithmeticException();
    }
    
    public int getLowestSetBit() {
        for (int i = 0; i < this.data.length; ++i) {
            if (this.data[i] != 0L) {
                long n = this.data[i];
                int n2 = 0;
                while ((n & 0xFFL) == 0x0L) {
                    ++n2;
                    n >>>= 8;
                }
                int n3 = (int)(n & 0xFFL);
                int n4 = i * 64 + (n2 << 3);
                while ((n3 & 0x1) == 0x0) {
                    ++n4;
                    n3 >>>= 1;
                }
                return n4;
            }
        }
        return -1;
    }
    
    private int getHighestSetBit() {
        for (int i = this.data.length - 1; i >= 0; --i) {
            if (this.data[i] != 0L) {
                long n = this.data[i];
                int n2 = 7;
                while ((n & 0xFF00000000000000L) == 0x0L) {
                    --n2;
                    n <<= 8;
                }
                int n3 = (int)(n >>> 56);
                int n4 = i * 64 + (n2 << 3) + 7;
                while ((n3 & 0x80) == 0x0) {
                    --n4;
                    n3 <<= 1;
                }
                return n4;
            }
        }
        return -1;
    }
    
    private int getHighestUnSetBit() {
        for (int i = this.data.length - 1; i >= 0; --i) {
            if (this.data[i] != -1L) {
                long n = this.data[i];
                int n2 = 7;
                while ((n & 0xFF00000000000000L) == 0xFF00000000000000L) {
                    --n2;
                    n <<= 8;
                }
                int n3 = (int)(n >>> 56);
                int n4 = i * 64 + (n2 << 3) + 7;
                while ((n3 & 0x80) == 0x80) {
                    --n4;
                    n3 <<= 1;
                }
                return n4;
            }
        }
        return -1;
    }
    
    public BigInteger shiftRight(final int n) {
        return new BigInteger(com.ibm.oti.util.math.BigInteger.shlImpl(this.data, -n));
    }
    
    public BigInteger shiftLeft(final int n) {
        return new BigInteger(com.ibm.oti.util.math.BigInteger.shlImpl(this.data, n));
    }
    
    public BigInteger subtract(final BigInteger bigInteger) {
        return new BigInteger(com.ibm.oti.util.math.BigInteger.subImpl(this.data, bigInteger.data));
    }
    
    public BigInteger multiply(final BigInteger bigInteger) {
        return new BigInteger(com.ibm.oti.util.math.BigInteger.mulImpl(this.data, bigInteger.data));
    }
    
    final BigInteger multiplyByTen() {
        return this.shiftLeft(1).add(this.shiftLeft(3));
    }
    
    public BigInteger divide(final BigInteger bigInteger) {
        if (bigInteger.data.length == 1 && bigInteger.data[0] == 0L) {
            throw new ArithmeticException();
        }
        return new BigInteger(com.ibm.oti.util.math.BigInteger.divImpl(this.data, bigInteger.data));
    }
    
    public BigInteger remainder(final BigInteger bigInteger) {
        if (bigInteger.data.length == 1 && bigInteger.data[0] == 0L) {
            throw new ArithmeticException();
        }
        return new BigInteger(com.ibm.oti.util.math.BigInteger.remImpl(this.data, bigInteger.data));
    }
    
    public BigInteger mod(final BigInteger bigInteger) {
        if (bigInteger.signum() <= 0) {
            throw new ArithmeticException();
        }
        final BigInteger bigInteger2 = new BigInteger(com.ibm.oti.util.math.BigInteger.remImpl(this.data, bigInteger.data));
        if (bigInteger2.signum() == -1) {
            final BigInteger bigInteger3 = bigInteger2;
            bigInteger3.data = com.ibm.oti.util.math.BigInteger.addImpl(bigInteger3.data, bigInteger.data);
        }
        return bigInteger2;
    }
    
    public BigInteger[] divideAndRemainder(final BigInteger bigInteger) {
        if (bigInteger.data.length == 1 && bigInteger.data[0] == 0L) {
            throw new ArithmeticException();
        }
        return new BigInteger[] { new BigInteger(com.ibm.oti.util.math.BigInteger.divImpl(this.data, bigInteger.data)), new BigInteger(com.ibm.oti.util.math.BigInteger.remImpl(this.data, bigInteger.data)) };
    }
    
    public BigInteger(final String s) {
        this(s, 10);
    }
    
    public BigInteger(final String s, final int n) {
        final int n2 = s.length() - 1;
        if (n < 2 || n > 36 || n2 < 0) {
            throw new NumberFormatException();
        }
        this.data = BigInteger.ZERO.data;
        final long[] array = { n };
        final long[] array2 = { 0L };
        int i;
        int n3;
        for (n3 = (i = ((s.charAt(0) == 45) ? 1 : 0)); i <= n2; ++i) {
            final int digit = Character.digit(s.charAt(i), n);
            if (digit == -1) {
                throw new NumberFormatException(s);
            }
            this.data = com.ibm.oti.util.math.BigInteger.mulImpl(this.data, array);
            if (digit != 0) {
                array2[0] = digit;
                this.data = com.ibm.oti.util.math.BigInteger.addImpl(this.data, array2);
            }
        }
        this.normalize();
        if (n3 != 0) {
            this.data = com.ibm.oti.util.math.BigInteger.negImpl(this.data);
        }
    }
    
    public String toString() {
        return this.toString(10);
    }
    
    public String toString(int n) {
        if (n < 2 || n > 36) {
            n = 10;
        }
        final BigInteger value = valueOf(n);
        if (this.equals(BigInteger.ZERO)) {
            return "0";
        }
        final boolean b = this.signum() < 0;
        BigInteger negate;
        int n2;
        if (b) {
            negate = this.negate();
            n2 = 2;
        }
        else {
            negate = this;
            n2 = 1;
        }
        BigInteger divide = negate;
        while (!(divide = divide.divide(value)).equals(BigInteger.ZERO)) {
            ++n2;
        }
        int n4;
        final char[] array = new char[n4 = n2];
        do {
            final BigInteger[] divideAndRemainder = negate.divideAndRemainder(value);
            negate = divideAndRemainder[0];
            array[--n4] = Character.forDigit(divideAndRemainder[1].intValue(), n);
        } while (!negate.equals(BigInteger.ZERO));
        if (b) {
            array[0] = '-';
        }
        return new String(array, 0, n2);
    }
    
    public BigInteger max(final BigInteger bigInteger) {
        return (com.ibm.oti.util.math.BigInteger.compImpl(this.data, bigInteger.data) >= 0) ? this : bigInteger;
    }
    
    public BigInteger min(final BigInteger bigInteger) {
        return (com.ibm.oti.util.math.BigInteger.compImpl(this.data, bigInteger.data) <= 0) ? this : bigInteger;
    }
    
    public int hashCode() {
        long n = 0L;
        for (int i = this.data.length - 1; i >= 0; --i) {
            n = n * 31L + this.data[i];
        }
        return (int)(n ^ n >>> 32);
    }
    
    public boolean testBit(final int n) {
        if (n < 0) {
            throw new ArithmeticException();
        }
        final int n2 = n / 64;
        if (n2 >= this.data.length) {
            return this.signum() == -1;
        }
        return (this.data[n2] >> n % 64 & 0x1L) == 0x1L;
    }
    
    public BigInteger setBit(final int n) {
        if (n < 0) {
            throw new ArithmeticException();
        }
        final int n2 = n / 64;
        final int n3 = n % 64;
        int length = this.data.length;
        final int signum = this.signum();
        if (n2 >= this.data.length) {
            if (signum == -1) {
                return this;
            }
            length = n2 + ((n3 == 63) ? 2 : 1);
        }
        else {
            if ((this.data[n2] >> n3 & 0x1L) == 0x1L) {
                return this;
            }
            if (n3 == 63 && n2 == this.data.length - 1 && signum >= 0) {
                ++length;
            }
        }
        final long[] array = new long[length];
        System.arraycopy(this.data, 0, array, 0, this.data.length);
        final long[] array2 = array;
        final int n4 = n2;
        array2[n4] |= 1L << n3;
        return new BigInteger(array).normalize();
    }
    
    public BigInteger clearBit(final int n) {
        if (n < 0) {
            throw new ArithmeticException();
        }
        final int n2 = n / 64;
        final int n3 = n % 64;
        int length = this.data.length;
        final int signum = this.signum();
        if (n2 >= this.data.length) {
            if (signum >= 0) {
                return this;
            }
            length = n2 + ((n3 == 63) ? 2 : 1);
        }
        else {
            if ((this.data[n2] >> n3 & 0x1L) == 0x0L) {
                return this;
            }
            if (n3 == 63 && n2 == this.data.length - 1 && signum < 0) {
                ++length;
            }
        }
        final long[] array = new long[length];
        System.arraycopy(this.data, 0, array, 0, this.data.length);
        final long n4 = (signum < 0) ? -1 : 0;
        for (int i = this.data.length; i < length; ++i) {
            array[i] = n4;
        }
        final long[] array2 = array;
        final int n5 = n2;
        array2[n5] ^= 1L << n3;
        return new BigInteger(array).normalize();
    }
    
    public BigInteger flipBit(final int bit) {
        return this.testBit(bit) ? this.clearBit(bit) : this.setBit(bit);
    }
    
    public BigInteger and(final BigInteger bigInteger) {
        long[] data = this.data;
        long[] data2 = bigInteger.data;
        int length = data.length;
        int length2 = data2.length;
        long[] array;
        if (length == length2) {
            array = new long[length];
            for (int i = 0; i < length; ++i) {
                array[i] = (data[i] & data2[i]);
            }
        }
        else {
            if (length < length2) {
                final long[] array2 = data;
                data = data2;
                data2 = array2;
                final int n = length;
                length = length2;
                length2 = n;
            }
            array = new long[length];
            int j;
            for (j = 0; j < length2; ++j) {
                array[j] = (data[j] & data2[j]);
            }
            if (data2[length2 - 1] < 0L) {
                while (j < length) {
                    array[j] = data[j];
                    ++j;
                }
            }
            else {
                while (j < length) {
                    array[j] = 0L;
                    ++j;
                }
            }
        }
        return new BigInteger(array).normalize();
    }
    
    public BigInteger or(final BigInteger bigInteger) {
        long[] data = this.data;
        long[] data2 = bigInteger.data;
        int length = data.length;
        int length2 = data2.length;
        long[] array;
        if (length == length2) {
            array = new long[length];
            for (int i = 0; i < length; ++i) {
                array[i] = (data[i] | data2[i]);
            }
        }
        else {
            if (length < length2) {
                final long[] array2 = data;
                data = data2;
                data2 = array2;
                final int n = length;
                length = length2;
                length2 = n;
            }
            array = new long[length];
            int j;
            for (j = 0; j < length2; ++j) {
                array[j] = (data[j] | data2[j]);
            }
            if (data2[length2 - 1] < 0L) {
                while (j < length) {
                    array[j] = -1L;
                    ++j;
                }
            }
            else {
                while (j < length) {
                    array[j] = data[j];
                    ++j;
                }
            }
        }
        return new BigInteger(array).normalize();
    }
    
    public BigInteger xor(final BigInteger bigInteger) {
        long[] data = this.data;
        long[] data2 = bigInteger.data;
        int length = data.length;
        int length2 = data2.length;
        long[] array;
        if (length == length2) {
            array = new long[length];
            for (int i = 0; i < length; ++i) {
                array[i] = (data[i] ^ data2[i]);
            }
        }
        else {
            if (length < length2) {
                final long[] array2 = data;
                data = data2;
                data2 = array2;
                final int n = length;
                length = length2;
                length2 = n;
            }
            array = new long[length];
            int j;
            for (j = 0; j < length2; ++j) {
                array[j] = (data[j] ^ data2[j]);
            }
            if (data2[length2 - 1] < 0L) {
                while (j < length) {
                    array[j] = ~data[j];
                    ++j;
                }
            }
            else {
                while (j < length) {
                    array[j] = data[j];
                    ++j;
                }
            }
        }
        return new BigInteger(array).normalize();
    }
    
    public BigInteger not() {
        final int length = this.data.length;
        final long[] array = new long[length];
        for (int i = 0; i < length; ++i) {
            array[i] = ~this.data[i];
        }
        return new BigInteger(array).normalize();
    }
    
    public BigInteger andNot(final BigInteger bigInteger) {
        final long[] data = this.data;
        final long[] data2 = bigInteger.data;
        final int length = data.length;
        final int length2 = data2.length;
        long[] array;
        if (length == length2) {
            array = new long[length];
            for (int i = 0; i < length; ++i) {
                array[i] = (data[i] & ~data2[i]);
            }
        }
        else if (length < length2) {
            array = new long[length2];
            int j;
            for (j = 0; j < length; ++j) {
                array[j] = (~data2[j] & data[j]);
            }
            if (data[length - 1] < 0L) {
                while (j < length2) {
                    array[j] = ~data2[j];
                    ++j;
                }
            }
            else {
                while (j < length2) {
                    array[j] = 0L;
                    ++j;
                }
            }
        }
        else {
            array = new long[length];
            int k;
            for (k = 0; k < length2; ++k) {
                array[k] = (data[k] & ~data2[k]);
            }
            if (data2[length2 - 1] < 0L) {
                while (k < length) {
                    array[k] = 0L;
                    ++k;
                }
            }
            else {
                while (k < length) {
                    array[k] = data[k];
                    ++k;
                }
            }
        }
        return new BigInteger(array).normalize();
    }
    
    public int bitLength() {
        int n;
        if (this.signum() >= 0) {
            n = this.getHighestSetBit();
        }
        else {
            n = this.getHighestUnSetBit();
        }
        return n + 1;
    }
    
    public int bitCount() {
        final int signum = this.signum();
        if (signum == 0) {
            return 0;
        }
        int n = 0;
        long n2;
        int n3;
        if (signum > 0) {
            n2 = 0L;
            n3 = 1;
        }
        else {
            n2 = -1L;
            n3 = 0;
        }
        int length = this.data.length;
        while (--length >= 0) {
            long n4 = this.data[length];
            if (n4 != n2) {
                for (int i = 0; i < 64; ++i) {
                    if ((n4 & 0x1L) == n3) {
                        ++n;
                    }
                    n4 >>>= 1;
                }
            }
        }
        return n;
    }
    
    public double doubleValue() {
        if (this.signum() > 0) {
            final int bitLength = this.bitLength();
            final long n = bitLength - 53 + 1075;
            if (n >= 2047L) {
                return Double.POSITIVE_INFINITY;
            }
            long n2 = n << 52;
            long n3;
            if (bitLength < 53) {
                n3 = this.data[0] << 53 - bitLength;
            }
            else if (bitLength > 53) {
                n3 = this.shiftRight(bitLength - 53).data[0];
                if (this.testBit(bitLength - 54) && (this.getLowestSetBit() != bitLength - 54 || (n3 & 0x1L) == 0x1L)) {
                    ++n3;
                    if ((n3 & 0xFFFFFFFFFFFFFL) == 0x0L) {
                        if (n2 != 9218868437227405312L) {
                            n3 >>= 1;
                            n2 += 4503599627370496L;
                        }
                        else {
                            n3 = 4503599627370495L;
                        }
                    }
                }
            }
            else {
                n3 = this.data[0];
            }
            return Double.longBitsToDouble((n3 & 0xFFFFFFFFFFFFFL) | n2);
        }
        else {
            if (this.signum() < 0) {
                return -this.negate().doubleValue();
            }
            return 0.0;
        }
    }
    
    public float floatValue() {
        return (float)this.doubleValue();
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        final ObjectOutputStream.PutField putFields = objectOutputStream.putFields();
        putFields.put("bitCount", -1);
        putFields.put("bitLength", -1);
        putFields.put("firstNonzeroByteNum", -2);
        putFields.put("lowestSetBit", -2);
        final int signum = this.signum();
        byte[] array;
        if (signum == -1) {
            array = this.negate().toByteArray();
        }
        else {
            array = this.toByteArray();
        }
        if (array[0] == 0) {
            final byte[] array2 = new byte[array.length - 1];
            System.arraycopy(array, 1, array2, 0, array2.length);
            array = array2;
        }
        putFields.put("magnitude", array);
        putFields.put("signum", signum);
        objectOutputStream.writeFields();
    }
    
    private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        final ObjectInputStream.GetField fields = objectInputStream.readFields();
        this.fromBytes(fields.get("signum", 0), (byte[])fields.get("magnitude", null));
    }
}
