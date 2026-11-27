/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.vm;

import com.ibm.oti.net.www.protocol.jar.JarURLConnection;
import com.ibm.oti.util.DeleteOnExit;
import com.ibm.oti.util.Msg;
import com.ibm.oti.util.Util;
import com.ibm.oti.vm.Jxe;
import java.io.IOException;
import java.util.Vector;

public final class VM {
    private static Vector shutdownHooks = new Vector();
    private static boolean shutdown = false;
    private static final RuntimePermission shutdownHooksPermission = new RuntimePermission("shutdownHooks");
    private static boolean closeJars = false;
    private static boolean deleteOnExit = false;
    private static Vector shutdownClasses = new Vector(4);
    static final int CPE_TYPE_UNKNOWN = 0;
    static final int CPE_TYPE_DIRECTORY = 1;
    static final int CPE_TYPE_JAR = 2;
    static final int CPE_TYPE_TCP = 3;
    static final int CPE_TYPE_JXE = 4;
    static final int CPE_TYPE_UNUSABLE = 5;
    static final int CPE_TYPE_PALMDB = 6;

    private VM() {
    }

    static final native Class getStackClass(int var0);

    static final native ClassLoader getStackClassLoader(int var0);

    public static final native ClassLoader getNonBootstrapClassLoader();

    public static final native void initializeClassLoader(ClassLoader var0, boolean var1);

    private static final native boolean isBootstrapClassLoader(ClassLoader var0);

    static native Class findClassOrNull(String var0, ClassLoader var1);

    public static ClassLoader callerClassLoader() {
        ClassLoader classLoader = VM.getStackClassLoader(2);
        ClassLoader classLoader2 = VM.getStackClassLoader(1);
        if (!VM.isBootstrapClassLoader(classLoader2)) {
            throw new SecurityException();
        }
        if (VM.isBootstrapClassLoader(classLoader)) {
            return null;
        }
        return classLoader;
    }

    private static ClassLoader caller2ClassLoader() {
        ClassLoader classLoader = VM.getStackClassLoader(3);
        if (VM.isBootstrapClassLoader(classLoader)) {
            return null;
        }
        return classLoader;
    }

    public static native void dumpString(String var0);

    public static void setClassPathImpl(ClassLoader classLoader, String string) {
        VM.setClassPathImpl(classLoader, Util.getBytes(string));
    }

    private static native void setClassPathImpl(ClassLoader var0, byte[] var1);

    public static void enableClassHotSwap(Class clazz) {
    }

    static native void setPDImpl(Class var0, Object var1);

    static native int getCPIndexImpl(Class var0);

    static void initializeVM() {
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static void addShutdownHook(Thread thread) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission(shutdownHooksPermission);
        }
        Vector vector = shutdownHooks;
        synchronized (vector) {
            if (shutdown) {
                throw new IllegalStateException(Msg.getString("K01a4"));
            }
            if (thread == null || shutdownHooks.contains(thread)) {
                throw new IllegalArgumentException(Msg.getString("K01a5", thread));
            }
            shutdownHooks.addElement(thread);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static boolean removeShutdownHook(Thread thread) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission(shutdownHooksPermission);
        }
        Vector vector = shutdownHooks;
        synchronized (vector) {
            if (shutdown) {
                throw new IllegalStateException(Msg.getString("K01a4"));
            }
            return shutdownHooks.removeElement(thread);
        }
    }

    public static void closeJars() {
        closeJars = true;
    }

    public static void deleteOnExit() {
        deleteOnExit = true;
    }

    public static void addShutdownClass(Runnable runnable) {
        shutdownClasses.addElement(runnable);
    }

    private static void shutdown() {
        int n = shutdownClasses.size() - 1;
        while (n >= 0) {
            ((Runnable)shutdownClasses.elementAt(n)).run();
            --n;
        }
        if (closeJars) {
            JarURLConnection.closeCachedFiles();
        }
        if (deleteOnExit) {
            DeleteOnExit.deleteOnExit();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private static void cleanup() {
        Vector vector = shutdownHooks;
        synchronized (vector) {
            if (shutdown) {
                return;
            }
            shutdown = true;
        }
        int n = 0;
        while (n < shutdownHooks.size()) {
            ((Thread)shutdownHooks.elementAt(n)).start();
            ++n;
        }
        n = 0;
        while (n < shutdownHooks.size()) {
            Thread thread = (Thread)shutdownHooks.elementAt(n);
            while (true) {
                try {
                    thread.join();
                }
                catch (InterruptedException interruptedException) {
                    continue;
                }
                break;
            }
            ++n;
        }
    }

    static final native int getClassPathEntryType(Object var0, int var1);

    static final native long getJxePointerFromClassPath(Object var0, int var1);

    static Jxe getJxeFromClassPath(Object object, int n) {
        long l = VM.getJxePointerFromClassPath(object, n);
        if (l == 0L) {
            return null;
        }
        Jxe jxe = new Jxe(l, false);
        return jxe;
    }

    static native int getClassPathCount();

    static native byte[] getPathFromClassPath(int var0);

    public static synchronized void loadLibrary(String string) throws IOException {
        try {
            Runtime.getRuntime().loadLibrary(string);
        }
        catch (UnsatisfiedLinkError unsatisfiedLinkError) {
            throw new IOException(unsatisfiedLinkError.getMessage());
        }
    }

    public static final boolean useNatives() {
        return VM.useNativesImpl();
    }

    private static final native boolean useNativesImpl();

    public static int availableProcessors() {
        return VM.processorsImpl();
    }

    private static native int processorsImpl();

    public static native boolean enableJIT();

    public static String[] getHttpProxyParms() {
        return VM.getHttpProxyImpl();
    }

    private static native String[] getHttpProxyImpl();
}

