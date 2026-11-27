// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.j9.bluez.crypto;

import java.util.Random;

public class CL3
{
    public static final int ENCRYPT = 0;
    public static final int DECRYPT = 1;
    public static final int ALGID = 7;
    public static final int PKCS1 = 1;
    public static final int PKCS8 = 2;
    public static final int SPKI = 3;
    public static final int SPKAC = 4;
    public static final int PKCS10 = 5;
    public static final int X509CERT = 6;
    public static final int TLS = 8;
    public static final int MD2 = 1;
    public static final int MD5 = 2;
    public static final int SHA = 3;
    public static final int SHA256 = 4;
    public static final int SHA384 = 5;
    public static final int SHA512 = 6;
    public static final int MD5SHA = 7;
    protected static final byte[] HASH_DS;
    public static final int RSA_HASH_DATA = 4096;
    public static final int RSA_HASH_ALG = 7;
    public static final int RSA_SCHEME = 224;
    public static final int RSA_RAW = 0;
    public static final int RSA_PKCS1 = 32;
    public static final int RSA_ISO9796 = 64;
    public static final int RSA_OAEP = 96;
    public static final int RSA_PKCS1_MD2 = 33;
    public static final int RSA_PKCS1_SHA = 35;
    public static final int RSA_PKCS1_MD5 = 34;
    static final int DIGEST_INFO = 16384;
    protected int type;
    protected Object obj;
    public static final int VERSION;
    public static final String RELEASE;
    public static final boolean jCLiC = false;
    private static final String jCLiC_RELEASE;
    private static CL3 rngState;
    private long ptr;
    private static final short[] logtab;
    private static BigInteger P64;
    private static final int[] syms;
    private static final byte[] sbuf;
    private static int nsam;
    private static int bits;
    private static long accu;
    private static final byte[] Pmd2;
    public static final int T_RSA_PUBLIC_KEY = 5;
    public static final int T_RSA_PRIVATE_KEY = 6;
    private static final long PERM = 2064737499334935870L;
    protected static final byte[] DIGEST_INFOS;
    private static final long P_HighNibbles = -73301893889L;
    private static final long Q_HighNibbles = -7296712466775684130L;
    protected static int[] Pi;
    
    static {
        HASH_DS = new byte[] { 0, 16, 16, 20, 32, 48, 64, 36 };
        jCLiC_RELEASE = null;
        RELEASE = "CryptoLite 3.11.3373 (BlueZ/MIDP)";
        VERSION = 311;
        CL3.rngState = rngNew(128, 30);
        logtab = new short[] { 0, 22, 44, 66, 87, 109, 129, 150, 170, 190, 209, 229, 248, 267, 285, 304, 322, 340, 358, 375, 392, 409, 426, 443, 459, 476, 492, 508, 524, 539, 555, 570, 585, 600, 615, 629, 644, 658, 672, 687, 700, 714, 728, 741, 755, 768, 781, 794, 807, 820, 833, 845, 858, 870, 883, 895, 907, 919, 931, 943, 954, 966, 977, 989 };
        CL3.P64 = new BigInteger(1, new byte[] { 1, 0, 0, 0, 0, 0, 0, 0, 13 });
        syms = new int[32];
        sbuf = new byte[256];
        CL3.nsam = 64;
        CL3.bits = -1;
        Pmd2 = getBytes("\u0014KH<M\u000b0|\u0000O&e%\u0007Yp\u0003\u0004l*8\u0017g@c\\qIDLWY^\u0013\u0010,Pz6W\u001e?:N\u0000YNB7F\u0011!?\u0014%>'1\u001amT{<IP>~Xul_n=*-\u0007LD+2\u0003OrL\u0010B\u0012\u000b\u0011\u0017d\u0018\u0003};\u001a-$\u0006\"9T}Lso~y8\u000f~\u0019\u0018,i\n-W#W/$E*bZUF'n\u0007\r\u0014ZH}[\u001d_F_\n8t\u0002<(YkA2d8ad\b2o\u001ees\u000b5\u0000\u0010m@%VkV\u000bOX8F0Z&D\u0003x\u001eU#hd=jF^:aW\u001f\u001cuk\u000bj\u0013\u000b\n0k:\n(B\u0002:=~7hA@S*&VpoH605?Q\u0013B{\u0004\u0003\u0017[\n)q\bJb|6\u001f![ieu?cX\u0000:9y;vps\u00191Pr)Nw\u0017cVu%BF\u0014\"Bi\u000fvGc-\\f\u001a3OD01 ");
        DIGEST_INFOS = new byte[] { 0, 104, 9, 28, 44, 64, 84, 8, 0, 18, 48, 32, 48, 12, 6, 8, 42, -122, 72, -122, -9, 13, 2, 5, 5, 0, 4, 16, 15, 48, 33, 48, 9, 6, 5, 43, 14, 3, 2, 26, 5, 0, 4, 20, 19, 48, 49, 48, 13, 6, 9, 96, -122, 72, 1, 101, 3, 4, 2, 1, 5, 0, 4, 32, 19, 48, 65, 48, 13, 6, 9, 96, -122, 72, 1, 101, 3, 4, 2, 2, 5, 0, 4, 48, 19, 48, 81, 48, 13, 6, 9, 96, -122, 72, 1, 101, 3, 4, 2, 3, 5, 0, 4, 64, 18, 48, 32, 48, 12, 6, 8, 42, -122, 72, -122, -9, 13, 2, 2, 5, 0, 4, 16 };
    }
    
    protected CL3(final Object obj, final int type) {
        this.obj = obj;
        this.type = type;
    }
    
    protected final void finalize() {
    }
    
    private static final int log2(int i) {
        int n = 6;
        if (i == 0) {
            return 0;
        }
        while (i < 64) {
            i <<= 1;
            --n;
        }
        while (i >= 128) {
            i >>= 1;
            ++n;
        }
        return n * 1000 + CL3.logtab[i & 0x3F];
    }
    
    private static final long trng(final int[] array, final byte[] array2) {
        long n = 0L;
        int n2 = 0;
        do {
            array[n2] = 0;
        } while (++n2 < 32);
        int n3 = array2.length - 1;
        int n4 = 0;
        final int n5 = 0;
        int n6 = 0;
        int n7 = n5;
        long currentTimeMillis;
        while (true) {
            int i = 0;
            do {
                currentTimeMillis = System.currentTimeMillis();
                while (currentTimeMillis == System.currentTimeMillis()) {
                    ++i;
                }
            } while (i == 0);
            array2[n3--] = (byte)i;
            if ((n4 - i) * (n4 - i) != 1) {
                n4 = i;
            }
            final int n8 = n4 % 32;
            array[n8] += n7;
            n7 |= 0x1;
            if (n3 < 0) {
                final long n9 = n;
                final BigInteger bigInteger = new BigInteger(1, array2);
                n = (n9 ^ bigInteger.multiply(bigInteger).remainder(CL3.P64).longValue());
                n3 += array2.length;
                n7 = 0;
            }
            if (++n6 >= CL3.nsam) {
                final int n10 = 0;
                int n11 = 0;
                int n12 = n10;
                final int log2 = log2(n6);
                do {
                    final int n13 = array[n11];
                    n12 += n13 * (log2 - log2(n13));
                } while (++n11 < 32);
                if (n12 != 0 && (CL3.nsam = 96000 * n6 / n12) <= n6) {
                    break;
                }
                CL3.nsam = ((n12 > n6) ? (CL3.nsam + 3) : (n6 + 32));
                n7 = 0;
            }
        }
        final BigInteger bigInteger2 = new BigInteger(1, array2);
        return n ^ (bigInteger2.multiply(bigInteger2).remainder(CL3.P64).longValue() ^ currentTimeMillis);
    }
    
    public static final int trngNextByte() {
        synchronized (CL3.sbuf) {
            if (CL3.bits <= 0) {
                CL3.accu = trng(CL3.syms, CL3.sbuf);
                CL3.bits = 64;
            }
            final int n = (int)(CL3.accu >>> (CL3.bits -= 8) & 0xFFL);
            return n;
        }
    }
    
    public static void rng(final CL3 cl3, final byte[] array, int n, int n2) {
        final byte[] array2 = (byte[])((cl3 == null) ? CL3.rngState : cl3).obj;
        synchronized (array2) {
            int i = 0;
            while (i == 0) {
                rngSeed(cl3, null, 0, 20);
                i = array2[0];
            }
            while (--n2 >= 0) {
                if (i >= 45) {
                    final int msbf4 = msbf4(array2, 13);
                    if (msbf4 > 0) {
                        long n3 = ((long)msbf4(array2, 5) << 32) + ((long)msbf4(array2, 9) & 0xFFFFFFFFL);
                        int msbf5 = msbf4(array2, 1);
                        int n4 = msbf5 + 20;
                        if (n4 < msbf5) {
                            msbf5 = 0;
                            n4 = 0 + 20;
                        }
                        msbf4(n4, array2, 1);
                        for (int j = msbf5 + (msbf4 - msbf5 % msbf4); j < n4; j += msbf4) {
                            if (CL3.bits > 0 || System.currentTimeMillis() >= n3) {
                                final byte[] array3 = array2;
                                final int n5 = 65 + j / msbf4 % 20;
                                array3[n5] ^= (byte)trngNextByte();
                                n3 = msbf4(array2, 17) * 1000L + System.currentTimeMillis();
                                msbf4((int)(n3 >>> 32), array2, 5);
                                msbf4((int)n3, array2, 9);
                            }
                        }
                    }
                    int n6 = 0;
                    for (int k = 19; k >= 0; --k) {
                        final byte[] array4 = array2;
                        final int n7 = 25 + k;
                        n6 = (n6 >> 8) + (array2[45 + k] & 0xFF) + (array2[65 + k] & 0xFF);
                        array4[n7] = (byte)n6;
                    }
                    sha(null, array2, 25, 20, array2, 25);
                    int n8 = 256;
                    for (int l = 19; l >= 0; --l) {
                        final byte[] array5 = array2;
                        final int n9 = 45 + l;
                        n8 = (n8 >> 8) + (array2[25 + l] & 0xFF) + (array2[45 + l] & 0xFF);
                        array5[n9] = (byte)n8;
                    }
                    i = 25;
                }
                array[n++] = array2[i++];
            }
            array2[0] = (byte)i;
        }
    }
    
    public static void rngSeed(final CL3 cl3, byte[] array, int n, int n2) {
        final byte[] array2 = (byte[])((cl3 == null) ? CL3.rngState : cl3).obj;
        synchronized (array2) {
            if (array == null) {
                while (--n2 >= 0) {
                    final byte[] array3 = array2;
                    final int n3 = 65 + n2 % 20;
                    array3[n3] ^= (byte)trngNextByte();
                }
                final long n4 = msbf4(array2, 17) * 1000L + System.currentTimeMillis();
                msbf4((int)(n4 >>> 32), array2, 5);
                msbf4((int)n4, array2, 9);
            }
            else {
                if (n2 > 40) {
                    final CL3 cl4 = null;
                    final byte[] array4 = array;
                    final int n5 = n;
                    final int n6 = n2;
                    n2 = 20;
                    final byte[] array5;
                    array = (array5 = new byte[20]);
                    n = 0;
                    sha(cl4, array4, n5, n6, array5, 0);
                }
                while (--n2 >= 0) {
                    final byte[] array6 = array2;
                    final int n7 = 65 + n2 % 20;
                    array6[n7] ^= array[n + n2];
                }
            }
            if (array2[0] == 0) {
                array2[0] = 46;
            }
        }
    }
    
    public static CL3 rngNew(final int n, final int n2) {
        final byte[] array = new byte[85];
        msbf4((n < 0) ? 0 : n, array, 13);
        msbf4((n2 < 0) ? 0 : n2, array, 17);
        return new CL3(array, 30);
    }
    
    public static void dispose(final CL3 cl3) {
        if (cl3 == null) {
            return;
        }
        final Object obj = cl3.obj;
        if (obj == null) {
            return;
        }
        cl3.obj = null;
        if (obj instanceof byte[]) {
            final byte[] array = (byte[])obj;
            for (int i = array.length - 1; i >= 0; --i) {
                array[i] = 0;
            }
        }
        else if (obj instanceof int[]) {
            final int[] array2 = (int[])obj;
            for (int j = array2.length - 1; j >= 0; --j) {
                array2[j] = 0;
            }
        }
        else if (obj instanceof long[]) {
            final long[] array3 = (long[])obj;
            for (int k = array3.length - 1; k >= 0; --k) {
                array3[k] = 0L;
            }
        }
        else if (obj instanceof BigInteger[]) {
            final BigInteger[] array4 = (BigInteger[])obj;
            final BigInteger value = BigInteger.valueOf(0);
            for (int l = array4.length - 1; l >= 0; --l) {
                array4[l] = value;
            }
        }
        else if (obj instanceof Object[]) {
            final Object[] array5 = (Object[])obj;
            for (int n = 0; n < array5.length; ++n) {
                if (array5[n] instanceof CL3) {
                    dispose((CL3)array5[n]);
                }
            }
        }
    }
    
    public static byte[] encodeKeyMaterial(final Object o) {
        BigInteger[] array2;
        if (o instanceof byte[][]) {
            final byte[][] array = (byte[][])o;
            array2 = new BigInteger[array.length];
            for (int i = 0; i < array2.length; ++i) {
                array2[i] = ((array[i] == null) ? null : new BigInteger(1, array[i]));
            }
        }
        else {
            array2 = (BigInteger[])o;
        }
        final int length = array2.length;
        final int n = (length == 8) ? 6 : ((length == 2) ? 5 : ((length == 4 || (length == 5 && array2[4] == null)) ? ((array2[1] == null) ? 13 : 9) : ((length == 5) ? ((array2[1] == null) ? 14 : 10) : 0)));
        return exportKey(new CL3(array2, n), (n == 6 || n == 10 || n == 14) ? 2 : 3);
    }
    
    public static CL3 importKey(int n, final byte[] array, int i, int len) {
        if (len < 0) {
            len = array.length;
        }
        final ASN1[] array2 = new ASN1[9];
        if (n == 6 || n == 5 || n == 4) {
            ASN1.scan((n == 6) ? "30(30(A0?:02:30:30:30:30:30[0+]A1?:A2?:A3?:)30:03:)" : ((n == 5) ? "30(30(02[1]30:30[0+]A0:)30:03:)" : "30(30(30[0+]X:)30:03:)"), array, i, len, array2);
            if (n == 5 && (array2[1].len != 1 || array[array2[1].beg] != 0)) {
                throw new CL3Exception(-2147483647);
            }
            n = 3;
            i = array2[0].beg;
            len = array2[0].len;
        }
        if (n == 7) {
            ASN1.scan("30(06[0]X[1+])", array, i, len, array2);
        }
        else if (n == 3) {
            ASN1.scan("30(30(06[0]X[1+])03(00*[2]))", array, i, len, array2);
        }
        else if (n == 2) {
            ASN1.scan("30(02[4]30(06[0]X[1+])04[2]A0?[3])", array, i, len, array2);
            if (array2[4].len != 1 || array[array2[4].beg] != 0) {
                throw new CL3Exception(-2147483647);
            }
        }
        else if (n == 1) {
            array2[2] = new ASN1();
            array2[2].beg = i;
            array2[2].len = len;
        }
        else {
            if (n == 8) {
                final int n2 = i + len;
                BigInteger[] array3 = new BigInteger[2];
                int n3 = 0;
                do {
                    final int n4 = i;
                    final int n5 = 2;
                    len = msbf2(array, i);
                    i = n4 + (n5 + len);
                    if (i > n2) {
                        throw new CL3Exception(-2147483640);
                    }
                    final int n6 = i - len;
                    final byte[] array4 = new byte[len];
                    System.arraycopy(array, n6, array4, 0, len);
                    if (n3 == 1 && i < n2) {
                        final BigInteger[] array5 = array3;
                        final int n7 = 0;
                        array3 = new BigInteger[5];
                        System.arraycopy(array5, n7, (Object)array3, 0, 1);
                        n3 = 2;
                    }
                    array3[n3++] = new BigInteger(1, array4);
                } while (i < n2);
                return new CL3(array3, (n3 == 2) ? 5 : 13);
            }
            throw new CL3Exception(-2147483645);
        }
        if (n == 1 || array2[0].oidCRC() == -863830301) {
            if (n == 3) {
                final BigInteger[] array6 = new BigInteger[2];
                ASN1.scan("30(02[0&i]02[1&i])", array, array2[2].beg, array2[2].len, array2);
                array6[0] = (BigInteger)array2[0].obj;
                array6[1] = (BigInteger)array2[1].obj;
                return new CL3(array6, 5);
            }
            if (n != 1 && n != 2) {
                throw new CL3Exception(-2147483645);
            }
            ASN1.scan("30(02[0]02[1&i]02[2&i]02[3&i]02[4&i]02[5&i]02[6&i]02[7&i]02[8&i])", array, array2[2].beg, array2[2].len, array2);
            if (array2[0].len != 1 || array[array2[0].beg] != 0) {
                throw new CL3Exception(-2147483647);
            }
            final BigInteger[] array7 = new BigInteger[8];
            for (int j = 0; j < 8; ++j) {
                array7[j] = (BigInteger)array2[1 + j].obj;
            }
            return new CL3(array7, 6);
        }
        else {
            final int oidCRC = array2[0].oidCRC();
            if (oidCRC != 1744466510 && oidCRC != -863830179) {
                throw new CL3Exception(-2147483646);
            }
            if (n != 2 && n != 3 && n != 7) {
                throw new CL3Exception(-2147483645);
            }
            ASN1.scan((oidCRC == 1744466510) ? "30(02[4&i]02[5&i]02[6&i])" : "30(02[4&i]02[6&i])", array, array2[1].beg, array2[1].len, array2);
            if (n != 7) {
                ASN1.scan("02[7&i]", array, array2[2].beg, array2[2].len, array2);
            }
            int n8 = 12;
            final BigInteger[] array9;
            final BigInteger[] array8 = array9 = new BigInteger[5];
            final int n9 = 0;
            final BigInteger bigInteger = (BigInteger)array2[4].obj;
            array9[n9] = bigInteger;
            final int bitLength = bigInteger.bitLength();
            if (bitLength % 64 != 0 || bitLength < 512) {
                throw new CL3Exception(-2147483640);
            }
            if (oidCRC == 1744466510) {
                array8[1] = (BigInteger)array2[5].obj;
                n8 = 8;
            }
            array8[2] = (BigInteger)array2[6].obj;
            if (n == 2) {
                array8[4] = (BigInteger)array2[7].obj;
                array8[3] = array8[2].modPow(array8[4], array8[0]);
                n8 += 2;
            }
            else if (n == 3) {
                array8[3] = (BigInteger)array2[7].obj;
                ++n8;
            }
            return new CL3(array8, n8);
        }
    }
    
    public static byte[] exportKey(final CL3 cl3, final int n) {
        if (cl3.obj instanceof BigInteger[]) {
            final BigInteger[] array = (BigInteger[])cl3.obj;
            final int length = array.length;
            final ASN1[] array2 = new ASN1[9];
            final int n2 = 0;
            int n3 = 0;
            for (int i = n2; i < length; ++i) {
                if (array[i] != null) {
                    array2[i] = new ASN1(1, array[i]);
                    n3 += array[i].bitLength();
                }
            }
            final byte[] array3 = new byte[length * n3 / 8 + 128];
            int n4;
            if (n == 8) {
                if (cl3.type != 5 && cl3.type != 6 && cl3.type != 13 && cl3.type != 14) {
                    throw new CL3Exception(-2147483645);
                }
                int j = (array.length == 5) ? 61475 : 3841;
                n4 = array3.length;
                do {
                    final byte[] byteArray = array[j & 0xF].toByteArray();
                    final int n5 = n4;
                    final byte[] array4 = byteArray;
                    final int n6 = 0;
                    final byte[] array5 = array3;
                    n4 -= byteArray.length;
                    System.arraycopy(array4, n6, array5, n4, byteArray.length);
                    if (array3[n4] == 0) {
                        ++n4;
                    }
                    final int n7 = n5 - n4;
                    final byte[] array6 = array3;
                    n4 -= 2;
                    msbf2(n7, array6, n4);
                    j >>= 4;
                } while (j != 15);
            }
            else {
                if ((n != 3 && n != 1 && n != 2 && n != 7) || (n == 1 && length != 8) || ((n == 2 || n == 1) && length != 8 && length != 5)) {
                    throw new CL3Exception(-2147483645);
                }
                if (length == 8 || length == 2) {
                    array2[8] = new ASN1(3, "1.2.840.113549.1.1.1");
                    n4 = ASN1.format((n == 3) ? "30(30(06[8&]0500)03(00 30(02[0&]02[1&])))" : ((n == 1) ? "30(02010002[0&]02[1&]02[2&]02[3&]02[4&]02[5&]02[6&]02[7&])" : "30(02010030(06[8&]0500)04(30(02010002[0&]02[1&]02[2&]02[3&]02[4&]02[5&]02[6&]02[7&])))"), array3, -1, array2);
                }
                else {
                    if (length != 5) {
                        throw new CL3Exception(-2147483645);
                    }
                    array2[8] = new ASN1(3, (array[1] != null) ? "1.2.840.10040.4.1" : "1.2.840.113549.1.3.1");
                    n4 = ASN1.format((n == 2) ? "30(020100 30(06[8&]30(02[0&]02?[1&]02[2&]))04(02[4&]))" : ((n == 3) ? "30(30(06[8&]30(02[0&]02?[1&]02[2&]))03(00 02[3&]))" : "30(06[8&]30(02[0&]02?[1&]02[2&]))"), array3, -1, array2);
                }
            }
            final byte[] array7 = new byte[array3.length - n4];
            System.arraycopy(array3, n4, array7, 0, array7.length);
            return array7;
        }
        throw new CL3Exception(-2147483636);
    }
    
    static final boolean cmp(final byte[] array, final int n, final byte[] array2, final int n2, int n3) {
        while (--n3 >= 0) {
            if (array[n + n3] != array2[n2 + n3]) {
                return false;
            }
        }
        return true;
    }
    
    public static final int getSize(final CL3 cl3) {
        if (cl3.obj instanceof BigInteger[]) {
            return (((BigInteger[])cl3.obj)[0].bitLength() + 7) / 8;
        }
        throw new CL3Exception(-2147483645);
    }
    
    static final int msbf(final byte[] array, int n, int i) {
        int n2 = 0;
        do {
            n2 |= (array[n++] & 0xFF) << (--i << 3);
        } while (i > 0);
        return n2;
    }
    
    static final int msbf2(final byte[] array, final int n) {
        return (array[n] & 0xFF) << 8 | (array[n + 1] & 0xFF);
    }
    
    static final void msbf(final int n, final byte[] array, int n2, int i) {
        do {
            array[n2++] = (byte)(n >>> (--i << 3));
        } while (i > 0);
    }
    
    static final void lsbf2(final int n, final byte[] array, final int n2) {
        array[n2] = (byte)n;
        array[n2 + 1] = (byte)(n >>> 8);
    }
    
    static final void msbf2(final int n, final byte[] array, final int n2) {
        array[n2] = (byte)(n >>> 8);
        array[n2 + 1] = (byte)n;
    }
    
    static final int msbf4(final byte[] array, final int n) {
        return array[n] << 24 | (array[n + 1] & 0xFF) << 16 | (array[n + 2] & 0xFF) << 8 | (array[n + 3] & 0xFF);
    }
    
    static final void msbf4(final int n, final byte[] array, final int n2) {
        array[n2] = (byte)(n >>> 24);
        array[n2 + 1] = (byte)(n >>> 16);
        array[n2 + 2] = (byte)(n >>> 8);
        array[n2 + 3] = (byte)n;
    }
    
    static final int lsbf(final byte[] array, final int n, int i) {
        int n2 = 0;
        do {
            n2 |= (array[n + --i] & 0xFF) << (i << 3);
        } while (i > 0);
        return n2;
    }
    
    static final int lsbf4(final byte[] array, final int n) {
        return (array[n] & 0xFF) | (array[n + 1] & 0xFF) << 8 | (array[n + 2] & 0xFF) << 16 | array[n + 3] << 24;
    }
    
    static final void lsbf4(final int n, final byte[] array, final int n2) {
        array[n2] = (byte)n;
        array[n2 + 1] = (byte)(n >>> 8);
        array[n2 + 2] = (byte)(n >>> 16);
        array[n2 + 3] = (byte)(n >>> 24);
    }
    
    static final byte[] getBytes(final String s) {
        final int length = s.length();
        final byte[] array = new byte[length * 7 / 8];
        int n = 0;
        int n2 = 0;
        final int n3 = 0;
        int n4 = 0;
        int n5 = n3;
        do {
            n5 = (n5 << 7) + s.charAt(n2);
            n4 += 7;
            if (n4 >= 8) {
                final byte[] array2 = array;
                final int n6 = n++;
                final int n7 = n5;
                n4 -= 8;
                array2[n6] = (byte)(n7 >> n4);
            }
        } while (++n2 < length);
        return array;
    }
    
    public static CL3 md2Init(CL3 cl3) {
        if (cl3 == null) {
            cl3 = new CL3(new byte[64], 16);
        }
        else {
            int n = 63;
            final byte[] array = (byte[])cl3.obj;
            do {
                array[n] = 0;
            } while (--n >= 0);
        }
        return cl3;
    }
    
    public static void md2(final CL3 cl3, byte[] array, int n, int n2, final byte[] array2, final int n3) {
        if (array2 == null) {
            n2 &= 0xFFFFFFF0;
            if (n2 == 0) {
                return;
            }
        }
        final byte[] pmd2 = CL3.Pmd2;
        final byte[] array3 = (byte[])((cl3 == null) ? new byte[64] : cl3.obj);
        int n4 = 0;
        n2 += n;
        do {
            int n5 = n;
            final int n6 = n;
            int n7 = 16;
            n = n6 + 16;
            if (n > n2) {
                if (n4 == 0) {
                    n4 = n - n2;
                    int n8 = n7 = n2 - n5;
                    do {
                        array3[16 + n8] = (byte)n4;
                    } while (++n8 < 16);
                }
                else {
                    array = array3;
                    final int n9 = 48;
                    n5 = 48;
                    n4 = n9;
                }
            }
            System.arraycopy(array, n5, array3, 16, n7);
            int n10 = 0;
            int n11 = array3[63] & 0xFF;
            do {
                final int n12 = array3[16 + n10] & 0xFF;
                final byte[] array4 = array3;
                final int n13 = 48 + n10;
                final byte b = (byte)(array4[n13] ^ pmd2[n12 ^ n11]);
                array4[n13] = b;
                n11 = (b & 0xFF);
                array3[32 + n10] = (byte)(array3[n10] ^ n12);
            } while (++n10 < 16);
            final int n14 = 0;
            int n15 = 0;
            int n16 = n14;
            do {
                int i = 0;
                do {
                    final byte[] array5 = array3;
                    final int n17 = i + 2;
                    final byte b2 = array5[n17];
                    final byte[] array6 = pmd2;
                    final byte[] array7 = array3;
                    final int n18 = i + 1;
                    final byte b3 = array7[n18];
                    final byte[] array8 = pmd2;
                    final byte[] array9 = array3;
                    final int n19 = i;
                    final byte b4 = (byte)(array9[n19] ^ pmd2[n15]);
                    array9[n19] = b4;
                    final byte b5 = (byte)(b3 ^ array8[b4 & 0xFF]);
                    array7[n18] = b5;
                    final byte b6 = (byte)(b2 ^ array6[b5 & 0xFF]);
                    array5[n17] = b6;
                    n15 = (b6 & 0xFF);
                    i += 3;
                } while (i < 48);
                n15 = (n15 + n16 & 0xFF);
            } while (++n16 < 18);
        } while (n < n2 || (array2 != null && n4 != 48));
        if (array2 != null) {
            System.arraycopy(array3, 0, array2, n3, 16);
        }
    }
    
    public static CL3 md5Init(CL3 cl3) {
        int[] array;
        if (cl3 == null) {
            array = new int[21];
            cl3 = new CL3(array, 17);
        }
        else {
            array = (int[])cl3.obj;
        }
        array[0] = 1732584193;
        array[1] = -271733879;
        array[2] = -1732584194;
        array[3] = 271733878;
        array[4] = 0;
        return cl3;
    }
    
    public static void md5(final CL3 cl3, final byte[] array, int n, int n2, final byte[] array2, final int n3) {
        int[] array3 = null;
        final int n4 = n + (n2 & 0xFFFFFFFC);
        boolean b = false;
        int n5 = 0;
        int[] array4;
        int n6;
        int n7;
        int n8;
        int n9;
        if (cl3 != null) {
            array3 = (array4 = (int[])cl3.obj);
            n6 = array3[0];
            n7 = array3[1];
            n8 = array3[2];
            n9 = array3[3];
            n2 += array3[4];
        }
        else {
            array4 = new int[21];
            n6 = 1732584193;
            n7 = -271733879;
            n8 = -1732584194;
            n9 = 271733878;
        }
        do {
            int i;
            for (i = 5; i < 21 && n < n4; array4[i++] = lsbf4(array, n), n += 4) {}
            if (i < 21) {
                if (array2 == null) {
                    break;
                }
                if (n5 == 0) {
                    final int[] array5 = array4;
                    final int n10 = i++;
                    final int n11 = n2 % 4;
                    array5[n10] = ((n11 != 0) ? (lsbf(array, n, n11) | 128 << (n11 << 3)) : 128);
                    if (i == 20) {
                        array4[20] = 0;
                    }
                    n5 = 1;
                }
                if (i <= 19) {
                    while (i < 19) {
                        array4[i++] = 0;
                    }
                    array4[19] = n2 << 3;
                    array4[20] = n2 >>> 29;
                    b = true;
                }
            }
            final int n12 = n6;
            final int n13 = n9;
            final int n14 = n8;
            final int n15 = n7;
            final int n16 = n6;
            final int n17 = ((n8 ^ n9) & n7) ^ n9;
            final int n18 = array4[5];
            final int n19 = n16 + (n17 + n18 - 680876936);
            final int n20 = (n19 << 7 | n19 >>> 25) + n7;
            final int n21 = n9;
            final int n22 = ((n7 ^ n8) & n20) ^ n8;
            final int n23 = array4[6];
            final int n24 = n21 + (n22 + n23 - 389564586);
            final int n25 = (n24 << 12 | n24 >>> 20) + n20;
            final int n26 = n8;
            final int n27 = ((n20 ^ n7) & n25) ^ n7;
            final int n28 = array4[7];
            final int n29 = n26 + (n27 + n28 + 606105819);
            final int n30 = (n29 << 17 | n29 >>> 15) + n25;
            final int n31 = n7;
            final int n32 = ((n25 ^ n20) & n30) ^ n20;
            final int n33 = array4[8];
            final int n34 = n31 + (n32 + n33 - 1044525330);
            final int n35 = (n34 << 22 | n34 >>> 10) + n30;
            final int n36 = n20;
            final int n37 = ((n30 ^ n25) & n35) ^ n25;
            final int n38 = array4[9];
            final int n39 = n36 + (n37 + n38 - 176418897);
            final int n40 = (n39 << 7 | n39 >>> 25) + n35;
            final int n41 = n25;
            final int n42 = ((n35 ^ n30) & n40) ^ n30;
            final int n43 = array4[10];
            final int n44 = n41 + (n42 + n43 + 1200080426);
            final int n45 = (n44 << 12 | n44 >>> 20) + n40;
            final int n46 = n30;
            final int n47 = ((n40 ^ n35) & n45) ^ n35;
            final int n48 = array4[11];
            final int n49 = n46 + (n47 + n48 - 1473231341);
            final int n50 = (n49 << 17 | n49 >>> 15) + n45;
            final int n51 = n35;
            final int n52 = ((n45 ^ n40) & n50) ^ n40;
            final int n53 = array4[12];
            final int n54 = n51 + (n52 + n53 - 45705983);
            final int n55 = (n54 << 22 | n54 >>> 10) + n50;
            final int n56 = n40;
            final int n57 = ((n50 ^ n45) & n55) ^ n45;
            final int n58 = array4[13];
            final int n59 = n56 + (n57 + n58 + 1770035416);
            final int n60 = (n59 << 7 | n59 >>> 25) + n55;
            final int n61 = n45;
            final int n62 = ((n55 ^ n50) & n60) ^ n50;
            final int n63 = array4[14];
            final int n64 = n61 + (n62 + n63 - 1958414417);
            final int n65 = (n64 << 12 | n64 >>> 20) + n60;
            final int n66 = n50;
            final int n67 = ((n60 ^ n55) & n65) ^ n55;
            final int n68 = array4[15];
            final int n69 = n66 + (n67 + n68 - 42063);
            final int n70 = (n69 << 17 | n69 >>> 15) + n65;
            final int n71 = n55;
            final int n72 = ((n65 ^ n60) & n70) ^ n60;
            final int n73 = array4[16];
            final int n74 = n71 + (n72 + n73 - 1990404162);
            final int n75 = (n74 << 22 | n74 >>> 10) + n70;
            final int n76 = n60;
            final int n77 = ((n70 ^ n65) & n75) ^ n65;
            final int n78 = array4[17];
            final int n79 = n76 + (n77 + n78 + 1804603682);
            final int n80 = (n79 << 7 | n79 >>> 25) + n75;
            final int n81 = n65;
            final int n82 = ((n75 ^ n70) & n80) ^ n70;
            final int n83 = array4[18];
            final int n84 = n81 + (n82 + n83 - 40341101);
            final int n85 = (n84 << 12 | n84 >>> 20) + n80;
            final int n86 = n70;
            final int n87 = ((n80 ^ n75) & n85) ^ n75;
            final int n88 = array4[19];
            final int n89 = n86 + (n87 + n88 - 1502002290);
            final int n90 = (n89 << 17 | n89 >>> 15) + n85;
            final int n91 = n75;
            final int n92 = ((n85 ^ n80) & n90) ^ n80;
            final int n93 = array4[20];
            final int n94 = n91 + (n92 + n93 + 1236535329);
            final int n95 = (n94 << 22 | n94 >>> 10) + n90;
            final int n96 = n80 + ((((n95 ^ n90) & n85) ^ n90) + n23 - 165796510);
            final int n97 = (n96 << 5 | n96 >>> 27) + n95;
            final int n98 = n85 + ((((n97 ^ n95) & n90) ^ n95) + n48 - 1069501632);
            final int n99 = (n98 << 9 | n98 >>> 23) + n97;
            final int n100 = n90 + ((((n99 ^ n97) & n95) ^ n97) + n73 + 643717713);
            final int n101 = (n100 << 14 | n100 >>> 18) + n99;
            final int n102 = n95 + ((((n101 ^ n99) & n97) ^ n99) + n18 - 373897302);
            final int n103 = (n102 << 20 | n102 >>> 12) + n101;
            final int n104 = n97 + ((((n103 ^ n101) & n99) ^ n101) + n43 - 701558691);
            final int n105 = (n104 << 5 | n104 >>> 27) + n103;
            final int n106 = n99 + ((((n105 ^ n103) & n101) ^ n103) + n68 + 38016083);
            final int n107 = (n106 << 9 | n106 >>> 23) + n105;
            final int n108 = n101 + ((((n107 ^ n105) & n103) ^ n105) + n93 - 660478335);
            final int n109 = (n108 << 14 | n108 >>> 18) + n107;
            final int n110 = n103 + ((((n109 ^ n107) & n105) ^ n107) + n38 - 405537848);
            final int n111 = (n110 << 20 | n110 >>> 12) + n109;
            final int n112 = n105 + ((((n111 ^ n109) & n107) ^ n109) + n63 + 568446438);
            final int n113 = (n112 << 5 | n112 >>> 27) + n111;
            final int n114 = n107 + ((((n113 ^ n111) & n109) ^ n111) + n88 - 1019803690);
            final int n115 = (n114 << 9 | n114 >>> 23) + n113;
            final int n116 = n109 + ((((n115 ^ n113) & n111) ^ n113) + n33 - 187363961);
            final int n117 = (n116 << 14 | n116 >>> 18) + n115;
            final int n118 = n111 + ((((n117 ^ n115) & n113) ^ n115) + n58 + 1163531501);
            final int n119 = (n118 << 20 | n118 >>> 12) + n117;
            final int n120 = n113 + ((((n119 ^ n117) & n115) ^ n117) + n83 - 1444681467);
            final int n121 = (n120 << 5 | n120 >>> 27) + n119;
            final int n122 = n115 + ((((n121 ^ n119) & n117) ^ n119) + n28 - 51403784);
            final int n123 = (n122 << 9 | n122 >>> 23) + n121;
            final int n124 = n117 + ((((n123 ^ n121) & n119) ^ n121) + n53 + 1735328473);
            final int n125 = (n124 << 14 | n124 >>> 18) + n123;
            final int n126 = n119 + ((((n125 ^ n123) & n121) ^ n123) + n78 - 1926607734);
            final int n127 = (n126 << 20 | n126 >>> 12) + n125;
            final int n128 = n121 + ((n127 ^ n125 ^ n123) + n43 - 378558);
            final int n129 = (n128 << 4 | n128 >>> 28) + n127;
            final int n130 = n123 + ((n129 ^ n127 ^ n125) + n58 - 2022574463);
            final int n131 = (n130 << 11 | n130 >>> 21) + n129;
            final int n132 = n125 + ((n131 ^ n129 ^ n127) + n73 + 1839030562);
            final int n133 = (n132 << 16 | n132 >>> 16) + n131;
            final int n134 = n127 + ((n133 ^ n131 ^ n129) + n88 - 35309556);
            final int n135 = (n134 << 23 | n134 >>> 9) + n133;
            final int n136 = n129 + ((n135 ^ n133 ^ n131) + n23 - 1530992060);
            final int n137 = (n136 << 4 | n136 >>> 28) + n135;
            final int n138 = n131 + ((n137 ^ n135 ^ n133) + n38 + 1272893353);
            final int n139 = (n138 << 11 | n138 >>> 21) + n137;
            final int n140 = n133 + ((n139 ^ n137 ^ n135) + n53 - 155497632);
            final int n141 = (n140 << 16 | n140 >>> 16) + n139;
            final int n142 = n135 + ((n141 ^ n139 ^ n137) + n68 - 1094730640);
            final int n143 = (n142 << 23 | n142 >>> 9) + n141;
            final int n144 = n137 + ((n143 ^ n141 ^ n139) + n83 + 681279174);
            final int n145 = (n144 << 4 | n144 >>> 28) + n143;
            final int n146 = n139 + ((n145 ^ n143 ^ n141) + n18 - 358537222);
            final int n147 = (n146 << 11 | n146 >>> 21) + n145;
            final int n148 = n141 + ((n147 ^ n145 ^ n143) + n33 - 722521979);
            final int n149 = (n148 << 16 | n148 >>> 16) + n147;
            final int n150 = n143 + ((n149 ^ n147 ^ n145) + n48 + 76029189);
            final int n151 = (n150 << 23 | n150 >>> 9) + n149;
            final int n152 = n145 + ((n151 ^ n149 ^ n147) + n63 - 640364487);
            final int n153 = (n152 << 4 | n152 >>> 28) + n151;
            final int n154 = n147 + ((n153 ^ n151 ^ n149) + n78 - 421815835);
            final int n155 = (n154 << 11 | n154 >>> 21) + n153;
            final int n156 = n149 + ((n155 ^ n153 ^ n151) + n93 + 530742520);
            final int n157 = (n156 << 16 | n156 >>> 16) + n155;
            final int n158 = n151 + ((n157 ^ n155 ^ n153) + n28 - 995338651);
            final int n159 = (n158 << 23 | n158 >>> 9) + n157;
            final int n160 = n153 + ((n157 ^ (n159 | ~n155)) + n18 - 198630844);
            final int n161 = (n160 << 6 | n160 >>> 26) + n159;
            final int n162 = n155 + ((n159 ^ (n161 | ~n157)) + n53 + 1126891415);
            final int n163 = (n162 << 10 | n162 >>> 22) + n161;
            final int n164 = n157 + ((n161 ^ (n163 | ~n159)) + n88 - 1416354905);
            final int n165 = (n164 << 15 | n164 >>> 17) + n163;
            final int n166 = n159 + ((n163 ^ (n165 | ~n161)) + n43 - 57434055);
            final int n167 = (n166 << 21 | n166 >>> 11) + n165;
            final int n168 = n161 + ((n165 ^ (n167 | ~n163)) + n78 + 1700485571);
            final int n169 = (n168 << 6 | n168 >>> 26) + n167;
            final int n170 = n163 + ((n167 ^ (n169 | ~n165)) + n33 - 1894986606);
            final int n171 = (n170 << 10 | n170 >>> 22) + n169;
            final int n172 = n165 + ((n169 ^ (n171 | ~n167)) + n68 - 1051523);
            final int n173 = (n172 << 15 | n172 >>> 17) + n171;
            final int n174 = n167 + ((n171 ^ (n173 | ~n169)) + n23 - 2054922799);
            final int n175 = (n174 << 21 | n174 >>> 11) + n173;
            final int n176 = n169 + ((n173 ^ (n175 | ~n171)) + n58 + 1873313359);
            final int n177 = (n176 << 6 | n176 >>> 26) + n175;
            final int n178 = n171 + ((n175 ^ (n177 | ~n173)) + n93 - 30611744);
            final int n179 = (n178 << 10 | n178 >>> 22) + n177;
            final int n180 = n173 + ((n177 ^ (n179 | ~n175)) + n48 - 1560198380);
            final int n181 = (n180 << 15 | n180 >>> 17) + n179;
            final int n182 = n175 + ((n179 ^ (n181 | ~n177)) + n83 + 1309151649);
            final int n183 = (n182 << 21 | n182 >>> 11) + n181;
            final int n184 = n177 + ((n181 ^ (n183 | ~n179)) + n38 - 145523070);
            final int n185 = (n184 << 6 | n184 >>> 26) + n183;
            final int n186 = n179 + ((n183 ^ (n185 | ~n181)) + n73 - 1120210379);
            final int n187 = (n186 << 10 | n186 >>> 22) + n185;
            final int n188 = n181 + ((n185 ^ (n187 | ~n183)) + n28 + 718787259);
            final int n189 = (n188 << 15 | n188 >>> 17) + n187;
            final int n190 = n183 + ((n187 ^ (n189 | ~n185)) + n63 - 343485551);
            final int n191 = (n190 << 21 | n190 >>> 11) + n189;
            n6 = n185 + n12;
            n7 = n191 + n15;
            n8 = n189 + n14;
            n9 = n187 + n13;
        } while (!b);
        if (array2 == null) {
            array3[0] = n6;
            array3[1] = n7;
            array3[2] = n8;
            array3[3] = n9;
            array3[4] = n2;
        }
        else {
            lsbf4(n6, array2, n3);
            lsbf4(n7, array2, n3 + 4);
            lsbf4(n8, array2, n3 + 8);
            lsbf4(n9, array2, n3 + 12);
        }
    }
    
    public static CL3 shaInit(CL3 cl3) {
        int[] array;
        if (cl3 == null) {
            array = new int[86];
            cl3 = new CL3(array, 18);
        }
        else {
            array = (int[])cl3.obj;
        }
        array[80] = 1732584193;
        array[81] = -271733879;
        array[82] = -1732584194;
        array[83] = 271733878;
        array[84] = -1009589776;
        array[85] = 0;
        return cl3;
    }
    
    public static void sha(final CL3 cl3, final byte[] array, int n, int n2, final byte[] array2, final int n3) {
        int i = n + (n2 & 0xFFFFFFFC);
        int n4 = 0;
        int[] array4;
        int[] array3;
        int n6;
        int n5;
        int n8;
        int n7;
        int n10;
        int n9;
        int n12;
        int n11;
        int n14;
        int n13;
        if (cl3 != null) {
            array3 = (array4 = (int[])cl3.obj);
            n5 = (n6 = array3[80]);
            n7 = (n8 = array3[81]);
            n9 = (n10 = array3[82]);
            n11 = (n12 = array3[83]);
            n13 = (n14 = array3[84]);
            n2 += array3[85];
        }
        else {
            array3 = null;
            array4 = new int[80];
            final int n15 = 1732584193;
            n5 = 1732584193;
            n6 = n15;
            final int n16 = -271733879;
            n7 = -271733879;
            n8 = n16;
            final int n17 = -1732584194;
            n9 = -1732584194;
            n10 = n17;
            final int n18 = 271733878;
            n11 = 271733878;
            n12 = n18;
            final int n19 = -1009589776;
            n13 = -1009589776;
            n14 = n19;
        }
        while (true) {
            int j;
            for (j = 0; j < 16 && n < i; array4[j++] = msbf4(array, n), n += 4) {}
            if (j < 16) {
                if (n4 < 0) {
                    msbf4(n6, array2, n3);
                    msbf4(n8, array2, n3 + 4);
                    msbf4(n10, array2, n3 + 8);
                    msbf4(n12, array2, n3 + 12);
                    msbf4(n14, array2, n3 + 16);
                    return;
                }
                if (n4 == 0) {
                    if (array2 == null) {
                        array3[80] = n6;
                        array3[81] = n8;
                        array3[82] = n10;
                        array3[83] = n12;
                        array3[84] = n14;
                        array3[85] = (n2 & 0xFFFFFFC0);
                        return;
                    }
                    n4 = 1;
                    int n20 = Integer.MIN_VALUE;
                    i = n2 % 4;
                    if (i != 0) {
                        do {
                            n20 = (n20 >>> 8 | array[--i + n] << 24);
                        } while (i > 0);
                    }
                    array4[15] = 0;
                    array4[j++] = n20;
                }
                if (j <= 14) {
                    while (j < 14) {
                        array4[j++] = 0;
                    }
                    array4[14] = n2 >>> 29;
                    array4[15] = n2 << 3;
                    n4 = -1;
                }
                j = 16;
            }
            do {
                final int n21 = array4[j - 3] ^ array4[j - 8] ^ array4[j - 14] ^ array4[j - 16];
                array4[j] = (n21 << 1 | n21 >>> 31);
            } while (++j < 80);
            final int n22 = n14 + (1518500249 + array4[0] + (n6 << 5 | n6 >>> 27) + (((n10 ^ n12) & n8) ^ n12));
            final int n23 = n12;
            final int n24 = 1518500249 + array4[1] + (n22 << 5 | n22 >>> 27);
            final int n25 = n8 << 30 | n8 >>> 2;
            final int n26 = n23 + (n24 + (((n25 ^ n10) & n6) ^ n10));
            final int n27 = n10;
            final int n28 = 1518500249 + array4[2] + (n26 << 5 | n26 >>> 27);
            final int n29 = n6 << 30 | n6 >>> 2;
            final int n30 = n27 + (n28 + (((n29 ^ n25) & n22) ^ n25));
            final int n31 = n25;
            final int n32 = 1518500249 + array4[3] + (n30 << 5 | n30 >>> 27);
            final int n33 = n22 << 30 | n22 >>> 2;
            final int n34 = n31 + (n32 + (((n33 ^ n29) & n26) ^ n29));
            final int n35 = n29;
            final int n36 = 1518500249 + array4[4] + (n34 << 5 | n34 >>> 27);
            final int n37 = n26 << 30 | n26 >>> 2;
            final int n38 = n35 + (n36 + (((n37 ^ n33) & n30) ^ n33));
            final int n39 = n30 << 30 | n30 >>> 2;
            final int n40 = n33 + (1518500249 + array4[5] + (n38 << 5 | n38 >>> 27) + (((n39 ^ n37) & n34) ^ n37));
            final int n41 = n37;
            final int n42 = 1518500249 + array4[6] + (n40 << 5 | n40 >>> 27);
            final int n43 = n34 << 30 | n34 >>> 2;
            final int n44 = n41 + (n42 + (((n43 ^ n39) & n38) ^ n39));
            final int n45 = n39;
            final int n46 = 1518500249 + array4[7] + (n44 << 5 | n44 >>> 27);
            final int n47 = n38 << 30 | n38 >>> 2;
            final int n48 = n45 + (n46 + (((n47 ^ n43) & n40) ^ n43));
            final int n49 = n43;
            final int n50 = 1518500249 + array4[8] + (n48 << 5 | n48 >>> 27);
            final int n51 = n40 << 30 | n40 >>> 2;
            final int n52 = n49 + (n50 + (((n51 ^ n47) & n44) ^ n47));
            final int n53 = n47;
            final int n54 = 1518500249 + array4[9] + (n52 << 5 | n52 >>> 27);
            final int n55 = n44 << 30 | n44 >>> 2;
            final int n56 = n53 + (n54 + (((n55 ^ n51) & n48) ^ n51));
            final int n57 = n48 << 30 | n48 >>> 2;
            final int n58 = n51 + (1518500249 + array4[10] + (n56 << 5 | n56 >>> 27) + (((n57 ^ n55) & n52) ^ n55));
            final int n59 = n55;
            final int n60 = 1518500249 + array4[11] + (n58 << 5 | n58 >>> 27);
            final int n61 = n52 << 30 | n52 >>> 2;
            final int n62 = n59 + (n60 + (((n61 ^ n57) & n56) ^ n57));
            final int n63 = n57;
            final int n64 = 1518500249 + array4[12] + (n62 << 5 | n62 >>> 27);
            final int n65 = n56 << 30 | n56 >>> 2;
            final int n66 = n63 + (n64 + (((n65 ^ n61) & n58) ^ n61));
            final int n67 = n61;
            final int n68 = 1518500249 + array4[13] + (n66 << 5 | n66 >>> 27);
            final int n69 = n58 << 30 | n58 >>> 2;
            final int n70 = n67 + (n68 + (((n69 ^ n65) & n62) ^ n65));
            final int n71 = n65;
            final int n72 = 1518500249 + array4[14] + (n70 << 5 | n70 >>> 27);
            final int n73 = n62 << 30 | n62 >>> 2;
            final int n74 = n71 + (n72 + (((n73 ^ n69) & n66) ^ n69));
            final int n75 = n66 << 30 | n66 >>> 2;
            final int n76 = n69 + (1518500249 + array4[15] + (n74 << 5 | n74 >>> 27) + (((n75 ^ n73) & n70) ^ n73));
            final int n77 = n73;
            final int n78 = 1518500249 + array4[16] + (n76 << 5 | n76 >>> 27);
            final int n79 = n70 << 30 | n70 >>> 2;
            final int n80 = n77 + (n78 + (((n79 ^ n75) & n74) ^ n75));
            final int n81 = n75;
            final int n82 = 1518500249 + array4[17] + (n80 << 5 | n80 >>> 27);
            final int n83 = n74 << 30 | n74 >>> 2;
            final int n84 = n81 + (n82 + (((n83 ^ n79) & n76) ^ n79));
            final int n85 = n79;
            final int n86 = 1518500249 + array4[18] + (n84 << 5 | n84 >>> 27);
            final int n87 = n76 << 30 | n76 >>> 2;
            final int n88 = n85 + (n86 + (((n87 ^ n83) & n80) ^ n83));
            final int n89 = n83;
            final int n90 = 1518500249 + array4[19] + (n88 << 5 | n88 >>> 27);
            final int n91 = n80 << 30 | n80 >>> 2;
            final int n92 = n89 + (n90 + (((n91 ^ n87) & n84) ^ n87));
            final int n93 = n84 << 30 | n84 >>> 2;
            final int n94 = n87 + (1859775393 + array4[20] + (n92 << 5 | n92 >>> 27) + (n88 ^ n93 ^ n91));
            final int n95 = n91;
            final int n96 = 1859775393 + array4[21] + (n94 << 5 | n94 >>> 27);
            final int n97 = n92;
            final int n98 = n88 << 30 | n88 >>> 2;
            final int n99 = n95 + (n96 + (n97 ^ n98 ^ n93));
            final int n100 = n93;
            final int n101 = 1859775393 + array4[22] + (n99 << 5 | n99 >>> 27);
            final int n102 = n94;
            final int n103 = n92 << 30 | n92 >>> 2;
            final int n104 = n100 + (n101 + (n102 ^ n103 ^ n98));
            final int n105 = n98;
            final int n106 = 1859775393 + array4[23] + (n104 << 5 | n104 >>> 27);
            final int n107 = n99;
            final int n108 = n94 << 30 | n94 >>> 2;
            final int n109 = n105 + (n106 + (n107 ^ n108 ^ n103));
            final int n110 = n103;
            final int n111 = 1859775393 + array4[24] + (n109 << 5 | n109 >>> 27);
            final int n112 = n104;
            final int n113 = n99 << 30 | n99 >>> 2;
            final int n114 = n110 + (n111 + (n112 ^ n113 ^ n108));
            final int n115 = n104 << 30 | n104 >>> 2;
            final int n116 = n108 + (1859775393 + array4[25] + (n114 << 5 | n114 >>> 27) + (n109 ^ n115 ^ n113));
            final int n117 = n113;
            final int n118 = 1859775393 + array4[26] + (n116 << 5 | n116 >>> 27);
            final int n119 = n114;
            final int n120 = n109 << 30 | n109 >>> 2;
            final int n121 = n117 + (n118 + (n119 ^ n120 ^ n115));
            final int n122 = n115;
            final int n123 = 1859775393 + array4[27] + (n121 << 5 | n121 >>> 27);
            final int n124 = n116;
            final int n125 = n114 << 30 | n114 >>> 2;
            final int n126 = n122 + (n123 + (n124 ^ n125 ^ n120));
            final int n127 = n120;
            final int n128 = 1859775393 + array4[28] + (n126 << 5 | n126 >>> 27);
            final int n129 = n121;
            final int n130 = n116 << 30 | n116 >>> 2;
            final int n131 = n127 + (n128 + (n129 ^ n130 ^ n125));
            final int n132 = n125;
            final int n133 = 1859775393 + array4[29] + (n131 << 5 | n131 >>> 27);
            final int n134 = n126;
            final int n135 = n121 << 30 | n121 >>> 2;
            final int n136 = n132 + (n133 + (n134 ^ n135 ^ n130));
            final int n137 = n126 << 30 | n126 >>> 2;
            final int n138 = n130 + (1859775393 + array4[30] + (n136 << 5 | n136 >>> 27) + (n131 ^ n137 ^ n135));
            final int n139 = n135;
            final int n140 = 1859775393 + array4[31] + (n138 << 5 | n138 >>> 27);
            final int n141 = n136;
            final int n142 = n131 << 30 | n131 >>> 2;
            final int n143 = n139 + (n140 + (n141 ^ n142 ^ n137));
            final int n144 = n137;
            final int n145 = 1859775393 + array4[32] + (n143 << 5 | n143 >>> 27);
            final int n146 = n138;
            final int n147 = n136 << 30 | n136 >>> 2;
            final int n148 = n144 + (n145 + (n146 ^ n147 ^ n142));
            final int n149 = n142;
            final int n150 = 1859775393 + array4[33] + (n148 << 5 | n148 >>> 27);
            final int n151 = n143;
            final int n152 = n138 << 30 | n138 >>> 2;
            final int n153 = n149 + (n150 + (n151 ^ n152 ^ n147));
            final int n154 = n147;
            final int n155 = 1859775393 + array4[34] + (n153 << 5 | n153 >>> 27);
            final int n156 = n148;
            final int n157 = n143 << 30 | n143 >>> 2;
            final int n158 = n154 + (n155 + (n156 ^ n157 ^ n152));
            final int n159 = n148 << 30 | n148 >>> 2;
            final int n160 = n152 + (1859775393 + array4[35] + (n158 << 5 | n158 >>> 27) + (n153 ^ n159 ^ n157));
            final int n161 = n157;
            final int n162 = 1859775393 + array4[36] + (n160 << 5 | n160 >>> 27);
            final int n163 = n158;
            final int n164 = n153 << 30 | n153 >>> 2;
            final int n165 = n161 + (n162 + (n163 ^ n164 ^ n159));
            final int n166 = n159;
            final int n167 = 1859775393 + array4[37] + (n165 << 5 | n165 >>> 27);
            final int n168 = n160;
            final int n169 = n158 << 30 | n158 >>> 2;
            final int n170 = n166 + (n167 + (n168 ^ n169 ^ n164));
            final int n171 = n164;
            final int n172 = 1859775393 + array4[38] + (n170 << 5 | n170 >>> 27);
            final int n173 = n165;
            final int n174 = n160 << 30 | n160 >>> 2;
            final int n175 = n171 + (n172 + (n173 ^ n174 ^ n169));
            final int n176 = n169;
            final int n177 = 1859775393 + array4[39] + (n175 << 5 | n175 >>> 27);
            final int n178 = n170;
            final int n179 = n165 << 30 | n165 >>> 2;
            final int n180 = n176 + (n177 + (n178 ^ n179 ^ n174));
            final int n181 = n170 << 30 | n170 >>> 2;
            final int n182 = n174 + (-1894007588 + array4[40] + (n180 << 5 | n180 >>> 27) + (((n175 ^ n179) & (n181 ^ n179)) ^ n179));
            final int n183 = n179;
            final int n184 = -1894007588 + array4[41] + (n182 << 5 | n182 >>> 27);
            final int n185 = n180 ^ n181;
            final int n186 = n175 << 30 | n175 >>> 2;
            final int n187 = n183 + (n184 + ((n185 & (n186 ^ n181)) ^ n181));
            final int n188 = n181;
            final int n189 = -1894007588 + array4[42] + (n187 << 5 | n187 >>> 27);
            final int n190 = n182 ^ n186;
            final int n191 = n180 << 30 | n180 >>> 2;
            final int n192 = n188 + (n189 + ((n190 & (n191 ^ n186)) ^ n186));
            final int n193 = n186;
            final int n194 = -1894007588 + array4[43] + (n192 << 5 | n192 >>> 27);
            final int n195 = n187 ^ n191;
            final int n196 = n182 << 30 | n182 >>> 2;
            final int n197 = n193 + (n194 + ((n195 & (n196 ^ n191)) ^ n191));
            final int n198 = n191;
            final int n199 = -1894007588 + array4[44] + (n197 << 5 | n197 >>> 27);
            final int n200 = n192 ^ n196;
            final int n201 = n187 << 30 | n187 >>> 2;
            final int n202 = n198 + (n199 + ((n200 & (n201 ^ n196)) ^ n196));
            final int n203 = n192 << 30 | n192 >>> 2;
            final int n204 = n196 + (-1894007588 + array4[45] + (n202 << 5 | n202 >>> 27) + (((n197 ^ n201) & (n203 ^ n201)) ^ n201));
            final int n205 = n201;
            final int n206 = -1894007588 + array4[46] + (n204 << 5 | n204 >>> 27);
            final int n207 = n202 ^ n203;
            final int n208 = n197 << 30 | n197 >>> 2;
            final int n209 = n205 + (n206 + ((n207 & (n208 ^ n203)) ^ n203));
            final int n210 = n203;
            final int n211 = -1894007588 + array4[47] + (n209 << 5 | n209 >>> 27);
            final int n212 = n204 ^ n208;
            final int n213 = n202 << 30 | n202 >>> 2;
            final int n214 = n210 + (n211 + ((n212 & (n213 ^ n208)) ^ n208));
            final int n215 = n208;
            final int n216 = -1894007588 + array4[48] + (n214 << 5 | n214 >>> 27);
            final int n217 = n209 ^ n213;
            final int n218 = n204 << 30 | n204 >>> 2;
            final int n219 = n215 + (n216 + ((n217 & (n218 ^ n213)) ^ n213));
            final int n220 = n213;
            final int n221 = -1894007588 + array4[49] + (n219 << 5 | n219 >>> 27);
            final int n222 = n214 ^ n218;
            final int n223 = n209 << 30 | n209 >>> 2;
            final int n224 = n220 + (n221 + ((n222 & (n223 ^ n218)) ^ n218));
            final int n225 = n214 << 30 | n214 >>> 2;
            final int n226 = n218 + (-1894007588 + array4[50] + (n224 << 5 | n224 >>> 27) + (((n219 ^ n223) & (n225 ^ n223)) ^ n223));
            final int n227 = n223;
            final int n228 = -1894007588 + array4[51] + (n226 << 5 | n226 >>> 27);
            final int n229 = n224 ^ n225;
            final int n230 = n219 << 30 | n219 >>> 2;
            final int n231 = n227 + (n228 + ((n229 & (n230 ^ n225)) ^ n225));
            final int n232 = n225;
            final int n233 = -1894007588 + array4[52] + (n231 << 5 | n231 >>> 27);
            final int n234 = n226 ^ n230;
            final int n235 = n224 << 30 | n224 >>> 2;
            final int n236 = n232 + (n233 + ((n234 & (n235 ^ n230)) ^ n230));
            final int n237 = n230;
            final int n238 = -1894007588 + array4[53] + (n236 << 5 | n236 >>> 27);
            final int n239 = n231 ^ n235;
            final int n240 = n226 << 30 | n226 >>> 2;
            final int n241 = n237 + (n238 + ((n239 & (n240 ^ n235)) ^ n235));
            final int n242 = n235;
            final int n243 = -1894007588 + array4[54] + (n241 << 5 | n241 >>> 27);
            final int n244 = n236 ^ n240;
            final int n245 = n231 << 30 | n231 >>> 2;
            final int n246 = n242 + (n243 + ((n244 & (n245 ^ n240)) ^ n240));
            final int n247 = n236 << 30 | n236 >>> 2;
            final int n248 = n240 + (-1894007588 + array4[55] + (n246 << 5 | n246 >>> 27) + (((n241 ^ n245) & (n247 ^ n245)) ^ n245));
            final int n249 = n245;
            final int n250 = -1894007588 + array4[56] + (n248 << 5 | n248 >>> 27);
            final int n251 = n246 ^ n247;
            final int n252 = n241 << 30 | n241 >>> 2;
            final int n253 = n249 + (n250 + ((n251 & (n252 ^ n247)) ^ n247));
            final int n254 = n247;
            final int n255 = -1894007588 + array4[57] + (n253 << 5 | n253 >>> 27);
            final int n256 = n248 ^ n252;
            final int n257 = n246 << 30 | n246 >>> 2;
            final int n258 = n254 + (n255 + ((n256 & (n257 ^ n252)) ^ n252));
            final int n259 = n252;
            final int n260 = -1894007588 + array4[58] + (n258 << 5 | n258 >>> 27);
            final int n261 = n253 ^ n257;
            final int n262 = n248 << 30 | n248 >>> 2;
            final int n263 = n259 + (n260 + ((n261 & (n262 ^ n257)) ^ n257));
            final int n264 = n257;
            final int n265 = -1894007588 + array4[59] + (n263 << 5 | n263 >>> 27);
            final int n266 = n258 ^ n262;
            final int n267 = n253 << 30 | n253 >>> 2;
            final int n268 = n264 + (n265 + ((n266 & (n267 ^ n262)) ^ n262));
            final int n269 = n258 << 30 | n258 >>> 2;
            final int n270 = n262 + (-899497514 + array4[60] + (n268 << 5 | n268 >>> 27) + (n263 ^ n269 ^ n267));
            final int n271 = n267;
            final int n272 = -899497514 + array4[61] + (n270 << 5 | n270 >>> 27);
            final int n273 = n268;
            final int n274 = n263 << 30 | n263 >>> 2;
            final int n275 = n271 + (n272 + (n273 ^ n274 ^ n269));
            final int n276 = n269;
            final int n277 = -899497514 + array4[62] + (n275 << 5 | n275 >>> 27);
            final int n278 = n270;
            final int n279 = n268 << 30 | n268 >>> 2;
            final int n280 = n276 + (n277 + (n278 ^ n279 ^ n274));
            final int n281 = n274;
            final int n282 = -899497514 + array4[63] + (n280 << 5 | n280 >>> 27);
            final int n283 = n275;
            final int n284 = n270 << 30 | n270 >>> 2;
            final int n285 = n281 + (n282 + (n283 ^ n284 ^ n279));
            final int n286 = n279;
            final int n287 = -899497514 + array4[64] + (n285 << 5 | n285 >>> 27);
            final int n288 = n280;
            final int n289 = n275 << 30 | n275 >>> 2;
            final int n290 = n286 + (n287 + (n288 ^ n289 ^ n284));
            final int n291 = n280 << 30 | n280 >>> 2;
            final int n292 = n284 + (-899497514 + array4[65] + (n290 << 5 | n290 >>> 27) + (n285 ^ n291 ^ n289));
            final int n293 = n289;
            final int n294 = -899497514 + array4[66] + (n292 << 5 | n292 >>> 27);
            final int n295 = n290;
            final int n296 = n285 << 30 | n285 >>> 2;
            final int n297 = n293 + (n294 + (n295 ^ n296 ^ n291));
            final int n298 = n291;
            final int n299 = -899497514 + array4[67] + (n297 << 5 | n297 >>> 27);
            final int n300 = n292;
            final int n301 = n290 << 30 | n290 >>> 2;
            final int n302 = n298 + (n299 + (n300 ^ n301 ^ n296));
            final int n303 = n296;
            final int n304 = -899497514 + array4[68] + (n302 << 5 | n302 >>> 27);
            final int n305 = n297;
            final int n306 = n292 << 30 | n292 >>> 2;
            final int n307 = n303 + (n304 + (n305 ^ n306 ^ n301));
            final int n308 = n301;
            final int n309 = -899497514 + array4[69] + (n307 << 5 | n307 >>> 27);
            final int n310 = n302;
            final int n311 = n297 << 30 | n297 >>> 2;
            final int n312 = n308 + (n309 + (n310 ^ n311 ^ n306));
            final int n313 = n302 << 30 | n302 >>> 2;
            final int n314 = n306 + (-899497514 + array4[70] + (n312 << 5 | n312 >>> 27) + (n307 ^ n313 ^ n311));
            final int n315 = n311;
            final int n316 = -899497514 + array4[71] + (n314 << 5 | n314 >>> 27);
            final int n317 = n312;
            final int n318 = n307 << 30 | n307 >>> 2;
            final int n319 = n315 + (n316 + (n317 ^ n318 ^ n313));
            final int n320 = n313;
            final int n321 = -899497514 + array4[72] + (n319 << 5 | n319 >>> 27);
            final int n322 = n314;
            final int n323 = n312 << 30 | n312 >>> 2;
            final int n324 = n320 + (n321 + (n322 ^ n323 ^ n318));
            final int n325 = n318;
            final int n326 = -899497514 + array4[73] + (n324 << 5 | n324 >>> 27);
            final int n327 = n319;
            final int n328 = n314 << 30 | n314 >>> 2;
            final int n329 = n325 + (n326 + (n327 ^ n328 ^ n323));
            final int n330 = n323;
            final int n331 = -899497514 + array4[74] + (n329 << 5 | n329 >>> 27);
            final int n332 = n324;
            final int n333 = n319 << 30 | n319 >>> 2;
            final int n334 = n330 + (n331 + (n332 ^ n333 ^ n328));
            final int n335 = n324 << 30 | n324 >>> 2;
            final int n336 = n328 + (-899497514 + array4[75] + (n334 << 5 | n334 >>> 27) + (n329 ^ n335 ^ n333));
            final int n337 = n333;
            final int n338 = -899497514 + array4[76] + (n336 << 5 | n336 >>> 27);
            final int n339 = n334;
            final int n340 = n329 << 30 | n329 >>> 2;
            final int n341 = n337 + (n338 + (n339 ^ n340 ^ n335));
            final int n342 = n335;
            final int n343 = -899497514 + array4[77] + (n341 << 5 | n341 >>> 27);
            final int n344 = n336;
            final int n345 = n334 << 30 | n334 >>> 2;
            final int n346 = n342 + (n343 + (n344 ^ n345 ^ n340));
            final int n347 = n340;
            final int n348 = -899497514 + array4[78] + (n346 << 5 | n346 >>> 27);
            final int n349 = n341;
            final int n350 = n336 << 30 | n336 >>> 2;
            final int n351 = n347 + (n348 + (n349 ^ n350 ^ n345));
            final int n352 = n345;
            final int n353 = -899497514 + array4[79] + (n351 << 5 | n351 >>> 27);
            final int n354 = n346;
            final int n355 = n341 << 30 | n341 >>> 2;
            final int n356 = n352 + (n353 + (n354 ^ n355 ^ n350));
            final int n357 = n346 << 30 | n346 >>> 2;
            n5 = (n6 = n5 + n356);
            n7 = (n8 = n7 + n351);
            n9 = (n10 = n9 + n357);
            n11 = (n12 = n11 + n355);
            n13 = (n14 = n13 + n350);
        }
    }
    
    protected static void rsa(final BigInteger[] array, final boolean b, final int n, byte[] byteArray, final byte[] array2, int n2, int n3) {
        final BigInteger bigInteger = new BigInteger(1, byteArray);
        BigInteger bigInteger2;
        if (b) {
            if (array[3].bitLength() == 0) {
                bigInteger2 = bigInteger.modPow(array[2], array[0]);
            }
            else {
                if (array.length == 2) {
                    throw new CL3Exception(-2147483625);
                }
                final BigInteger modPow = bigInteger.remainder(array[3]).modPow(array[5], array[3]);
                final BigInteger modPow2 = bigInteger.remainder(array[4]).modPow(array[6], array[4]);
                bigInteger2 = modPow.add(array[3]).subtract(modPow2).multiply(array[7]).remainder(array[3]).multiply(array[4]).add(modPow2);
            }
            if ((n & 0x40) != 0x0) {
                final BigInteger subtract = array[0].subtract(bigInteger2);
                if (subtract.compareTo(bigInteger2) <= 0) {
                    bigInteger2 = subtract;
                }
            }
        }
        else {
            bigInteger2 = bigInteger.modPow(array[1], array[0]);
            if ((n & 0x40) != 0x0 && (bigInteger2.intValue() & 0xF) != 0x6) {
                bigInteger2 = array[0].subtract(bigInteger2);
            }
        }
        byteArray = bigInteger2.toByteArray();
        n3 = byteArray.length - n3;
        if (n3 < 0) {
            do {
                array2[n2++] = 0;
            } while (++n3 < 0);
        }
        System.arraycopy(byteArray, n3, array2, n2, byteArray.length - n3);
    }
    
    protected static void MGF1(final byte[] array, int n, int n2, int n3, int n4) {
        if (n2 > 5120) {
            throw new CL3Exception(-2147483625);
        }
        final CL3 shaInit = shaInit(null);
        if (n4 >= 64) {
            final CL3 cl3 = shaInit;
            final int n5 = n3;
            final int n6 = n4;
            final int n7 = n4 % 64;
            sha(cl3, array, n5, n6 - n7, null, 0);
            n3 += n4 - n7;
            n4 = n7;
        }
        final int n8 = n3;
        final byte[] array2 = new byte[84];
        System.arraycopy(array, n8, array2, 0, n4);
        for (int i = 0; i < 3; ++i) {
            array2[n4++] = 0;
            if (n4 == 64) {
                sha(shaInit, array2, 0, 64, null, 0);
                n4 = 0;
            }
        }
        if (n2 > 0) {
            array2[n4] = -1;
        Block_6:
            while (true) {
                final byte[] array3 = array2;
                final int n9 = n4;
                ++array3[n9];
                sha(shaInit, array2, 0, n4 + 1, array2, 64);
                for (int j = 64; j < 84; ++j) {
                    final int n10 = n++;
                    array[n10] ^= array2[j];
                    if (--n2 == 0) {
                        break Block_6;
                    }
                }
            }
        }
    }
    
    static final byte[] digest(final int n, final int n2, final byte[] array, final int n3, final int n4, byte[] array2, int n5) {
        final int n6 = 1;
        final int n7 = n & 0x7;
        if ((n2 & n6 << n7) == 0x0) {
            byte b = CL3.HASH_DS[n7];
            Label_0103: {
                if ((n & 0x4000) != 0x0) {
                    final byte b2 = CL3.DIGEST_INFOS[n7];
                    if (b2 != 0) {
                        if (array2 == null) {
                            final byte b3 = b;
                            b = CL3.DIGEST_INFOS[b2];
                            array2 = new byte[b3 + b];
                        }
                        System.arraycopy(CL3.DIGEST_INFOS, b2 + 1, array2, n5, b);
                        n5 += b;
                        break Label_0103;
                    }
                }
                if (array2 == null) {
                    array2 = new byte[b];
                }
            }
            switch (n7) {
                case 3: {
                    sha(null, array, n3, n4, array2, n5);
                    break;
                }
                case 2: {
                    md5(null, array, n3, n4, array2, n5);
                    break;
                }
                default: {
                    throw new CL3Exception(-2147483645);
                }
            }
            return array2;
        }
        throw new CL3Exception(-2147483645);
    }
    
    static void padISO9796(final byte[] array, final int n, final int n2, int n3) {
        int n4 = -1;
        final int n5 = n - 1;
        int n6 = -n;
        while (++n6 < 0) {
            if (n4 < 0) {
                n4 = (array[n5 + n6 / 2 % n2] & 0xFF);
            }
            if ((n6 & 0x1) != 0x0) {
                array[n5 + n6] = (byte)((2064737499334935870L >> (n4 << 2 & 0x3C) & 0xFL) | (2064737499334935870L >> (n4 >> 2 & 0x3C) & 0xFL) << 4);
            }
            else {
                array[n5 + n6] = (byte)n4;
                n4 = -1;
            }
        }
        final int n7 = n - 2 * n2;
        array[n7] ^= 0x1;
        n3 = (n3 - 1) % 8;
        if (n3 > 0) {
            final int n8 = 0;
            array[n8] &= (byte)((1 << n3) - 1);
        }
        final int n9 = 0;
        array[n9] |= (byte)(1 << (n3 + 7) % 8);
        array[n5] = (byte)(array[n5] << 4 | 0x6);
    }
    
    public static boolean rsaVerify(final CL3 cl3, final int n, final Object o, byte[] digest, int n2, int length, final byte[] array, int n3, int n4) {
        final BigInteger[] array2 = (BigInteger[])cl3.obj;
        final int n5 = (array2[0].bitLength() + 7) / 8;
        if (n5 != n4) {
            return false;
        }
        final int n6 = n3;
        final byte[] array3 = new byte[n5];
        System.arraycopy(array, n6, array3, 0, n4);
        final BigInteger[] array4 = array2;
        final boolean b = false;
        final byte[] array5 = array3;
        final byte[] array6 = array3;
        n3 = 0;
        final int n7 = 0;
        final int n8 = n5;
        n4 = n5;
        rsa(array4, b, n, array5, array6, n7, n8);
        if ((n & 0x1000) != 0x0) {
            digest = digest(n, 0, digest, n2, length, null, 0);
            n2 = 0;
            length = digest.length;
        }
        final int n9 = n & 0xE0;
        if (n9 != 32) {
            if (n9 == 128) {
                final byte b2 = CL3.HASH_DS[n & 0x7];
                if (b2 >= 0) {
                    final int n10 = n5 - b2 - 1;
                    MGF1(array3, 0, n10, n10, b2);
                    final byte[] array7 = array3;
                    final int n11 = 0;
                    array7[n11] &= (byte)((1 << (array2[0].bitLength() - 1) % 8) - 1);
                    byte b3;
                    for (b3 = 0; b3 < n5 && array3[b3] == 0; ++b3) {}
                    if (b3 == n5 || array3[b3++] != 1 || array3[n5 - 1] != -68) {
                        return false;
                    }
                    final int n12 = n5 - b3 - 1 - b2;
                    final byte[] array8 = new byte[8 + length + n12];
                    System.arraycopy(digest, n2, array8, 8, length);
                    System.arraycopy(array3, b3, array8, 8 + length, n12);
                    digest(n, 0, array8, 0, array8.length, array3, 0);
                    return cmp(array3, 0, array3, n5 - b2 - 1, b2);
                }
            }
            else if (n9 == 64) {
                final int bitLength = array2[0].bitLength();
                if (length * 16 <= bitLength + 4) {
                    final byte[] array9 = digest;
                    final int n13 = n2;
                    digest = new byte[n5];
                    System.arraycopy(array9, n13, digest, n5 - length, length);
                    padISO9796(digest, n5, length, bitLength);
                    length = n5;
                    return n4 == length && cmp(array3, n3, digest, n2, length);
                }
            }
            else if (n9 == 0) {
                for (int i = n5 - length - 1; i >= 0; --i) {
                    if (array3[i] != 0) {
                        return false;
                    }
                }
                final int n14 = n3;
                final byte b4 = (byte)n5;
                final int n15 = length;
                n4 = length;
                n3 = n14 + (b4 - n15);
                return n4 == length && cmp(array3, n3, digest, n2, length);
            }
            throw new CL3Exception(-2147483645);
        }
        byte b5;
        for (b5 = 2; b5 < n5 && array3[b5] == -1; ++b5) {
            if (array3[b5] != -1) {
                return false;
            }
        }
        if (array3[0] != 0 || array3[1] != 1 || b5 == n5 || array3[b5] != 0 || ++b5 < 11) {
            return false;
        }
        n3 = b5;
        n4 = n5 - b5;
        final int n16 = n & 0x7;
        if (n16 != 0) {
            final byte b6 = CL3.DIGEST_INFOS[n16];
            if (b6 != 0) {
                final byte b7 = CL3.DIGEST_INFOS[b6];
                if (b7 + CL3.HASH_DS[n16] != n4 || !cmp(CL3.DIGEST_INFOS, b6 + 1, array3, n3, b7)) {
                    return false;
                }
                n3 += b7;
                n4 -= b7;
            }
        }
        return n4 == length && cmp(array3, n3, digest, n2, length);
    }
    
    private static BigInteger findPrime(final BigInteger bigInteger, final boolean b) {
        final BigInteger value = BigInteger.valueOf(1);
        BigInteger.valueOf(2);
        if (CL3.Pi == null) {
            smallPrimes();
        }
        final int[] array = new int[512];
        for (int i = 0; i < 512; ++i) {
            array[i] = bigInteger.remainder(BigInteger.valueOf(CL3.Pi[i])).intValue();
        }
        int n = -2;
    outer:
        while (true) {
            n += 2;
            for (int j = 0; j < 512; ++j) {
                if ((array[j] + n) % CL3.Pi[j] == 0 || b && (2 * (array[j] + n) + 1) % CL3.Pi[j] == 0) {
                    continue outer;
                }
            }
            final BigInteger add = bigInteger.add(BigInteger.valueOf(n));
            final BigInteger bigInteger2 = b ? add.shiftLeft(1).add(value) : add;
            final int n2 = (add.bitLength() < 512) ? 80 : 12;
            if (isProbablePrime(bigInteger2, n2) && (bigInteger2 == add || isProbablePrime(add, n2))) {
                return bigInteger2;
            }
        }
    }
    
    public static CL3 rsaKeyGen(final int n, final byte[] array, final Random random) {
        if (n % 16 != 0) {
            throw new CL3Exception(-2147483645);
        }
        final BigInteger[] array2 = new BigInteger[8];
        final BigInteger value = BigInteger.valueOf(1);
        final int n2 = n / 16;
        final byte[] array3 = new byte[n2];
        final BigInteger bigInteger = (array == null) ? BigInteger.valueOf(65537) : new BigInteger(1, array);
        BigInteger bigInteger2 = null;
        long n3 = -73301893889L;
        int n4 = -1;
        BigInteger prime;
        while (true) {
            if (random == null) {
                rng(null, array3, 0, n2);
            }
            else {
                random.nextBytes(array3);
            }
            if (n4 < 0) {
                n4 = (array3[0] >> 2 & 0x3C);
            }
            array3[0] = (byte)((array3[0] & 0xF) + (n3 >> n4 << 4));
            final byte[] array4 = array3;
            final int n5 = n2 - 1;
            array4[n5] |= 0x1;
            prime = findPrime(new BigInteger(1, array3), false);
            if (prime.bitLength() <= n2 << 3) {
                if (!bigInteger.gcd(prime.subtract(value)).equals(value)) {
                    continue;
                }
                if (bigInteger2 == null) {
                    bigInteger2 = prime;
                    n3 = -7296712466775684130L;
                }
                else {
                    final BigInteger[] array5 = array2;
                    final int n6 = 0;
                    final BigInteger multiply = bigInteger2.multiply(prime);
                    array5[n6] = multiply;
                    if (multiply.bitLength() == n) {
                        break;
                    }
                    continue;
                }
            }
        }
        final BigInteger modInverse = bigInteger.modInverse(bigInteger2.subtract(value).multiply(prime.subtract(value)));
        array2[1] = bigInteger;
        array2[2] = modInverse;
        array2[3] = bigInteger2;
        array2[4] = prime;
        array2[5] = modInverse.remainder(bigInteger2.subtract(value));
        array2[6] = modInverse.remainder(prime.subtract(value));
        array2[7] = prime.modInverse(bigInteger2);
        return new CL3(array2, 6);
    }
    
    public static byte[][] exportRSAKeyMaterial(final CL3 cl3) {
        if (cl3.type != 6) {
            throw new CL3Exception();
        }
        final byte[][] array = new byte[2][];
        final BigInteger[] array2 = (BigInteger[])cl3.obj;
        array[0] = array2[3].toByteArray();
        array[1] = array2[4].toByteArray();
        return array;
    }
    
    public static void smallPrimes() {
        final int[] array = new int[512];
        final int[] pi = new int[512];
        int n = 3;
        int i = 0;
        while (i < 512) {
            boolean b = true;
            for (int j = 0; j < i; ++j) {
                if ((array[j] = (array[j] + 2) % pi[j]) == 0) {
                    b = false;
                }
            }
            if (b) {
                pi[i++] = n;
            }
            n += 2;
        }
        CL3.Pi = pi;
    }
    
    protected static boolean isProbablePrime(final BigInteger bigInteger, int n) {
        final BigInteger value = BigInteger.valueOf(1);
        final BigInteger subtract = bigInteger.subtract(value);
        final int n2 = (bigInteger.bitLength() + 7) / 8;
        final byte[] array = new byte[n2];
        n = ((n < 2) ? 1 : ((n + 1) / 2));
        BigInteger bigInteger2 = bigInteger.subtract(value);
        final int lowestSetBit = bigInteger2.getLowestSetBit();
        if (lowestSetBit < 1) {
            throw new CL3Exception(-2147483645);
        }
        if (lowestSetBit > 0) {
            bigInteger2 = bigInteger2.shiftRight(lowestSetBit);
        }
    Label_0200:
        while (--n >= 0) {
            BigInteger remainder;
            do {
                rng(null, array, 0, n2);
                remainder = new BigInteger(1, array).remainder(bigInteger);
            } while (remainder.compareTo(value) <= 0);
            BigInteger bigInteger3 = remainder.modPow(bigInteger2, bigInteger);
            int n3 = 0;
            while (!bigInteger3.equals(value)) {
                if (bigInteger3.equals(subtract)) {
                    continue Label_0200;
                }
                if (++n3 >= lowestSetBit) {
                    return false;
                }
                bigInteger3 = bigInteger3.multiply(bigInteger3).remainder(bigInteger);
            }
            if (n3 == 0) {
                continue;
            }
            return false;
        }
        return true;
    }
    
    public static int rsaSign(final CL3 cl3, final int n, final Object o, byte[] array, int n2, int n3, final byte[] array2, final int n4) {
        final BigInteger[] array3 = (BigInteger[])cl3.obj;
        final int n5 = (array3[0].bitLength() + 7) / 8;
        final byte[] array4 = new byte[n5];
        if (n5 >= 64) {
            if ((n & 0x1000) != 0x0) {
                final int n6 = 0;
                final byte[] array5 = array;
                final int n7 = n2;
                final int n8 = n3;
                final byte[] array6 = array4;
                final int n9 = n5;
                n3 = CL3.HASH_DS[n & 0x7];
                digest(n, n6, array5, n7, n8, array6, n9 - n3);
                array = array4;
                n2 = n5 - n3;
            }
            if (array != array4) {
                final byte[] array7 = array;
                final int n10 = n2;
                final byte[] array8 = array4;
                n2 = n5 - n3;
                System.arraycopy(array7, n10, array8, n2, n3);
            }
            final int n11 = n & 0xE0;
            if (n11 == 32) {
                final int n12 = n & 0x7;
                if (n12 != 0) {
                    if (n3 == 0) {
                        throw new CL3Exception(-2147483645);
                    }
                    if (CL3.HASH_DS[n12] != n3) {
                        throw new CL3Exception(-2147483645);
                    }
                    final byte b = CL3.DIGEST_INFOS[n12];
                    if (b != 0) {
                        final byte b2 = CL3.DIGEST_INFOS[b];
                        final byte[] digest_INFOS = CL3.DIGEST_INFOS;
                        final int n13 = b + 1;
                        final byte[] array9 = array4;
                        n2 -= b2;
                        System.arraycopy(digest_INFOS, n13, array9, n2, b2);
                    }
                }
                if (n2 < 11) {
                    throw new CL3Exception(-2147483640);
                }
                array4[1] = 1;
                array4[--n2] = 0;
                while (--n2 > 1) {
                    array4[n2] = -1;
                }
            }
            else if (n11 == 128) {
                final byte[] array10 = new byte[20];
                int length;
                if ((n & 0x2000) != 0x0) {
                    final CL3 cl4 = null;
                    final byte[] array11 = array10;
                    final int n14 = 0;
                    length = array10.length;
                    rng(cl4, array11, n14, length);
                }
                else {
                    length = 0;
                }
                if (8 + n3 + length > n5) {
                    throw new CL3Exception(-2147483645);
                }
                for (int i = 0; i < 8; ++i) {
                    array4[i] = 0;
                }
                System.arraycopy(array4, n2, array4, 8, n3);
                System.arraycopy(array10, 0, array4, 8 + n3, length);
                final int n15 = 8 + n3 + length;
                final int n16 = 6;
                final byte[] array12 = array4;
                final int n17 = 0;
                final int n18 = n15;
                final byte[] array13 = array4;
                final int n19 = n5 - 1 - CL3.HASH_DS[n & 0x7];
                digest(n, n16, array12, n17, n18, array13, n19);
                array4[n5 - 1] = -68;
                final byte[] array14 = array10;
                final int n20 = 0;
                final byte[] array15 = array4;
                int n21 = n19 - length;
                System.arraycopy(array14, n20, array15, n21, length);
                array4[--n21] = 1;
                while (--n21 >= 0) {
                    array4[n21] = 0;
                }
                MGF1(array4, 0, n19, n19, n5 - n19 - 1);
                final byte[] array16 = array4;
                final int n22 = 0;
                array16[n22] &= (byte)((1 << (array3[0].bitLength() - 1) % 8) - 1);
            }
            else if (n11 == 64) {
                final int bitLength = array3[0].bitLength();
                if (n3 * 16 > bitLength + 4) {
                    throw new CL3Exception(-2147483645);
                }
                padISO9796(array4, n5, n3, bitLength);
            }
            else if (n11 != 0) {
                throw new CL3Exception(-2147483645);
            }
            rsa(array3, true, n, array4, array2, n4, n5);
            return n5;
        }
        throw new CL3Exception(-2147483645);
    }
    
    public static int rsaDecrypt(final CL3 cl3, final int n, final Object o, final byte[] array, int n2, final int n3, final byte[] array2, final int n4) {
        final BigInteger[] array3 = (BigInteger[])cl3.obj;
        final int n5 = (array3[0].bitLength() + 7) / 8;
        final byte[] array4 = new byte[n5];
        final int n6 = n & 0xE0;
        if (n6 == n && n3 == n5) {
            if (n5 >= 64) {
                System.arraycopy(array, n2, array4, 0, n3);
                rsa(array3, true, 0, array4, array4, 0, n5);
                if (n6 == 32) {
                    for (n2 = 2; n2 < n5 && array4[n2] != 0; ++n2) {}
                    if (array4[0] != 0 || array4[1] != 2 || n6 == n5 || ++n2 < 11) {
                        throw new CL3Exception(-2147483643);
                    }
                }
                else if (n6 == 96) {
                    final byte[] array5 = new byte[20];
                    MGF1(array4, 1, 20, 21, n5 - 21);
                    MGF1(array4, 21, n5 - 21, 1, 20);
                    sha(null, array5, 0, 0, array5, 0);
                    for (n2 = 41; n2 < n5 && array4[n2] == 0; ++n2) {}
                    if (!cmp(array4, 21, array5, 0, 20) || n2 == n5 || array4[n2++] != 1 || array4[0] != 0) {
                        throw new CL3Exception(-2147483643);
                    }
                }
                else {
                    if (n6 != 0) {
                        throw new CL3Exception(-2147483645);
                    }
                    for (n2 = 0; n2 < n5 && array4[n2] == 0; ++n2) {}
                }
                System.arraycopy(array4, n2, array2, n4, n5 - n2);
                final int n7 = n4 + n5 - 1;
                array2[n7] = array2[n7];
                return n5 - n2;
            }
        }
        throw new CL3Exception(-2147483645);
    }
}
