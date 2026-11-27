/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.common;

public class ByteOperations {
    public static int getHiShortUnsigned(int n) {
        return (short)(n >> 16 & 0xFFFF);
    }

    public static int getLoShortUnsigned(int n) {
        return (short)n & 0xFFFF;
    }

    public static int getLoByteUnsigned(int n) {
        return (byte)n & 0xFF;
    }

    public static int getHiByteUnsigned(int n) {
        return n >> 8 & 0xFF;
    }

    public static int makeShort(int n, int n2) {
        int n3 = n2 & 0xFF;
        n3 = n3 << 8 & 0xFF00;
        return (short)(n3 |= n & 0xFF);
    }

    public static int makeInt(int n, int n2) {
        int n3 = n2;
        n3 <<= 16;
        return n3 |= n;
    }

    public static int toLE(int n) {
        int n2 = n & 0xFF;
        int n3 = n >> 8 & 0xFF;
        int n4 = n >> 16 & 0xFF;
        int n5 = n >> 24 & 0xFF;
        return n2 << 24 | n3 << 16 | n4 << 8 | n5;
    }
}

