/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

class J9VMInternals {
    private static final int UNINITIALIZED = 0;
    private static final int INITIALIZED = 1;
    private static final int FAILED = 2;
    private static final int UNVERIFIED = 3;

    J9VMInternals() {
    }

    private static void completeInitialization() {
    }

    private static native void sendClassPrepareEvent(Class var0);

    static void verify(final Class clazz) {
        int n = 0;
        while (true) {
            switch (getInitStatus(clazz)) {
                case 0:
                case 1:
                case 2: {
                    return;
                }
                case 3: {
                    synchronized (clazz) {
                        if (getInitStatus(clazz) != 3) {
                            continue;
                        }
                        setInitThread(clazz);
                    }
                    final Class superclass = clazz.getSuperclass();
                    try {
                        if (superclass != null) {
                            verify(superclass);
                        }
                        verifyImpl(clazz);
                    }
                    catch (final Error error) {
                        setInitStatus(clazz, 3);
                        throw error;
                    }
                    catch (final Throwable t) {
                        setInitStatus(clazz, 3);
                        throw new VerifyError(t.toString());
                    }
                    synchronized (clazz) {
                        if (getInitThread(clazz) && (getInitStatus(clazz) & 0x3) == 0x3) {
                            setInitStatus(clazz, 0);
                            n = 1;
                        }
                    }
                    if (n != 0) {
                        sendClassPrepareEvent(clazz);
                    }
                    return;
                }
                default: {
                    synchronized (clazz) {
                        final int initStatus = getInitStatus(clazz);
                        if ((initStatus & 0xFFFFFFFC) == 0x0) {
                            continue;
                        }
                        if ((initStatus & 0x3) != 0x3) {
                            return;
                        }
                        if (!getInitThread(clazz)) {
                            try {
                                clazz.wait();
                            }
                            catch (final InterruptedException ex) {}
                            continue;
                        }
                    }
                    try {
                        verifyImpl(clazz);
                    }
                    catch (final Error error2) {
                        setInitStatus(clazz, 3);
                        throw error2;
                    }
                    catch (final Throwable t2) {
                        setInitStatus(clazz, 3);
                        throw new VerifyError(t2.toString());
                    }
                    synchronized (clazz) {
                        if (getInitThread(clazz) && (getInitStatus(clazz) & 0x3) == 0x3) {
                            setInitStatus(clazz, 0);
                            n = 1;
                        }
                    }
                    if (n != 0) {
                        sendClassPrepareEvent(clazz);
                        continue;
                    }
                    continue;
                }
            }
        }
    }

    private static native void verifyImpl(Class var0) throws Throwable;

    private static void initialize(final Class clazz) throws Throwable {
        while (true) {
            switch (getInitStatus(clazz)) {
                case 1: {
                    return;
                }
                case 3: {
                    verify(clazz);
                    continue;
                }
                case 2: {
                    throw new NoClassDefFoundError(clazz.getName());
                }
                case 0: {
                    synchronized (clazz) {
                        if (getInitStatus(clazz) != 0) {
                            continue;
                        }
                        setInitThread(clazz);
                    }
                    final Class superclass = clazz.getSuperclass();
                    if (superclass != null) {
                        try {
                            initialize(superclass);
                        }
                        catch (final Error error) {
                            setInitStatus(clazz, 2);
                            throw error;
                        }
                    }
                    try {
                        initializeImpl(clazz);
                    }
                    catch (final Error error2) {
                        setInitStatus(clazz, 2);
                        throw error2;
                    }
                    catch (final Throwable t) {
                        setInitStatus(clazz, 2);
                        throw new ExceptionInInitializerError(t);
                    }
                    setInitStatus(clazz, 1);
                    return;
                }
                default: {
                    synchronized (clazz) {
                        final int initStatus = getInitStatus(clazz);
                        if ((initStatus & 0xFFFFFFFC) == 0x0) {
                            continue;
                        }
                        if ((initStatus & 0x3) == 0x0) {
                            if (getInitThread(clazz)) {
                                return;
                            }
                            try {
                                clazz.wait();
                            }
                            catch (final InterruptedException ex) {}
                            continue;
                        }
                    }
                    verify(clazz);
                    continue;
                }
            }
        }
    }

    private static void setInitStatus(final Class clazz, final int n) {
        synchronized (clazz) {
            setInitStatusImpl(clazz, n);
            clazz.notifyAll();
        }
    }

    private static native int getInitStatus(Class var0);

    private static native void setInitStatusImpl(Class var0, int var1);

    private static native void initializeImpl(Class var0) throws Throwable;

    private static native boolean getInitThread(Class var0);

    private static native void setInitThread(Class var0);

    private static void threadCleanup(Thread thread) {
        try {
            thread.threadGroup.remove((Thread)thread);
        }
        finally {
            thread.threadGroup = null;
            synchronized (thread.lock) {
                thread.threadRef = 0L;
            }
            synchronized (thread) {
                thread.notifyAll();
            }
        }
    }

    private static void checkPackageAccess(Class clazz) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return;
        securityManager.checkPackageAccess((String)clazz.getPackageName());
    }
}

