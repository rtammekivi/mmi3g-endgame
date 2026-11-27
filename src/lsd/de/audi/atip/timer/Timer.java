// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.timer;

import de.audi.atip.log.LogChannel;

public class Timer
{
    public static final String DEFAULT_THREAD_NAME = "timer";
    public static final int DEFAULT_PRIORITY = 5;
    private static final int MAX_RETRIES = 1;
    private static int instcount;
    private int myid;
    private TimerListener listener;
    private long duration;
    private boolean single;
    private int prio;
    private String name;
    private LogChannel log;
    TimerDispatcher disp;
    private long started;
    private long due;
    private Timer next;
    private int abortCount;
    
    public Timer(final long n, final boolean b, final TimerListener timerListener) {
        this.single = true;
        this.disp = null;
        this.abortCount = 0;
        this.init("timer " + Timer.instcount, 5, TimerDispatcher.defaultLog, timerListener, n, b);
    }
    
    public Timer(final String s, final long n, final boolean b, final TimerListener timerListener) {
        this.single = true;
        this.disp = null;
        this.abortCount = 0;
        this.init(s, 5, TimerDispatcher.defaultLog, timerListener, n, b);
    }
    
    public Timer(final String s, final int n, final LogChannel logChannel, final TimerListener timerListener, final long n2, final boolean b) {
        this.single = true;
        this.disp = null;
        this.abortCount = 0;
        this.init(s, n, logChannel, timerListener, n2, b);
    }
    
    private void init(final String name, final int priority, final LogChannel logger, final TimerListener timerListener, final long delay, final boolean singleShot) {
        this.setLogger(logger);
        this.setName(name);
        this.setPriority(priority);
        this.setTimerListener(timerListener);
        this.setDelay(delay);
        this.setSingleShot(singleShot);
        this.myid = Timer.instcount++;
        this.deactivate();
    }
    
    private void doCheckedStart() {
        final TimerDispatcher forPriority = TimerDispatcher.getForPriority(this.getPriority());
        synchronized (forPriority) {
            if (this.isActive()) {
                throw new UnsupportedOperationException("can not start already running timer!");
            }
            this.disp = forPriority;
            this.doStart();
        }
    }
    
    private void doStart() {
        if (this.log != null) {
            this.log.log(10000000, 1966210, this.disp, this);
        }
        Timer next = this.disp.getQueue();
        final long currentTimeMillis = System.currentTimeMillis();
        this.started = currentTimeMillis;
        this.due = currentTimeMillis + this.getDelay();
        if (next == null || this.getDue() < next.getDue()) {
            this.next = next;
            this.disp.setQueue(this);
        }
        else {
            while (next.getNext() != null && this.getDue() > next.getNext().getDue()) {
                next = next.getNext();
            }
            this.next = next.getNext();
            next.next = this;
        }
    }
    
    private boolean doCancel() {
        if (!this.isActive()) {
            return false;
        }
        try {
            synchronized (this.disp) {
                if (!this.isActive()) {
                    return false;
                }
                if (this.log != null) {
                    this.log.log(10000000, 1966211, this.disp, this);
                }
                Timer timer = this.disp.getQueue();
                if (timer == this) {
                    this.disp.setQueue(this.getNext());
                }
                else {
                    Timer timer2 = null;
                    while (timer != null && timer != this) {
                        timer2 = timer;
                        timer = timer.getNext();
                    }
                    if (timer != null) {
                        timer2.next = timer.getNext();
                    }
                }
                this.deactivate();
            }
        }
        catch (final NullPointerException ex) {
            if (this.log != null) {
                this.log.log(10000000, "cancelTimer %1 failed, cancled by other thread in parallel", this);
            }
            return false;
        }
        return true;
    }
    
    public void start() throws UnsupportedOperationException {
        this.doCheckedStart();
    }
    
    public synchronized void restart() throws UnsupportedOperationException {
        this.doCancel();
        this.doCheckedStart();
    }
    
    public void cancel() {
        if (this.doCancel()) {
            this.listener.cancelTimer(this);
            if (this.log != null) {
                this.log.log(10000000, 1966212, this);
            }
        }
    }
    
    public final boolean isCanceled() {
        return !this.isActive();
    }
    
    public final boolean isRunning() {
        return this.isActive();
    }
    
    public final long getDelay() {
        return this.duration;
    }
    
    public final void setDelay(final long duration) {
        if (duration <= 0L) {
            throw new IllegalArgumentException();
        }
        this.duration = duration;
    }
    
    private final void setLogger(final LogChannel log) {
        this.log = log;
    }
    
    public void setTimerListener(final TimerListener listener) {
        if (listener == null) {
            throw new IllegalArgumentException();
        }
        this.listener = listener;
    }
    
    public TimerListener getTimerListener() {
        return this.listener;
    }
    
    public final String getName() {
        return this.name;
    }
    
    public final void setName(final String name) {
        if (name == null) {
            throw new IllegalArgumentException();
        }
        this.name = name;
    }
    
    public final void setPriority(final int prio) {
        if (prio < 1 || prio > 10) {
            throw new IllegalArgumentException();
        }
        this.prio = prio;
    }
    
    public final int getPriority() {
        return this.prio;
    }
    
    public int getUniqueId() {
        return this.myid;
    }
    
    private final boolean isSingleShot() {
        return this.single;
    }
    
    private final void setSingleShot(final boolean single) {
        this.single = single;
    }
    
    public String toString() {
        return "Timer-" + this.myid + " [" + this.getName() + ", " + this.duration + "]";
    }
    
    private final boolean isActive() {
        return this.disp != null;
    }
    
    private final void deactivate() {
        this.disp = null;
        this.started = 0L;
        this.due = 0L;
    }
    
    protected final long getDue() {
        return this.due;
    }
    
    protected final Timer getNext() {
        return this.next;
    }
    
    protected void prepareTrigger() {
        final long n = System.currentTimeMillis() - this.started;
        if (this.log != null) {
            this.log.log(10000000, 1966213, this, n);
        }
        if (this.isSingleShot()) {
            this.deactivate();
        }
        else {
            this.doStart();
        }
        this.abortCount = 0;
    }
    
    protected void trigger() {
        this.listener.fireTimer(this);
    }
    
    protected void failed() {
        this.deactivate();
        if (this.log != null) {
            this.log.log(10000000, 1966214, this, System.currentTimeMillis() - this.started);
        }
        if (++this.abortCount > 1) {
            if (this.log != null) {
                this.log.log(100000000, 1966215, this, this.abortCount);
            }
            this.listener.cancelTimer(this);
        }
        else {
            if (this.log != null) {
                this.log.log(100000000, 1966216, this, this.abortCount);
            }
            this.start();
        }
    }
    
    static {
        Timer.instcount = 0;
    }
}
