/*
 * Decompiled with CFR 0.152.
 */
package de.dreisoft.lsd;

public class LSDWatchdog
implements Runnable {
    private final String name;
    private boolean active = true;
    private Object lock = new Object();
    private long alarmTimeout = Long.MAX_VALUE;
    private String alarmMsg = null;
    private Runnable alarmHandler = null;

    public LSDWatchdog(String string) {
        this.name = string;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void run() {
        this.cancelAlarm();
        long l = this.alarmTimeout - System.currentTimeMillis();
        while (this.active) {
            Object object = this.lock;
            synchronized (object) {
                try {
                    this.lock.wait(l);
                }
                catch (InterruptedException interruptedException) {
                    Thread.interrupted();
                }
                l = this.alarmTimeout - System.currentTimeMillis();
                if (this.alarmMsg != null && l <= 0L) {
                    System.err.println(this.name + " WatchDog Alarm: " + this.alarmMsg);
                    if (this.alarmHandler != null) {
                        this.alarmHandler.run();
                    }
                    this.cancelAlarm();
                    l = this.alarmTimeout - System.currentTimeMillis();
                }
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void stop() {
        this.active = false;
        Object object = this.lock;
        synchronized (object) {
            this.lock.notifyAll();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setAlarm(long l, String string, Runnable runnable) {
        Object object = this.lock;
        synchronized (object) {
            this.alarmTimeout = System.currentTimeMillis() + l;
            this.alarmMsg = string;
            this.alarmHandler = runnable;
            this.lock.notifyAll();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void cancelAlarm() {
        Object object = this.lock;
        synchronized (object) {
            this.alarmTimeout = Long.MAX_VALUE;
            this.alarmMsg = null;
            this.alarmHandler = null;
            this.lock.notifyAll();
        }
    }
}

