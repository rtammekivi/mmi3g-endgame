/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.ITraceAppender;
import de.audi.tghu.dsitrace.ITraceAppenderDelegate;
import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.TraceServerLog;
import java.util.Properties;
import java.util.Vector;

public class DefaultAppenderDelegate
implements ITraceAppenderDelegate {
    private Vector appenderList = new Vector(3);
    protected boolean closed = false;
    protected ITraceAppender[] appenders;

    public void activateOptions(Properties properties) throws Exception {
        this.appenders = new ITraceAppender[this.appenderList.size()];
        this.appenderList.toArray(this.appenders);
        this.appenderList.clear();
        this.appenderList = null;
    }

    public void close() {
        if (this.closed) {
            return;
        }
        this.closed = true;
        int n = this.appenders.length;
        ITraceAppender iTraceAppender;
        for (int i = 0; i < n; ++i) {
            try {
                iTraceAppender = this.appenders[i];
                iTraceAppender.close();
            }
            catch (Throwable throwable) {
                TraceServerLog.error("Closing appender " + this.appenders[i].getName() + " failed", throwable);
            }
        }
    }

    public void doAppend(ITraceEvent iTraceEvent) {
        if (this.closed) {
            return;
        }
        int n = this.appenders.length;
        ITraceAppender iTraceAppender;
        for (int i = 0; i < n; ++i) {
            iTraceAppender = this.appenders[i];
            iTraceAppender.doAppend(iTraceEvent);
        }
    }

    public void addAppender(ITraceAppender iTraceAppender) {
        if (iTraceAppender == null) {
            return;
        }
        if (!this.appenderList.contains(iTraceAppender)) {
            this.appenderList.addElement(iTraceAppender);
        }
        this.appenderList.addElement(iTraceAppender);
    }
}

