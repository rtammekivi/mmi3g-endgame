/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

public final class TraceStats {
    long apEventCount;
    long apMinTime;
    long apMaxTime;
    long apTotalTime;
    long apMinSize;
    long apMaxSize;
    long apTotalSize;
    long apTotalDropped;

    public TraceStats() {
        this.reset();
    }

    public synchronized TraceStats getSnapshot() {
        TraceStats traceStats = new TraceStats();
        traceStats.apEventCount = this.apEventCount;
        traceStats.apMinTime = this.apMinTime;
        traceStats.apMaxTime = this.apMaxTime;
        traceStats.apTotalTime = this.apTotalTime;
        traceStats.apMinSize = this.apMinSize;
        traceStats.apMaxSize = this.apMaxSize;
        traceStats.apTotalSize = this.apTotalSize;
        traceStats.apTotalDropped = this.apTotalDropped;
        return traceStats;
    }

    public synchronized void reset() {
        this.apEventCount = 0L;
        this.apMinTime = Long.MAX_VALUE;
        this.apMaxTime = 0L;
        this.apTotalTime = 0L;
        this.apMinSize = Long.MAX_VALUE;
        this.apMaxSize = 0L;
        this.apTotalSize = 0L;
        this.apTotalDropped = 0L;
    }

    public synchronized void addEvent(int n, long l) {
        ++this.apEventCount;
        this.apTotalTime += l;
        if (l > this.apMaxTime) {
            this.apMaxTime = l;
        }
        this.apTotalSize += (long)n;
        if ((long)n < this.apMinSize) {
            this.apMinSize = n;
        }
        if ((long)n > this.apMaxSize) {
            this.apMaxSize = n;
        }
    }

    public long getEventCount() {
        return this.apEventCount;
    }

    public long getEventMinTime() {
        return this.apMinTime == Long.MAX_VALUE ? 0L : this.apMinTime;
    }

    public long getEventMaxTime() {
        return this.apMaxTime;
    }

    public long getEventTotalTime() {
        return this.apTotalTime;
    }

    public synchronized float getEventAverageTime() {
        return (float)this.apTotalTime / (float)this.apEventCount;
    }

    public long getEventMinSize() {
        return this.apMinSize == Long.MAX_VALUE ? 0L : this.apMinSize;
    }

    public long getEventMaxSize() {
        return this.apMaxSize;
    }

    public long getEventTotalSize() {
        return this.apTotalSize;
    }

    public synchronized float getEventAveragSize() {
        return (float)this.apTotalSize / (float)this.apEventCount;
    }

    public long getEventDropCount() {
        return this.apTotalDropped;
    }

    public synchronized void incrementDropCount(int n) {
        this.apTotalDropped += (long)n;
    }
}

