/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.slog;

import com.harmanbecker.mocca.trace.common.ByteOperations;
import java.io.ByteArrayOutputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.OutputStream;

public class Slog {
    public static final byte SLOG_SHUTDOWN = 0;
    public static final byte SLOG_CRITICAL = 1;
    public static final byte SLOG_ERROR = 2;
    public static final byte SLOG_WARNING = 3;
    public static final byte SLOG_NOTICE = 4;
    public static final byte SLOG_INFO = 5;
    public static final byte SLOG_DEBUG1 = 6;
    public static final byte SLOG_DEBUG2 = 7;
    public static final int SLOG_HDRINTS = 3;
    public static final int SLOG_SEVMASK = 7;
    public static final int SLOG_MAXSIZE = 1028;
    public static final int SLOG_TEXTBIT = 8;
    private OutputStream out;
    private final boolean enabled;

    public Slog(final OutputStream out) {
        this.out = out;
        if (this.out == null) {
            this.enabled = false;
        }
        else {
            this.enabled = true;
        }
    }

    private void writeHeader(int n, byte by, int n2, int n3, DataOutputStream dataOutputStream) throws IOException {
        int n4 = (byte)n << 16 | 8 | by & 7;
        int n5 = n2 << 20 | n3 & 0xFFFFF;
        int n6 = 0;
        dataOutputStream.writeInt(ByteOperations.toLE(n4));
        dataOutputStream.writeInt(ByteOperations.toLE(n5));
        dataOutputStream.writeInt(ByteOperations.toLE(n6));
    }

    public void log(byte by, int n, int n2, String string) {
        if (!this.enabled) {
            return;
        }
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        byte[] byArray = string.getBytes();
        byte[] byArray2 = new byte[byArray.length + 1];
        System.arraycopy((Object)byArray, 0, (Object)byArray2, 0, byArray.length);
        byArray2[byArray.length] = 0;
        int n3 = (byArray2.length >> 2) + (byArray2.length % 4 != 0 ? 1 : 0);
        if (n3 + 3 > 1028) {
            n3 -= n3 + 3 - 1028;
        }
        try {
            this.writeHeader(n3, by, n2, n, dataOutputStream);
            dataOutputStream.write(byArray2);
            int n4 = byArray2.length % 4;
            for (int i = 0; n4 != 0 && i < 4 - n4; ++i) {
                dataOutputStream.write(0);
            }
            dataOutputStream.flush();
            this.out.write(byteArrayOutputStream.toByteArray());
            this.out.flush();
        }
        catch (IOException iOException) {
            // empty catch block
        }
    }
}

