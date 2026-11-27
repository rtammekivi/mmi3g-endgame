/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.common;

public class SystemUtil {
    public static int getCurrentThreadId() {
        return SystemUtil.getCurrentThreadIdImpl();
    }

    public static int getProcessId() {
        return SystemUtil.getProcessIdImpl();
    }

    public static int getTimeStamp() {
        return SystemUtil.getTimeStampImpl();
    }

    private static native int getCurrentThreadIdImpl();

    private static native int getProcessIdImpl();

    private static native int getTimeStampImpl();

    static {
        System.loadLibrary("sysutil");
    }
}

