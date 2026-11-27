/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.thread;

import de.audi.atip.log.LogChannel;
import java.util.ArrayList;
import java.util.List;

public class ATIPThreadPool {
    private static final String DEFAULT_NAME = "Default";
    private static final int MAX_THREADS_DEFAULT = 30;
    private static final int MIN_THREADS_DEFAULT = 3;
    private static final long LATENCY_DEFAULT = 60000L;
    private static final LogChannel ERROR_LOG = null;
    private static ATIPThreadPool defaultPool = null;
    private final ThreadGroup group;
    private final String name;
    private int max;
    private int min;
    private long latency;
    private int threadNum = 0;
    private final List jobs;
    private int nthreads;
    private int nidle;
    private LogChannel log;

    public static final ATIPThreadPool getDefault() {
        if (defaultPool == null) {
            defaultPool = new ATIPThreadPool(DEFAULT_NAME);
        }
        return defaultPool;
    }

    public ATIPThreadPool(String string, int n, int n2, long l) {
        this.name = string;
        this.adjust(n, n2, l);
        this.group = new ThreadGroup("ATIPThreadPool[" + string + "]");
        this.jobs = new ArrayList(10);
        this.log = null;
        this.nthreads = 0;
        this.nidle = 0;
    }

    public ATIPThreadPool(String string) {
        this(string, 30, 3, 60000L);
    }

    public String toString() {
        return "ATIPThreadPool( " + this.name + ", threads: " + this.getNrThreads() + ", idle: " + this.getNrIdle() + ", jobs: " + this.getNrWaiting() + " )";
    }

    public void setLogChannel(LogChannel logChannel) {
        this.log = logChannel;
    }

    public LogChannel getLogChannel() {
        return this.log;
    }

    public final int getNrWaiting() {
        return this.jobs.size();
    }

    public final int getNrThreads() {
        return this.nthreads;
    }

    public final int getNrIdle() {
        return this.nidle;
    }

    private final long getLatency() {
        return this.latency;
    }

    private final String getThreadName(boolean bl) {
        if (bl) {
            return "ATIP[" + this.name + "]: idle ";
        }
        return "ATIP[" + this.name + "]: ";
    }

    public final synchronized void adjust(int n, int n2, long l) {
        if (n2 < 0 || n < 1 || n < n2 || l < 100L) {
            throw new IllegalArgumentException();
        }
        this.max = n;
        this.min = n2;
        this.latency = l;
    }

    public synchronized void execute(Runnable runnable) {
        if (this.log != null) {
            this.log.log(10000000, 1966196, (Object)this);
        }
        if (this.nidle == 0 && this.nthreads < this.max) {
            this.startThread(runnable);
        } else {
            this.jobs.add(runnable);
            this.notifyAll();
        }
    }

    public synchronized void execute(Runnable runnable, int n) {
        this.execute(new PriorizedRunnable(runnable, n));
    }

    private synchronized void nrThreads(int n) {
        this.nthreads += n;
    }

    private synchronized void idleThreads(int n) {
        this.nidle += n;
    }

    private synchronized boolean checkIdle() {
        if (this.nidle > this.min) {
            --this.nidle;
            --this.nthreads;
            return true;
        }
        return false;
    }

    private synchronized Runnable getNextJob() {
        return this.jobs.isEmpty() ? null : (Runnable)this.jobs.remove(0);
    }

    private void startThread(Runnable runnable) {
        if (this.log != null) {
            this.log.log(10000000, 1966197, (Object)this);
        }
        new Thread(this.group, new ATIPRunnable(this, runnable), this.getThreadName(false)).start();
        ++this.nthreads;
    }

    private static class PriorizedRunnable
    implements Runnable {
        private final Runnable job;
        private final int priority;

        private PriorizedRunnable(Runnable runnable, int n) {
            this.job = runnable;
            this.priority = n;
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void run() {
            int n = Thread.currentThread().getPriority();
            Thread.currentThread().setPriority(this.priority);
            try {
                this.job.run();
            }
            finally {
                Thread.currentThread().setPriority(n);
            }
        }
    }

    private static class ATIPRunnable
    implements Runnable {
        private final ATIPThreadPool pool;
        private Runnable job;

        ATIPRunnable(ATIPThreadPool aTIPThreadPool, Runnable runnable) {
            this.pool = aTIPThreadPool;
            this.job = runnable;
        }

        public void run() {
            long l;
            long l2;
            if (this.pool.log != null) {
                this.pool.log.log(10000000, 1966198, (Object)this.pool);
            }
            Thread.currentThread().setPriority(5);
            try {
                while (this.job != null) {
                    if (this.pool.log != null) {
                        this.pool.log.log(10000000, 1966199, (Object)this.pool);
                    }
                    try {
                        this.job.run();
                    }
                    catch (Exception exception) {
                        if (this.pool.log != null) {
                            this.pool.log.log(10000, 1966200, (Object)this.pool, (Throwable)exception);
                        } else {
                            System.err.println(this.pool + " Thread: job failed with uncaught exception!");
                            exception.printStackTrace();
                        }
                    }
                    finally {
                        if (this.pool.log != null) {
                            this.pool.log.log(10000000, 1966201, (Object)this.pool);
                        }
                    }
                    this.job = this.pool.getNextJob();
                    if (this.job == null) {
                        try {
                            this.pool.idleThreads(1);
                            Thread.currentThread().setName(this.pool.getThreadName(true) + this.pool.threadNum++);
                            if (this.pool.log != null) {
                                this.pool.log.log(10000000, 1966202, (Object)this.pool);
                            }
                            l = System.currentTimeMillis() + this.pool.getLatency();
                            while (this.job == null) {
                                l2 = l - System.currentTimeMillis();
                                if (l2 > 0L) {
                                    synchronized (this.pool) {
                                        try {
                                            this.pool.wait(l2);
                                        }
                                        catch (InterruptedException interruptedException) {
                                            Thread.interrupted();
                                        }
                                        this.job = this.pool.getNextJob();
                                        continue;
                                    }
                                } else {
                                    if (this.pool.checkIdle()) {
                                        if (this.pool.log != null) {
                                            this.pool.log.log(10000000, 1966203, (Object)this.pool);
                                        }
                                        return;
                                    }
                                    l = System.currentTimeMillis() + this.pool.getLatency();
                                }
                            }
                            Thread.currentThread().setName(this.pool.getThreadName(false));
                            this.pool.idleThreads(-1);
                        }
                        catch (Throwable throwable) {
                            this.pool.idleThreads(-1);
                            throw throwable;
                        }
                    }
                }
            }
            catch (Throwable throwable) {
                if (this.pool.log != null) {
                    this.pool.log.log(10000, 1966204, (Object)this.pool, throwable);
                } else if (ERROR_LOG != null) {
                    ERROR_LOG.log(10000, 1966204, (Object)this.pool, throwable);
                } else {
                    System.err.println("Thread: failed with uncaught exception! " + this.pool);
                    throwable.printStackTrace();
                }
                this.pool.nrThreads(-1);
            }
        }
    }
}

