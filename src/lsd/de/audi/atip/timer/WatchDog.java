/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.timer;

import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;

public class WatchDog
implements TimerListener {
    private static final int WATCHDOG_PRIORITY = 10;
    private static final long ONE_DAY = 86400000L;
    private LogChannel log;
    private String name;
    private long timeout;
    private Runnable alarm;
    private boolean active = true;
    private long lastping;
    private Timer timer;

    public WatchDog(String string, long l, LogChannel logChannel, Runnable runnable) {
        this.name = string;
        this.timeout = l;
        this.log = logChannel;
        this.alarm = runnable;
        this.setupTimer();
        this.reset();
    }

    private void setActive(boolean bl) {
        this.active = bl;
    }

    public boolean isActive() {
        return this.active;
    }

    public void reset() {
        if (this.isActive()) {
            this.lastping = System.currentTimeMillis();
            this.timer.restart();
        }
    }

    public void cancel() {
        this.setActive(false);
        this.timer.cancel();
    }

    public void restart() {
        if (!this.isActive()) {
            this.setActive(true);
            this.reset();
        }
    }

    private void setupTimer() {
        this.timer = new Timer("WatchDog." + this.name, 10, this.log, this, this.timeout, true);
    }

    private void check() {
        long l = System.currentTimeMillis();
        if (this.log != null) {
            this.log.log(10000000, 1966205, (Object)this.name, l, this.lastping + this.timeout);
        }
        if (l >= this.lastping + this.timeout) {
            if (l >= this.lastping + this.timeout + 86400000L) {
                this.log.log(100000, 1966206);
            } else {
                this.bark();
            }
            this.setActive(false);
        }
    }

    private void bark() {
        if (this.isActive()) {
            if (this.log != null) {
                this.log.log(10000, 1966207, (Object)this.name);
            }
            if (this.alarm != null) {
                this.alarm.run();
            }
        }
    }

    public void cancelTimer(Timer timer) {
        if (this.log != null) {
            this.log.log(1000000, 1966208, (Object)this.name);
        }
    }

    public void fireTimer(Timer timer) {
        if (this.log != null) {
            this.log.log(1000000, 1966209, (Object)this.name);
        }
        this.check();
    }
}

