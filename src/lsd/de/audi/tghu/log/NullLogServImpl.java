/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.log;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.log.LogEntry;
import de.audi.atip.log.LogSink;
import de.audi.atip.log.NullLogChannel;
import de.audi.tghu.log.LogEntryImpl;
import java.util.HashMap;
import java.util.Map;

public final class NullLogServImpl
implements LogChannelFactory {
    private LogChannel resultChannel = new NullLogChannel();

    public NullLogServImpl() {
        LogEntryImpl.setMessageFactory(Framework.getMessageFactory());
    }

    public Map getAvailableChannels() {
        return new HashMap();
    }

    public LogChannel getLogChannel(String string) {
        return this.resultChannel;
    }

    public void deleteChannel(String string) {
    }

    public final void updateChannelConfiguration() {
    }

    public synchronized void deinit() {
    }

    public LogSink addLogSink(LogSink logSink) {
        return logSink;
    }

    public void removeLogSink(LogSink logSink) {
    }

    public void log(LogEntry logEntry) {
    }
}

