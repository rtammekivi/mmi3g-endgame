/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.log;

import java.io.ByteArrayOutputStream;

public interface LogChannel {
    public static final int LOG_CRITICAL = 1000;
    public static final int LOG_DEBUG = 10000000;
    public static final int LOG_DEBUG2 = 100000000;
    public static final int LOG_ERROR = 10000;
    public static final int LOG_INFO = 1000000;
    public static final int LOG_WARNING = 100000;

    public int getCurrentLogThreshold();

    public void log(int var1, ByteArrayOutputStream var2);

    public void log(int var1, String var2);

    public void log(int var1, int var2);

    public void log(int var1, String var2, long var3);

    public void log(int var1, int var2, long var3);

    public void log(int var1, String var2, boolean var3);

    public void log(int var1, int var2, boolean var3);

    public void log(int var1, String var2, boolean var3, boolean var4);

    public void log(int var1, int var2, boolean var3, boolean var4);

    public void log(int var1, String var2, boolean var3, boolean var4, boolean var5);

    public void log(int var1, int var2, boolean var3, boolean var4, boolean var5);

    public void log(int var1, String var2, boolean var3, long var4);

    public void log(int var1, int var2, boolean var3, long var4);

    public void log(int var1, String var2, boolean var3, Object var4);

    public void log(int var1, int var2, boolean var3, Object var4);

    public void log(int var1, String var2, boolean var3, Object var4, Object var5);

    public void log(int var1, int var2, boolean var3, Object var4, Object var5);

    public void log(int var1, String var2, boolean var3, Object var4, Object var5, long var6);

    public void log(int var1, int var2, boolean var3, Object var4, Object var5, long var6);

    public void log(int var1, String var2, Object var3);

    public void log(int var1, int var2, Object var3);

    public void log(int var1, String var2, Object var3, long var4);

    public void log(int var1, int var2, Object var3, long var4);

    public void log(int var1, String var2, Object var3, double var4);

    public void log(int var1, int var2, Object var3, double var4);

    public void log(int var1, String var2, Object var3, char var4);

    public void log(int var1, int var2, Object var3, char var4);

    public void log(int var1, String var2, long var3, long var5);

    public void log(int var1, int var2, long var3, long var5);

    public void log(int var1, String var2, long var3, long var5, long var7);

    public void log(int var1, int var2, long var3, long var5, long var7);

    public void log(int var1, String var2, Object var3, long var4, long var6);

    public void log(int var1, int var2, Object var3, long var4, long var6);

    public void log(int var1, String var2, Object var3, Object var4);

    public void log(int var1, int var2, Object var3, Object var4);

    public void log(int var1, String var2, Object var3, Object var4, long var5);

    public void log(int var1, int var2, Object var3, Object var4, long var5);

    public void log(int var1, String var2, Object var3, Object var4, double var5);

    public void log(int var1, int var2, Object var3, Object var4, double var5);

    public void log(int var1, String var2, Object var3, Object var4, char var5);

    public void log(int var1, int var2, Object var3, Object var4, char var5);

    public void log(int var1, String var2, Object var3, Object var4, Object var5);

    public void log(int var1, int var2, Object var3, Object var4, Object var5);

    public void log(int var1, String var2, Object var3, Object var4, Object var5, Object var6);

    public void log(int var1, int var2, Object var3, Object var4, Object var5, Object var6);

    public void log(int var1, String var2, Object var3, Object var4, Object var5, long var6);

    public void log(int var1, int var2, Object var3, Object var4, Object var5, long var6);

    public void log(int var1, String var2, double var3);

    public void log(int var1, int var2, double var3);

    public void log(int var1, String var2, double var3, double var5);

    public void log(int var1, int var2, double var3, double var5);

    public void log(int var1, String var2, double var3, double var5, double var7);

    public void log(int var1, int var2, double var3, double var5, double var7);

    public void log(int var1, String var2, char var3);

    public void log(int var1, int var2, char var3);

    public void log(int var1, String var2, char var3, char var4);

    public void log(int var1, int var2, char var3, char var4);

    public void log(int var1, String var2, char var3, char var4, char var5);

    public void log(int var1, int var2, char var3, char var4, char var5);

    public void log(int var1, String var2, Throwable var3);

    public void log(int var1, int var2, Throwable var3);

    public void log(int var1, String var2, long var3, Throwable var5);

    public void log(int var1, int var2, long var3, Throwable var5);

    public void log(int var1, String var2, boolean var3, Throwable var4);

    public void log(int var1, int var2, boolean var3, Throwable var4);

    public void log(int var1, String var2, boolean var3, boolean var4, Throwable var5);

    public void log(int var1, int var2, boolean var3, boolean var4, Throwable var5);

    public void log(int var1, String var2, boolean var3, boolean var4, boolean var5, Throwable var6);

    public void log(int var1, int var2, boolean var3, boolean var4, boolean var5, Throwable var6);

    public void log(int var1, String var2, boolean var3, long var4, Throwable var6);

    public void log(int var1, int var2, boolean var3, long var4, Throwable var6);

    public void log(int var1, String var2, boolean var3, Object var4, Throwable var5);

    public void log(int var1, int var2, boolean var3, Object var4, Throwable var5);

    public void log(int var1, String var2, boolean var3, Object var4, Object var5, Throwable var6);

    public void log(int var1, int var2, boolean var3, Object var4, Object var5, Throwable var6);

    public void log(int var1, String var2, boolean var3, Object var4, Object var5, long var6, Throwable var8);

    public void log(int var1, int var2, boolean var3, Object var4, Object var5, long var6, Throwable var8);

    public void log(int var1, String var2, Object var3, Throwable var4);

    public void log(int var1, int var2, Object var3, Throwable var4);

    public void log(int var1, String var2, long var3, long var5, Throwable var7);

    public void log(int var1, int var2, long var3, long var5, Throwable var7);

    public void log(int var1, String var2, Object var3, long var4, Throwable var6);

    public void log(int var1, int var2, Object var3, long var4, Throwable var6);

    public void log(int var1, String var2, Object var3, double var4, Throwable var6);

    public void log(int var1, int var2, Object var3, double var4, Throwable var6);

    public void log(int var1, String var2, Object var3, char var4, Throwable var5);

    public void log(int var1, int var2, Object var3, char var4, Throwable var5);

    public void log(int var1, String var2, long var3, long var5, long var7, Throwable var9);

    public void log(int var1, int var2, long var3, long var5, long var7, Throwable var9);

    public void log(int var1, String var2, Object var3, long var4, long var6, Throwable var8);

    public void log(int var1, int var2, Object var3, long var4, long var6, Throwable var8);

    public void log(int var1, String var2, Object var3, Object var4, Throwable var5);

    public void log(int var1, int var2, Object var3, Object var4, Throwable var5);

    public void log(int var1, String var2, Object var3, Object var4, long var5, Throwable var7);

    public void log(int var1, int var2, Object var3, Object var4, long var5, Throwable var7);

    public void log(int var1, String var2, Object var3, Object var4, Object var5, Throwable var6);

    public void log(int var1, int var2, Object var3, Object var4, Object var5, Throwable var6);

    public void log(int var1, String var2, Object var3, Object var4, double var5, Throwable var7);

    public void log(int var1, int var2, Object var3, Object var4, double var5, Throwable var7);

    public void log(int var1, String var2, Object var3, Object var4, char var5, Throwable var6);

    public void log(int var1, int var2, Object var3, Object var4, char var5, Throwable var6);

    public void log(int var1, String var2, Object var3, Object var4, Object var5, Object var6, Throwable var7);

    public void log(int var1, int var2, Object var3, Object var4, Object var5, Object var6, Throwable var7);

    public void log(int var1, String var2, Object var3, Object var4, Object var5, long var6, Throwable var8);

    public void log(int var1, int var2, Object var3, Object var4, Object var5, long var6, Throwable var8);

    public void log(int var1, String var2, double var3, Throwable var5);

    public void log(int var1, int var2, double var3, Throwable var5);

    public void log(int var1, String var2, double var3, double var5, Throwable var7);

    public void log(int var1, int var2, double var3, double var5, Throwable var7);

    public void log(int var1, String var2, double var3, double var5, double var7, Throwable var9);

    public void log(int var1, int var2, double var3, double var5, double var7, Throwable var9);

    public void log(int var1, String var2, char var3, Throwable var4);

    public void log(int var1, int var2, char var3, Throwable var4);

    public void log(int var1, String var2, char var3, char var4, Throwable var5);

    public void log(int var1, int var2, char var3, char var4, Throwable var5);

    public void log(int var1, String var2, char var3, char var4, char var5, Throwable var6);

    public void log(int var1, int var2, char var3, char var4, char var5, Throwable var6);

    public void log(int var1, Throwable var2);
}

