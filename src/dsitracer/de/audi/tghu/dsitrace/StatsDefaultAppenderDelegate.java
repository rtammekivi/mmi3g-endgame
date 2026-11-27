/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.ITraceAppender;
import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.TraceActivator;
import de.audi.tghu.dsitrace.TraceStats;
import de.audi.tghu.dsitrace.appender.DefaultAppenderDelegate;

class StatsDefaultAppenderDelegate
extends DefaultAppenderDelegate {
    private TraceStats stats;

    public StatsDefaultAppenderDelegate(TraceStats traceStats) {
        if (traceStats == null) {
            traceStats = new TraceStats();
        }
        this.stats = traceStats;
    }

    public TraceStats getStats() {
        return this.stats;
    }

    public void doAppend(ITraceEvent iTraceEvent) {
        if (this.closed) {
            return;
        }
        int n;
        ITraceAppender iTraceAppender;
        if (iTraceEvent instanceof TraceActivator.InternalTraceEvent) {
            n = this.appenders.length;
            for (int i = 0; i < n; ++i) {
                iTraceAppender = this.appenders[i];
                iTraceAppender.doAppend(iTraceEvent);
            }
        } else {
            n = this.appenders.length;
            long l = System.currentTimeMillis();
            for (int i = 0; i < n; ++i) {
                iTraceAppender = this.appenders[i];
                iTraceAppender.doAppend(iTraceEvent);
            }
            long l2 = System.currentTimeMillis() - l;
            this.stats.addEvent(iTraceEvent.length(), l2);
        }
    }
}

