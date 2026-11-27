/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.security.provider;

import java.io.OutputStream;

public class MD5OutputStream
extends OutputStream
implements Cloneable {
    static final int A = 1732584193;
    static final int B = -271733879;
    static final int C = -1732584194;
    static final int D = 271733878;
    static final int S11 = 7;
    static final int S12 = 12;
    static final int S13 = 17;
    static final int S14 = 22;
    static final int S21 = 5;
    static final int S22 = 9;
    static final int S23 = 14;
    static final int S24 = 20;
    static final int S31 = 4;
    static final int S32 = 11;
    static final int S33 = 16;
    static final int S34 = 23;
    static final int S41 = 6;
    static final int S42 = 10;
    static final int S43 = 15;
    static final int S44 = 21;
    static final int BlockSizeInBytes = 64;
    static final int BlockSizeInWords = 16;
    static final int ShyBlockSizeInBytes = 56;
    static final int HashSizeInBytes = 16;
    private byte[] BBuffer;
    private int bytesToProcess = 0;
    private int bytesProcessed = 0;
    private int[] ABCD;

    public MD5OutputStream() {
        this.initialize();
        this.reset();
    }

    public MD5OutputStream(byte[] byArray) {
        this();
        if (byArray.length < 16) {
            throw new IllegalArgumentException();
        }
        int n = 0;
        while (n < 4) {
            this.ABCD[n] = 0;
            int n2 = 0;
            while (n2 < 4) {
                int n3 = n;
                this.ABCD[n3] = this.ABCD[n3] + ((byArray[4 * n + n2] & 0xFF) << 8 * (3 - n2));
                ++n2;
            }
            ++n;
        }
    }

    public int[] getHash() {
        return this.getHash(true);
    }

    public int[] getHash(boolean bl) {
        if (bl) {
            this.padBuffer();
            this.processBuffer();
        }
        int[] nArray = (int[])this.ABCD.clone();
        this.reset();
        return nArray;
    }

    public byte[] getHashAsBytes() {
        return this.getHashAsBytes(true);
    }

    public byte[] getHashAsBytes(boolean bl) {
        byte[] byArray = new byte[16];
        if (bl) {
            this.padBuffer();
            this.processBuffer();
        }
        int n = 0;
        while (n < 4) {
            byArray[n << 2] = (byte)(this.ABCD[n] & 0xFF);
            byArray[(n << 2) + 1] = (byte)(this.ABCD[n] >>> 8 & 0xFF);
            byArray[(n << 2) + 2] = (byte)(this.ABCD[n] >>> 16 & 0xFF);
            byArray[(n << 2) + 3] = (byte)(this.ABCD[n] >>> 24 & 0xFF);
            ++n;
        }
        this.reset();
        return byArray;
    }

    public Object clone() throws CloneNotSupportedException {
        MD5OutputStream mD5OutputStream = (MD5OutputStream)super.clone();
        mD5OutputStream.ABCD = (int[])this.ABCD.clone();
        mD5OutputStream.BBuffer = (byte[])this.BBuffer.clone();
        return mD5OutputStream;
    }

    private void initialize() {
        this.BBuffer = new byte[64];
        this.ABCD = new int[4];
    }

    public void reset() {
        this.ABCD[0] = 1732584193;
        this.ABCD[1] = -271733879;
        this.ABCD[2] = -1732584194;
        this.ABCD[3] = 271733878;
        this.bytesProcessed = 0;
        this.bytesToProcess = 0;
    }

    public void write(byte[] byArray, int n, int n2) {
        int n3 = 64 - this.bytesToProcess;
        if (n2 < n3) {
            this.copyToInternalBuffer(byArray, n, n2);
            return;
        }
        this.copyToInternalBuffer(byArray, n, n3);
        int n4 = n2 - n3;
        this.processBuffer();
        int n5 = n + n3;
        while (n4 >= 64) {
            this.copyToInternalBuffer(byArray, n5, 64);
            n4 -= 64;
            this.processBuffer();
            n5 += 64;
        }
        if (n4 > 0) {
            this.copyToInternalBuffer(byArray, n5, n4);
        }
    }

    public void write(int n) {
        this.write(new byte[]{(byte)n}, 0, 1);
    }

    private void copyToInternalBuffer(byte[] byArray, int n, int n2) {
        int n3 = n;
        int n4 = this.bytesToProcess;
        while (n4 < this.bytesToProcess + n2) {
            this.BBuffer[n4] = byArray[n3];
            ++n3;
            ++n4;
        }
        this.bytesToProcess += n2;
    }

    private void padBuffer() {
        int n;
        this.BBuffer[this.bytesToProcess] = -128;
        int n2 = this.bytesToProcess + 1;
        while (n2 < 64) {
            this.BBuffer[n2] = 0;
            ++n2;
        }
        long l = this.bytesToProcess + this.bytesProcessed << 3;
        if (this.bytesToProcess >= 56) {
            this.processBuffer();
            n = 0;
            while (n < 64) {
                this.BBuffer[n] = 0;
                ++n;
            }
        }
        n = 1;
        while (n < 9) {
            this.BBuffer[64 - (9 - n)] = (byte)(l & 0xFFL);
            l >>>= 8;
            ++n;
        }
    }

    private void processBuffer() {
        int[] nArray = new int[]{this.ABCD[0]};
        int[] nArray2 = new int[]{this.ABCD[1]};
        int[] nArray3 = new int[]{this.ABCD[2]};
        int[] nArray4 = new int[]{this.ABCD[3]};
        int[] nArray5 = new int[16];
        int n = 0;
        while (n < 16) {
            nArray5[n] = this.BBuffer[4 * n] & 0xFF | (this.BBuffer[4 * n + 1] & 0xFF) << 8 | (this.BBuffer[4 * n + 2] & 0xFF) << 16 | (this.BBuffer[4 * n + 3] & 0xFF) << 24;
            ++n;
        }
        this.FF(nArray, nArray2, nArray3, nArray4, nArray5[0], 7, -680876936);
        this.FF(nArray4, nArray, nArray2, nArray3, nArray5[1], 12, -389564586);
        this.FF(nArray3, nArray4, nArray, nArray2, nArray5[2], 17, 606105819);
        this.FF(nArray2, nArray3, nArray4, nArray, nArray5[3], 22, -1044525330);
        this.FF(nArray, nArray2, nArray3, nArray4, nArray5[4], 7, -176418897);
        this.FF(nArray4, nArray, nArray2, nArray3, nArray5[5], 12, 1200080426);
        this.FF(nArray3, nArray4, nArray, nArray2, nArray5[6], 17, -1473231341);
        this.FF(nArray2, nArray3, nArray4, nArray, nArray5[7], 22, -45705983);
        this.FF(nArray, nArray2, nArray3, nArray4, nArray5[8], 7, 1770035416);
        this.FF(nArray4, nArray, nArray2, nArray3, nArray5[9], 12, -1958414417);
        this.FF(nArray3, nArray4, nArray, nArray2, nArray5[10], 17, -42063);
        this.FF(nArray2, nArray3, nArray4, nArray, nArray5[11], 22, -1990404162);
        this.FF(nArray, nArray2, nArray3, nArray4, nArray5[12], 7, 1804603682);
        this.FF(nArray4, nArray, nArray2, nArray3, nArray5[13], 12, -40341101);
        this.FF(nArray3, nArray4, nArray, nArray2, nArray5[14], 17, -1502002290);
        this.FF(nArray2, nArray3, nArray4, nArray, nArray5[15], 22, 1236535329);
        this.GG(nArray, nArray2, nArray3, nArray4, nArray5[1], 5, -165796510);
        this.GG(nArray4, nArray, nArray2, nArray3, nArray5[6], 9, -1069501632);
        this.GG(nArray3, nArray4, nArray, nArray2, nArray5[11], 14, 643717713);
        this.GG(nArray2, nArray3, nArray4, nArray, nArray5[0], 20, -373897302);
        this.GG(nArray, nArray2, nArray3, nArray4, nArray5[5], 5, -701558691);
        this.GG(nArray4, nArray, nArray2, nArray3, nArray5[10], 9, 38016083);
        this.GG(nArray3, nArray4, nArray, nArray2, nArray5[15], 14, -660478335);
        this.GG(nArray2, nArray3, nArray4, nArray, nArray5[4], 20, -405537848);
        this.GG(nArray, nArray2, nArray3, nArray4, nArray5[9], 5, 568446438);
        this.GG(nArray4, nArray, nArray2, nArray3, nArray5[14], 9, -1019803690);
        this.GG(nArray3, nArray4, nArray, nArray2, nArray5[3], 14, -187363961);
        this.GG(nArray2, nArray3, nArray4, nArray, nArray5[8], 20, 1163531501);
        this.GG(nArray, nArray2, nArray3, nArray4, nArray5[13], 5, -1444681467);
        this.GG(nArray4, nArray, nArray2, nArray3, nArray5[2], 9, -51403784);
        this.GG(nArray3, nArray4, nArray, nArray2, nArray5[7], 14, 1735328473);
        this.GG(nArray2, nArray3, nArray4, nArray, nArray5[12], 20, -1926607734);
        this.HH(nArray, nArray2, nArray3, nArray4, nArray5[5], 4, -378558);
        this.HH(nArray4, nArray, nArray2, nArray3, nArray5[8], 11, -2022574463);
        this.HH(nArray3, nArray4, nArray, nArray2, nArray5[11], 16, 1839030562);
        this.HH(nArray2, nArray3, nArray4, nArray, nArray5[14], 23, -35309556);
        this.HH(nArray, nArray2, nArray3, nArray4, nArray5[1], 4, -1530992060);
        this.HH(nArray4, nArray, nArray2, nArray3, nArray5[4], 11, 1272893353);
        this.HH(nArray3, nArray4, nArray, nArray2, nArray5[7], 16, -155497632);
        this.HH(nArray2, nArray3, nArray4, nArray, nArray5[10], 23, -1094730640);
        this.HH(nArray, nArray2, nArray3, nArray4, nArray5[13], 4, 681279174);
        this.HH(nArray4, nArray, nArray2, nArray3, nArray5[0], 11, -358537222);
        this.HH(nArray3, nArray4, nArray, nArray2, nArray5[3], 16, -722521979);
        this.HH(nArray2, nArray3, nArray4, nArray, nArray5[6], 23, 76029189);
        this.HH(nArray, nArray2, nArray3, nArray4, nArray5[9], 4, -640364487);
        this.HH(nArray4, nArray, nArray2, nArray3, nArray5[12], 11, -421815835);
        this.HH(nArray3, nArray4, nArray, nArray2, nArray5[15], 16, 530742520);
        this.HH(nArray2, nArray3, nArray4, nArray, nArray5[2], 23, -995338651);
        this.II(nArray, nArray2, nArray3, nArray4, nArray5[0], 6, -198630844);
        this.II(nArray4, nArray, nArray2, nArray3, nArray5[7], 10, 1126891415);
        this.II(nArray3, nArray4, nArray, nArray2, nArray5[14], 15, -1416354905);
        this.II(nArray2, nArray3, nArray4, nArray, nArray5[5], 21, -57434055);
        this.II(nArray, nArray2, nArray3, nArray4, nArray5[12], 6, 1700485571);
        this.II(nArray4, nArray, nArray2, nArray3, nArray5[3], 10, -1894986606);
        this.II(nArray3, nArray4, nArray, nArray2, nArray5[10], 15, -1051523);
        this.II(nArray2, nArray3, nArray4, nArray, nArray5[1], 21, -2054922799);
        this.II(nArray, nArray2, nArray3, nArray4, nArray5[8], 6, 1873313359);
        this.II(nArray4, nArray, nArray2, nArray3, nArray5[15], 10, -30611744);
        this.II(nArray3, nArray4, nArray, nArray2, nArray5[6], 15, -1560198380);
        this.II(nArray2, nArray3, nArray4, nArray, nArray5[13], 21, 1309151649);
        this.II(nArray, nArray2, nArray3, nArray4, nArray5[4], 6, -145523070);
        this.II(nArray4, nArray, nArray2, nArray3, nArray5[11], 10, -1120210379);
        this.II(nArray3, nArray4, nArray, nArray2, nArray5[2], 15, 718787259);
        this.II(nArray2, nArray3, nArray4, nArray, nArray5[9], 21, -343485551);
        this.ABCD[0] = this.ABCD[0] + nArray[0];
        this.ABCD[1] = this.ABCD[1] + nArray2[0];
        this.ABCD[2] = this.ABCD[2] + nArray3[0];
        this.ABCD[3] = this.ABCD[3] + nArray4[0];
        this.bytesProcessed += 64;
        this.bytesToProcess = 0;
    }

    void FF(int[] nArray, int[] nArray2, int[] nArray3, int[] nArray4, int n, int n2, int n3) {
        nArray[0] = nArray[0] + (this.F(nArray2[0], nArray3[0], nArray4[0]) + n + n3);
        nArray[0] = this.rotateLeft(nArray[0], n2);
        nArray[0] = nArray[0] + nArray2[0];
    }

    void GG(int[] nArray, int[] nArray2, int[] nArray3, int[] nArray4, int n, int n2, int n3) {
        nArray[0] = nArray[0] + (this.G(nArray2[0], nArray3[0], nArray4[0]) + n + n3);
        nArray[0] = this.rotateLeft(nArray[0], n2);
        nArray[0] = nArray[0] + nArray2[0];
    }

    void HH(int[] nArray, int[] nArray2, int[] nArray3, int[] nArray4, int n, int n2, int n3) {
        nArray[0] = nArray[0] + (this.H(nArray2[0], nArray3[0], nArray4[0]) + n + n3);
        nArray[0] = this.rotateLeft(nArray[0], n2);
        nArray[0] = nArray[0] + nArray2[0];
    }

    void II(int[] nArray, int[] nArray2, int[] nArray3, int[] nArray4, int n, int n2, int n3) {
        nArray[0] = nArray[0] + (this.I(nArray2[0], nArray3[0], nArray4[0]) + n + n3);
        nArray[0] = this.rotateLeft(nArray[0], n2);
        nArray[0] = nArray[0] + nArray2[0];
    }

    int F(int n, int n2, int n3) {
        return n & n2 | ~n & n3;
    }

    int G(int n, int n2, int n3) {
        return n & n3 | n2 & ~n3;
    }

    int H(int n, int n2, int n3) {
        return n ^ n2 ^ n3;
    }

    int I(int n, int n2, int n3) {
        return n2 ^ (n | ~n3);
    }

    int rotateLeft(int n, int n2) {
        return n << n2 | n >>> 32 - n2;
    }
}

