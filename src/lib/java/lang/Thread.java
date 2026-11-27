/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import com.ibm.oti.util.IdentityHashtable;
import com.ibm.oti.util.Msg;
import java.security.AccessControlContext;
import java.security.AccessController;

public class Thread
implements Runnable {
    private static final RuntimePermission SET_CONTEXT_CLASS_LOADER = new RuntimePermission("setContextClassLoader");
    public static final int MAX_PRIORITY = 10;
    public static final int MIN_PRIORITY = 1;
    public static final int NORM_PRIORITY = 5;
    private static int createCount = -1;
    private static final int NANOS_MAX = 999999;
    private static final int INITIAL_LOCAL_STORAGE_CAPACITY = 5;
    static final long NO_REF = 0L;
    long threadRef;
    long stackSize = 0L;
    private volatile boolean started;
    private String name = null;
    private int priority = 5;
    private boolean isDaemon = false;
    ThreadGroup threadGroup = null;
    private Runnable runnable = null;
    private Throwable stopThrowable = null;
    private ClassLoader contextClassLoader = null;
    private IdentityHashtable localStorage;
    private AccessControlContext accessControlContext;
    Object lock = new Object();
    private Object slot1;
    private Object slot2;
    private Object slot3;
    private long longSlot1;
    private Object slot4;
    private static ThreadGroup systemThreadGroup;
    private static ThreadGroup mainGroup;

    public Thread() {
        this(null, null, Thread.newName());
    }

    private Thread(String string, Object object, int n, boolean bl) {
        this.name = string == null ? Thread.newName() : string;
        this.isDaemon = bl;
        this.priority = n;
        ThreadGroup threadGroup = null;
        boolean bl2 = false;
        if (mainGroup == null) {
            bl2 = true;
            mainGroup = new ThreadGroup(systemThreadGroup);
        }
        threadGroup = object == null ? mainGroup : (ThreadGroup)object;
        this.initialize(bl2, threadGroup, null);
        if (bl2) {
            System.completeInitialization();
        }
    }

    void completeInitialization() {
    }

    public Thread(Runnable runnable) {
        this(null, runnable, Thread.newName());
    }

    public Thread(Runnable runnable, String string) {
        this(null, runnable, string);
    }

    public Thread(String string) {
        this(null, null, string);
    }

    public Thread(ThreadGroup threadGroup, Runnable runnable) {
        this(threadGroup, runnable, Thread.newName());
    }

    public Thread(ThreadGroup threadGroup, Runnable runnable, String string) {
        SecurityManager securityManager;
        if (string == null) {
            throw new NullPointerException();
        }
        this.name = string;
        this.runnable = runnable;
        Thread thread = Thread.currentThread();
        if (thread.isDaemon()) {
            this.isDaemon = true;
        }
        if (threadGroup == null && (securityManager = System.getSecurityManager()) != null) {
            threadGroup = securityManager.getThreadGroup();
        }
        if (threadGroup == null) {
            threadGroup = thread.getThreadGroup();
        }
        this.initialize(false, threadGroup, thread);
        this.setPriority(thread.getPriority());
    }

    private void initialize(boolean bl, ThreadGroup threadGroup, Thread thread) {
        this.threadGroup = threadGroup;
        if (thread != null) {
            this.initializeLocalStorage(thread);
            this.contextClassLoader = thread.contextClassLoader;
        } else {
            if (bl) {
                ClassLoader.initializeClassLoaders();
            }
            this.contextClassLoader = ClassLoader.getSystemClassLoader();
        }
        threadGroup.checkAccess();
        threadGroup.add(this);
        this.accessControlContext = AccessController.getContext();
    }

    public Thread(ThreadGroup threadGroup, String string) {
        this(threadGroup, null, string);
    }

    public static int activeCount() {
        return Thread.currentThread().getThreadGroup().activeCount();
    }

    public final void checkAccess() {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkAccess(this);
        }
    }

    public static native Thread currentThread();

    public void destroy() {
    }

    public static void dumpStack() {
        new Throwable().printStackTrace();
    }

    public static int enumerate(Thread[] threadArray) {
        return Thread.currentThread().getThreadGroup().enumerate(threadArray, true);
    }

    public ClassLoader getContextClassLoader() {
        ClassLoader classLoader;
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null && (classLoader = ClassLoader.callerClassLoader()) != null && this.contextClassLoader != classLoader && !classLoader.isAncestorOf(this.contextClassLoader)) {
            securityManager.checkPermission(RuntimePermission.permissionToGetClassLoader);
        }
        return this.contextClassLoader;
    }

    public final String getName() {
        return String.valueOf(this.name);
    }

    public final int getPriority() {
        return this.priority;
    }

    public final ThreadGroup getThreadGroup() {
        return this.threadGroup;
    }

    Object getThreadLocal(ThreadLocal threadLocal) {
        Object object;
        if (this.localStorage == null) {
            this.initializeLocalStorage(5);
            object = IdentityHashtable.ABSENT_FLAG;
        } else {
            object = this.localStorage.get(threadLocal, IdentityHashtable.ABSENT_FLAG);
        }
        if (object == IdentityHashtable.ABSENT_FLAG) {
            object = threadLocal.initialValue();
            this.setThreadLocal(threadLocal, object);
        }
        return object;
    }

    private void initializeLocalStorage(int n) {
        this.localStorage = new IdentityHashtable(n);
    }

    private void initializeLocalStorage(Thread thread) {
        if (thread.localStorage == null) {
            return;
        }
        int n = thread.localStorage.size() / 2;
        if (n < 5) {
            n = 5;
        }
        this.initializeLocalStorage(n);
        IdentityHashtable.Iterator iterator = new IdentityHashtable.Iterator(){

            public void iterate(Object object, Object object2) {
                if (object instanceof InheritableThreadLocal) {
                    Thread.this.localStorage.put(object, ((InheritableThreadLocal)object).childValue(object2));
                }
            }
        };
        thread.localStorage.iterate(iterator);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void interrupt() {
        this.checkAccess();
        Object object = this.lock;
        synchronized (object) {
            this.interruptImpl();
        }
    }

    public static native boolean interrupted();

    private native void interruptImpl();

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final boolean isAlive() {
        Object object = this.lock;
        synchronized (object) {
            return this.threadRef != 0L;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private boolean isDead() {
        Object object = this.lock;
        synchronized (object) {
            return this.started && this.threadRef == 0L;
        }
    }

    public final boolean isDaemon() {
        return this.isDaemon;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isInterrupted() {
        Object object = this.lock;
        synchronized (object) {
            return this.isInterruptedImpl();
        }
    }

    private native boolean isInterruptedImpl();

    public final synchronized void join() throws InterruptedException {
        if (this.started) {
            while (!this.isDead()) {
                this.wait(0L);
            }
        }
    }

    public final void join(long l) throws InterruptedException {
        this.join(l, 0);
    }

    public final synchronized void join(long l, int n) throws InterruptedException {
        if (l < 0L || n < 0 || n > 999999) {
            throw new IllegalArgumentException();
        }
        if (!this.started || this.isDead()) {
            return;
        }
        long l2 = 0L;
        long l3 = l;
        boolean bl = false;
        if (l == 0L & n > 0) {
            if (n < 500000) {
                bl = true;
            } else {
                l3 = 1L;
            }
        }
        while (!bl && !this.isDead()) {
            long l4 = System.currentTimeMillis();
            this.wait(l3);
            long l5 = System.currentTimeMillis() - l4;
            l3 -= l5;
            boolean bl2 = bl = (l2 += l5) >= l;
        }
    }

    private static synchronized String newName() {
        if (createCount == -1) {
            ++createCount;
            return "main";
        }
        return "Thread-" + createCount++;
    }

    public void run() {
        if (this.runnable != null) {
            this.runnable.run();
        }
    }

    public void setContextClassLoader(ClassLoader classLoader) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission(SET_CONTEXT_CLASS_LOADER);
        }
        this.contextClassLoader = classLoader;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final void setDaemon(boolean bl) {
        this.checkAccess();
        Object object = this.lock;
        synchronized (object) {
            if (!this.started) {
                this.isDaemon = bl;
            } else if (this.isAlive()) {
                throw new IllegalThreadStateException();
            }
        }
    }

    public final void setName(String string) {
        this.checkAccess();
        if (string == null) {
            throw new NullPointerException();
        }
        this.name = string;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final void setPriority(int n) {
        this.checkAccess();
        if (1 <= n && n <= 10) {
            int n2 = n;
            int n3 = this.getThreadGroup().getMaxPriority();
            if (n3 < n) {
                n2 = n3;
            }
            this.priority = n2;
            Object object = this.lock;
            synchronized (object) {
                this.setPriorityImpl(n2);
            }
        } else {
            throw new IllegalArgumentException();
        }
    }

    private native void setPriorityImpl(int var1);

    void setThreadLocal(ThreadLocal threadLocal, Object object) {
        if (this.localStorage == null) {
            this.initializeLocalStorage(5);
        }
        this.localStorage.put(threadLocal, object);
    }

    public static void sleep(long l) throws InterruptedException {
        Thread.sleep(l, 0);
    }

    public static native void sleep(long var0, int var2) throws InterruptedException;

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public synchronized void start() {
        Object object = this.lock;
        synchronized (object) {
            if (this.started) {
                throw new IllegalThreadStateException(Msg.getString("K0341"));
            }
            this.startImpl();
        }
    }

    private native void startImpl();

    public String toString() {
        return "Thread[" + this.getName() + "," + this.getPriority() + "," + (this.getThreadGroup() == null ? "" : this.getThreadGroup().getName()) + "]";
    }

    public static native void yield();

    private void uncaughtException(Throwable throwable) {
        ThreadGroup threadGroup = this.getThreadGroup();
        if (threadGroup != null) {
            threadGroup.uncaughtException(this, throwable);
        }
    }
}

