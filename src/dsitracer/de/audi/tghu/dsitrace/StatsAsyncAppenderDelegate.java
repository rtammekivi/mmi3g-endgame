/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.TraceActivator;
import de.audi.tghu.dsitrace.TraceStats;
import de.audi.tghu.dsitrace.appender.AsyncAppenderDelegate;

class StatsAsyncAppenderDelegate
extends AsyncAppenderDelegate {
    private TraceStats stats;

    public StatsAsyncAppenderDelegate(TraceStats traceStats) {
        if (traceStats == null) {
            traceStats = new TraceStats();
        }
        this.stats = traceStats;
    }

    public TraceStats getStats() {
        return this.stats;
    }

    protected void append(ITraceEvent iTraceEvent) {
        if (iTraceEvent instanceof TraceActivator.InternalTraceEvent) {
            super.append(iTraceEvent);
        } else {
            long l = System.currentTimeMillis();
            super.append(iTraceEvent);
            long l2 = System.currentTimeMillis() - l;
            this.stats.addEvent(iTraceEvent.length(), l2);
        }
    }

    protected ITraceEvent handleDroppedEvents(int n) {
        this.stats.incrementDropCount(n);
        return super.handleDroppedEvents(n);
    }
}

