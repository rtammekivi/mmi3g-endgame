/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import com.ibm.oti.util.Msg;
import java.io.PrintStream;

public class ThreadGroup {
    private String name;
    private int maxPriority = 10;
    ThreadGroup parent = null;
    int numThreads = 0;
    private Thread[] childrenThreads = new Thread[5];
    int numGroups = 0;
    private ThreadGroup[] childrenGroups = new ThreadGroup[3];
    private Object childrenGroupsLock = new Object();
    private Object childrenThreadsLock = new Object();
    private boolean isDaemon = false;
    private boolean isDestroyed = false;
    private long memorySpace;

    private ThreadGroup() {
        this.name = "system";
    }

    public ThreadGroup(String string) {
        this((ThreadGroup)Thread.currentThread().getThreadGroup(), (String)string);
    }

    public ThreadGroup(ThreadGroup threadGroup, String string) {
        if (Thread.currentThread() != null) {
            threadGroup.checkAccess();
        }
        this.name = string;
        this.setParent((ThreadGroup)threadGroup);
        if (threadGroup == null) return;
        this.setMaxPriority((int)threadGroup.getMaxPriority());
        if (!threadGroup.isDaemon()) return;
        this.setDaemon((boolean)true);
    }

    ThreadGroup(ThreadGroup threadGroup) {
        this.name = "main";
        this.setParent((ThreadGroup)threadGroup);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int activeCount() {
        int n = this.numThreads;
        Object object = this.childrenGroupsLock;
        synchronized (object) {
            int n2 = 0;
            while (n2 < this.numGroups) {
                n += this.childrenGroups[n2].activeCount();
                ++n2;
            }
            return n;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int activeGroupCount() {
        int n = 0;
        Object object = this.childrenGroupsLock;
        synchronized (object) {
            int n2 = 0;
            while (n2 < this.numGroups) {
                n += 1 + this.childrenGroups[n2].activeGroupCount();
                ++n2;
            }
            return n;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    final void add(Thread thread) throws IllegalThreadStateException {
        Object object = this.childrenThreadsLock;
        synchronized (object) {
            if (this.isDestroyed) throw new IllegalThreadStateException();
            if (this.childrenThreads.length == this.numThreads) {
                Thread[] threadArray = new Thread[this.childrenThreads.length << 1];
                System.arraycopy((Object)this.childrenThreads, (int)0, (Object)threadArray, (int)0, (int)this.numThreads);
                threadArray[this.numThreads++] = thread;
                this.childrenThreads = threadArray;
            } else {
                this.childrenThreads[this.numThreads++] = thread;
            }
            return;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void add(ThreadGroup threadGroup) throws IllegalThreadStateException {
        Object object = this.childrenGroupsLock;
        synchronized (object) {
            if (this.isDestroyed) throw new IllegalThreadStateException();
            if (this.childrenGroups.length == this.numGroups) {
                ThreadGroup[] threadGroupArray = new ThreadGroup[this.childrenGroups.length << 1];
                System.arraycopy((Object)this.childrenGroups, (int)0, (Object)threadGroupArray, (int)0, (int)this.numGroups);
                threadGroupArray[this.numGroups++] = threadGroup;
                this.childrenGroups = threadGroupArray;
            } else {
                this.childrenGroups[this.numGroups++] = threadGroup;
            }
            return;
        }
    }

    public final void checkAccess() {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return;
        securityManager.checkAccess((ThreadGroup)this);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final void destroy() {
        this.checkAccess();
        Object object = this.childrenThreadsLock;
        synchronized (object) {
            Object object2 = this.childrenGroupsLock;
            synchronized (object2) {
                if (this.isDestroyed) {
                    throw new IllegalThreadStateException((String)Msg.getString((String)"K0056"));
                }
                if (this.numThreads > 0) {
                    throw new IllegalThreadStateException((String)Msg.getString((String)"K0057"));
                }
                int n = this.numGroups;
                int n2 = 0;
                while (n2 < n) {
                    this.childrenGroups[0].destroy();
                    ++n2;
                }
                if (this.parent != null) {
                    this.parent.remove((ThreadGroup)this);
                }
                this.isDestroyed = true;
            }
            return;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void destroyIfEmptyDaemon() {
        Object object = this.childrenThreadsLock;
        synchronized (object) {
            if (!this.isDaemon) return;
            if (this.isDestroyed) return;
            if (this.numThreads != 0) return;
            Object object2 = this.childrenGroupsLock;
            synchronized (object2) {
                if (this.numGroups != 0) return;
                this.destroy();
            }
            return;
        }
    }

    public int enumerate(Thread[] threadArray) {
        return this.enumerate((Thread[])threadArray, (boolean)true);
    }

    public int enumerate(Thread[] threadArray, boolean bl) {
        return this.enumerateGeneric((Object[])threadArray, (boolean)bl, (int)0, (boolean)true);
    }

    public int enumerate(ThreadGroup[] threadGroupArray) {
        return this.enumerate((ThreadGroup[])threadGroupArray, (boolean)true);
    }

    public int enumerate(ThreadGroup[] threadGroupArray, boolean bl) {
        return this.enumerateGeneric((Object[])threadGroupArray, (boolean)bl, (int)0, (boolean)false);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private int enumerateGeneric(Object[] objectArray, boolean bl, int n, boolean bl2) {
        Object object;
        this.checkAccess();
        Object object2 = object = bl2 ? this.childrenThreadsLock : this.childrenGroupsLock;
        synchronized (object2) {
            Object[] objectArray2 = bl2 ? (Object[])this.childrenThreads : (Object[])this.childrenGroups;
            int n2 = bl2 ? this.numThreads : this.numGroups;
            while (--n2 >= 0) {
                if (bl2 && !((Thread)objectArray2[n2]).isAlive()) continue;
                if (n >= objectArray.length) {
                    return n;
                }
                objectArray[n++] = objectArray2[n2];
            }
        }
        if (!bl) return n;
        object2 = this.childrenGroupsLock;
        synchronized (object2) {
            int n3 = 0;
            while (n3 < this.numGroups) {
                if (n >= objectArray.length) {
                    return n;
                }
                n = this.childrenGroups[n3].enumerateGeneric((Object[])objectArray, (boolean)bl, (int)n, (boolean)bl2);
                ++n3;
            }
            return n;
        }
    }

    public final int getMaxPriority() {
        return this.maxPriority;
    }

    public final String getName() {
        return this.name;
    }

    public final ThreadGroup getParent() {
        if (this.parent == null) return this.parent;
        this.parent.checkAccess();
        return this.parent;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final void interrupt() {
        int n;
        this.checkAccess();
        Object object = this.childrenThreadsLock;
        synchronized (object) {
            n = 0;
            while (n < this.numThreads) {
                this.childrenThreads[n].interrupt();
                ++n;
            }
        }
        object = this.childrenGroupsLock;
        synchronized (object) {
            n = 0;
            while (n < this.numGroups) {
                this.childrenGroups[n].interrupt();
                ++n;
            }
            return;
        }
    }

    public final boolean isDaemon() {
        return this.isDaemon;
    }

    public boolean isDestroyed() {
        return this.isDestroyed;
    }

    public void list() {
        System.out.println();
        this.list((int)0);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void list(int n) {
        int n2;
        int n3 = 0;
        while (n3 < n) {
            System.out.print((String)"    ");
            ++n3;
        }
        System.out.println((String)this.toString());
        Object object = this.childrenThreadsLock;
        synchronized (object) {
            n2 = 0;
            while (n2 < this.numThreads) {
                int n4 = 0;
                while (n4 <= n) {
                    System.out.print((String)"    ");
                    ++n4;
                }
                System.out.println((Object)this.childrenThreads[n2]);
                ++n2;
            }
        }
        object = this.childrenGroupsLock;
        synchronized (object) {
            n2 = 0;
            while (n2 < this.numGroups) {
                this.childrenGroups[n2].list((int)(n + 1));
                ++n2;
            }
            return;
        }
    }

    public final boolean parentOf(ThreadGroup threadGroup) {
        while (threadGroup != null) {
            if (this == threadGroup) {
                return true;
            }
            threadGroup = threadGroup.parent;
        }
        return false;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    final void remove(Thread thread) {
        Object object = this.childrenThreadsLock;
        synchronized (object) {
            int n = 0;
            while (n < this.numThreads) {
                if (this.childrenThreads[n].equals((Object)thread)) {
                    --this.numThreads;
                    System.arraycopy((Object)this.childrenThreads, (int)(n + 1), (Object)this.childrenThreads, (int)n, (int)(this.numThreads - n));
                    this.childrenThreads[this.numThreads] = null;
                    break;
                }
                ++n;
            }
        }
        this.destroyIfEmptyDaemon();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void remove(ThreadGroup threadGroup) {
        Object object = this.childrenGroupsLock;
        synchronized (object) {
            int n = 0;
            while (n < this.numGroups) {
                if (this.childrenGroups[n].equals((Object)threadGroup)) {
                    --this.numGroups;
                    System.arraycopy((Object)this.childrenGroups, (int)(n + 1), (Object)this.childrenGroups, (int)n, (int)(this.numGroups - n));
                    this.childrenGroups[this.numGroups] = null;
                    break;
                }
                ++n;
            }
        }
        this.destroyIfEmptyDaemon();
    }

    public final void setDaemon(boolean bl) {
        this.checkAccess();
        this.isDaemon = bl;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public final void setMaxPriority(int n) {
        this.checkAccess();
        if (n > this.maxPriority) return;
        if (n < 1) {
            n = 1;
        }
        int n2 = this.parent == null ? n : this.parent.getMaxPriority();
        this.maxPriority = n2 <= n ? n2 : n;
        Object object = this.childrenGroupsLock;
        synchronized (object) {
            int n3 = 0;
            while (n3 < this.numGroups) {
                this.childrenGroups[n3].setMaxPriority((int)n);
                ++n3;
            }
            return;
        }
    }

    private void setParent(ThreadGroup threadGroup) {
        if (threadGroup != null) {
            threadGroup.add((ThreadGroup)this);
        }
        this.parent = threadGroup;
    }

    public String toString() {
        return String.valueOf((Object)this.getClass().getName()) + "[name=" + this.getName() + ",maxpri=" + this.getMaxPriority() + "]";
    }

    public void uncaughtException(Thread thread, Throwable throwable) {
        if (this.parent != null) {
            this.parent.uncaughtException((Thread)thread, (Throwable)throwable);
            return;
        }
        if (throwable instanceof ThreadDeath) return;
        throwable.printStackTrace((PrintStream)System.err);
    }
}

