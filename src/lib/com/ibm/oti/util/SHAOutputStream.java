/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.util;

import java.io.OutputStream;

public class SHAOutputStream
extends OutputStream
implements Cloneable {
    private int[] HConstants;
    private int[] WArray;
    private byte[] MArray;
    private long bytesProcessed;
    private int bytesToProcess;
    private byte[] oneByte = new byte[1];
    private static final int K0_19 = 1518500249;
    private static final int K20_39 = 1859775393;
    private static final int K40_59 = -1894007588;
    private static final int K60_79 = -899497514;
    private static final int H0 = 1732584193;
    private static final int H1 = -271733879;
    private static final int H2 = -1732584194;
    private static final int H3 = 271733878;
    private static final int H4 = -1009589776;
    private static final int HConstantsSize = 5;
    private static final int HashSizeInBytes = 20;
    private static final int BlockSizeInBytes = 64;
    private static final int WArraySize = 80;

    public SHAOutputStream() {
        this.initialize();
        this.reset();
    }

    public SHAOutputStream(byte[] byArray) {
        this();
        if (byArray.length < 20) {
            throw new IllegalArgumentException();
        }
        int n = 0;
        while (n < 4) {
            this.HConstants[n] = 0;
            int n2 = 0;
            while (n2 < 4) {
                int n3 = n;
                this.HConstants[n3] = this.HConstants[n3] + ((byArray[4 * n + n2] & 0xFF) << 8 * (3 - n2));
                ++n2;
            }
            ++n;
        }
    }

    public Object clone() throws CloneNotSupportedException {
        SHAOutputStream sHAOutputStream = (SHAOutputStream)super.clone();
        sHAOutputStream.HConstants = (int[])this.HConstants.clone();
        sHAOutputStream.WArray = (int[])this.WArray.clone();
        sHAOutputStream.MArray = (byte[])this.MArray.clone();
        sHAOutputStream.oneByte = (byte[])this.oneByte.clone();
        return sHAOutputStream;
    }

    private void copyToInternalBuffer(byte[] byArray, int n, int n2) {
        int n3 = n;
        int n4 = this.bytesToProcess;
        while (n4 < this.bytesToProcess + n2) {
            this.MArray[n4] = byArray[n3];
            ++n3;
            ++n4;
        }
        this.bytesToProcess += n2;
    }

    public int[] getHash() {
        this.padBuffer();
        this.processBuffer();
        int[] nArray = (int[])this.HConstants.clone();
        this.reset();
        return nArray;
    }

    public byte[] getHashAsBytes() {
        byte[] byArray = new byte[20];
        this.padBuffer();
        this.processBuffer();
        int n = 0;
        while (n < 5) {
            byArray[n << 2] = (byte)(this.HConstants[n] >>> 24 & 0xFF);
            byArray[(n << 2) + 1] = (byte)(this.HConstants[n] >>> 16 & 0xFF);
            byArray[(n << 2) + 2] = (byte)(this.HConstants[n] >>> 8 & 0xFF);
            byArray[(n << 2) + 3] = (byte)(this.HConstants[n] & 0xFF);
            ++n;
        }
        this.reset();
        return byArray;
    }

    public byte[] getHashAsBytes(boolean bl) {
        byte[] byArray = new byte[20];
        if (bl) {
            this.padBuffer();
            this.processBuffer();
        }
        int n = 0;
        while (n < 5) {
            byArray[n << 2] = (byte)(this.HConstants[n] >>> 24 & 0xFF);
            byArray[(n << 2) + 1] = (byte)(this.HConstants[n] >>> 16 & 0xFF);
            byArray[(n << 2) + 2] = (byte)(this.HConstants[n] >>> 8 & 0xFF);
            byArray[(n << 2) + 3] = (byte)(this.HConstants[n] & 0xFF);
            ++n;
        }
        this.reset();
        return byArray;
    }

    private void initialize() {
        this.HConstants = new int[5];
        this.MArray = new byte[64];
        this.WArray = new int[80];
    }

    private void padBuffer() {
        this.MArray[this.bytesToProcess] = -128;
        int n = this.bytesToProcess + 1;
        while (n < 64) {
            this.MArray[n] = 0;
            ++n;
        }
        long l = ((long)this.bytesToProcess + this.bytesProcessed) * 8L;
        if (this.bytesToProcess + 9 > 64) {
            this.processBuffer();
            n = 0;
            while (n < 64) {
                this.MArray[n] = 0;
                ++n;
            }
        }
        n = 1;
        while (n < 9) {
            this.MArray[64 - n] = (byte)(l & 0xFFL);
            l >>>= 8;
            ++n;
        }
    }

   	private void processBuffer() {
   		int A; // A variable, from spec
   		int B; // B variable, from spec
   		int C; // C variable, from spec
   		int D; // D variable, from spec
   		int E; // E variable, from spec
   		int temp; // TEMP, from spec
   		int t; // t, for iteration, from spec
   
   		for (t = 0; t <= 15; t++) { // step a, page 7 of spec. Here we convert 4
   			// bytes into 1 word, 16 times
   			WArray[t] = (MArray[4 * t] & 0xff) << 24
   					| ((MArray[4 * t + 1] & 0xff) << 16)
   					| ((MArray[4 * t + 2] & 0xff) << 8)
   					| (MArray[4 * t + 3] & 0xff);
   		}
   		for (t = 16; t <= 79; t++) { // step b, page 7 of spec
   			temp = (WArray[t - 3] ^ WArray[t - 8] ^ WArray[t - 14] ^ WArray[t - 16]);
   			temp = (temp << 1) | (temp >>> (32 - 1)); // element , Circular
   			// Shift Left by 1
   			WArray[t] = temp;
   		}
   
   		// step c, page 7 of spec
   		A = HConstants[0];
   		B = HConstants[1];
   		C = HConstants[2];
   		D = HConstants[3];
   		E = HConstants[4];
   
   		// step d, page 8 of spec
   		for (t = 0; t <= 19; t++) {
   			temp = (A << 5) | (A >>> (32 - 5)); // A , Circular Shift Left by 5
   			temp = temp + E + WArray[t] + K0_19;
   			temp = temp + ((B & C) | (~B & D));
   			E = D;
   			D = C;
   			C = (B << 30) | (B >>> (32 - 30)); // B , Circular Shift Left by 30
   			B = A;
   			A = temp;
   		}
   		for (t = 20; t <= 39; t++) {
   			temp = (A << 5) | (A >>> (32 - 5)); // A , Circular Shift Left by 5
   			temp = temp + E + WArray[t] + K20_39;
   			temp = temp + (B ^ C ^ D);
   			E = D;
   			D = C;
   			C = (B << 30) | (B >>> (32 - 30)); // B , Circular Shift Left by 30
   			B = A;
   			A = temp;
   		}
   		for (t = 40; t <= 59; t++) {
   			temp = (A << 5) | (A >>> (32 - 5)); // A , Circular Shift Left by 5
   			temp = temp + E + WArray[t] + K40_59;
   			temp = temp + ((B & C) | (B & D) | (C & D));
   			E = D;
   			D = C;
   			C = (B << 30) | (B >>> (32 - 30)); // B , Circular Shift Left by 30
   			B = A;
   			A = temp;
   		}
   		for (t = 60; t <= 79; t++) {
   			temp = (A << 5) | (A >>> (32 - 5)); // A , Circular Shift Left by 5
   			temp = temp + E + WArray[t] + K60_79;
   			temp = temp + (B ^ C ^ D);
   			E = D;
   			D = C;
   			C = (B << 30) | (B >>> (32 - 30)); // B , Circular Shift Left by 30
   			B = A;
   			A = temp;
   		}
   
   		// step e, page 8 of spec
   		HConstants[0] = HConstants[0] + A;
   		HConstants[1] = HConstants[1] + B;
   		HConstants[2] = HConstants[2] + C;
   		HConstants[3] = HConstants[3] + D;
   		HConstants[4] = HConstants[4] + E;
   		// Update number of bytes actually processed
   		bytesProcessed = bytesProcessed + BlockSizeInBytes;
   		bytesToProcess = 0; // No pending bytes in the block
   
   	}

    public void reset() {
        this.HConstants[0] = 1732584193;
        this.HConstants[1] = -271733879;
        this.HConstants[2] = -1732584194;
        this.HConstants[3] = 271733878;
        this.HConstants[4] = -1009589776;
        this.bytesProcessed = 0L;
        this.bytesToProcess = 0;
    }

    public String toString() {
        return String.valueOf(this.getClass().getName()) + ':' + SHAOutputStream.toStringBlock(this.getHashAsBytes());
    }

    private static String toStringBlock(byte[] byArray) {
        return SHAOutputStream.toStringBlock(byArray, 0, byArray.length);
    }

    private static String toStringBlock(byte[] byArray, int n, int n2) {
        String string = "0123456789ABCDEF";
        StringBuffer stringBuffer = new StringBuffer();
        int n3 = n;
        while (n3 < n + n2) {
            stringBuffer.append(string.charAt(byArray[n3] >>> 4 & 0xF));
            stringBuffer.append(string.charAt(byArray[n3] & 0xF));
            ++n3;
        }
        return "[" + stringBuffer + "]";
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
        this.oneByte[0] = (byte)n;
        this.write(this.oneByte, 0, 1);
    }
}

