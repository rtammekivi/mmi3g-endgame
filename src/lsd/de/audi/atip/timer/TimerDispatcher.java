// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.timer;

import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.log.LogChannel;

public class TimerDispatcher implements Runnable
{
    static TimerDispatcher[] dispatchers;
    static long latency;
    static LogChannel defaultLog;
    private LogChannel log;
    private final int priority;
    private Timer queue;
    private boolean queueChanged;
    private boolean alive;
    
    protected static TimerDispatcher getForPriority(final int n) {
        TimerDispatcher timerDispatcher = null;
        if (n < 1 || n > 10) {
            throw new IllegalArgumentException();
        }
        synchronized (TimerDispatcher.dispatchers) {
            timerDispatcher = TimerDispatcher.dispatchers[n];
            if (timerDispatcher == null || !timerDispatcher.alive) {
                timerDispatcher = new TimerDispatcher(n);
                TimerDispatcher.dispatchers[n] = timerDispatcher;
            }
        }
        if (!timerDispatcher.alive) {
            throw new UnsupportedOperationException("TimerDispatcher is stopped!");
        }
        return timerDispatcher;
    }
    
    public static void setLog(final LogChannel defaultLog) {
        TimerDispatcher.defaultLog = defaultLog;
    }
    
    private TimerDispatcher(final int priority) {
        this.log = null;
        this.queueChanged = false;
        this.alive = false;
        this.priority = priority;
        this.log = TimerDispatcher.defaultLog;
        if (this.log != null) {
            this.log.log(10000000, 1966217, this);
        }
        this.queue = null;
        this.alive = true;
        ATIPThreadPool.getDefault().execute(this, priority);
    }
    
    public final String toString() {
        return "TimerDispacher( " + this.priority + " )";
    }
    
    protected synchronized void stop() {
        if (this.log != null) {
            this.log.log(10000000, 1966218, this);
        }
        synchronized (TimerDispatcher.dispatchers) {
            if (TimerDispatcher.dispatchers[this.priority] == this) {
                TimerDispatcher.dispatchers[this.priority] = null;
            }
            this.alive = false;
        }
        this.notify();
    }
    
    protected Timer getQueue() {
        return this.queue;
    }
    
    protected void setQueue(final Timer queue) {
        this.queue = queue;
        this.queueChanged = true;
        this.notify();
    }
    
    private Timer dequeueTimer() {
        if (this.queue != null) {
            final Timer queue = this.queue;
            this.queue = this.queue.getNext();
            return queue;
        }
        return null;
    }
    
    private void checkShutdown() {
    }
    
    public void run() {
        if (this.log != null) {
            this.log.log(10000000, 1966219, (Object)this);
        }
        Thread.currentThread().setName(Thread.currentThread().getName() + this);
        try {
            long now;
            long due;
            while (this.alive) {
                Timer timer = null;
                synchronized (this) {
                    now = System.currentTimeMillis();
                    due = this.queue != null ? this.queue.getDue() : now + 10000L;
                    if (due > now) {
                        if (this.log != null) {
                            if (this.queue != null && !this.queueChanged) {
                                this.log.log(100000, 1966220, (Object)this, due - now);
                            } else {
                                this.log.log(10000000, 1966221, (Object)this, due - now);
                            }
                        }
                        try {
                            this.wait(due - now);
                        }
                        catch (InterruptedException interruptedException) {
                            Thread.interrupted();
                        }
                        this.checkShutdown();
                    } else {
                        if (this.log != null) {
                            this.log.log(10000000, 1966222, (Object)this);
                        }
                        timer = this.dequeueTimer();
                        if (timer != null) {
                            timer.prepareTrigger();
                        }
                    }
                    this.queueChanged = false;
                }
                try {
                    if (timer != null) {
                        timer.trigger();
                        timer = null;
                    }
                }
                catch (Exception exception) {
                    if (this.log != null) {
                        this.log.log(10000, 1966223, (Throwable)exception);
                    }
                }
            }
        }
        catch (Throwable throwable) {
            if (this.log != null) {
                this.log.log(1000, 1966224, (Object)this, throwable);
            }
        }
        finally {
            this.stop();
            synchronized (this) {
                Timer timer;
                while ((timer = this.dequeueTimer()) != null) {
                    timer.failed();
                }
            }
            if (this.log != null) {
                this.log.log(10000000, 1966225, (Object)this);
            }
        }
    }
    
    static {
        TimerDispatcher.dispatchers = new TimerDispatcher[11];
        TimerDispatcher.latency = 120000L;
        TimerDispatcher.defaultLog = null;
    }
}
