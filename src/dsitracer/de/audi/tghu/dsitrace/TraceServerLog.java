/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import java.io.PrintStream;

public class TraceServerLog {
    public static final String DEBUG_KEY = "dsitracer.debug";
    protected static boolean debugEnabled = false;
    private static boolean quietMode = false;
    private static final String PREFIX = "[DSITracer] ";
    private static final String ERR_PREFIX = "[DSITracer:ERROR] ";
    private static final String WARN_PREFIX = "[DSITracer:WARN] ";
    public static boolean VERBOSE = false;

    public static boolean toBoolean(String string, boolean bl) {
        if (string == null) {
            return bl;
        }
        String string2 = string.trim();
        if ("true".equalsIgnoreCase(string2)) {
            return true;
        }
        if ("false".equalsIgnoreCase(string2)) {
            return false;
        }
        return bl;
    }

    public static void setInternalDebugging(boolean bl) {
        debugEnabled = bl;
    }

    public static void debug(String string) {
        if (debugEnabled && !quietMode) {
            System.out.println(PREFIX + string);
        }
    }

    public static void debug(String string, Throwable throwable) {
        if (debugEnabled && !quietMode) {
            System.out.println(PREFIX + string);
            if (throwable != null) {
                throwable.printStackTrace(System.out);
            }
        }
    }

    public static void error(String string) {
        if (quietMode) {
            return;
        }
        System.err.println(ERR_PREFIX + string);
    }

    public static void error(String string, Throwable throwable) {
        if (quietMode) {
            return;
        }
        System.err.println(ERR_PREFIX + string);
        if (throwable != null) {
            throwable.printStackTrace();
        }
    }

    public static void setQuietMode(boolean bl) {
        quietMode = bl;
    }

    public static void warn(String string) {
        if (quietMode) {
            return;
        }
        System.err.println(WARN_PREFIX + string);
    }

    public static void warn(String string, Throwable throwable) {
        if (quietMode) {
            return;
        }
        System.err.println(WARN_PREFIX + string);
        if (throwable != null) {
            throwable.printStackTrace();
        }
    }

    public static void verbose(String string) {
        TraceServerLog.verbose(string, System.out);
    }

    public static synchronized void verbose(String string, PrintStream printStream) {
        int n2 = 0;
        int n;
        do {
            n = string.indexOf(10, n2);
            printStream.print(PREFIX);
            printStream.print(Thread.currentThread());
            printStream.print(" ");
            printStream.print(string.substring(n2, n == -1 ? string.length() : n + 1));
            n2 = n + 1;
        } while (n2 != 0);
        printStream.println();
    }

    static {
        String string = System.getProperty(DEBUG_KEY, null);
        if (string != null) {
            debugEnabled = TraceServerLog.toBoolean(string, true);
            if (debugEnabled) {
                VERBOSE = true;
            }
        }
    }
}

