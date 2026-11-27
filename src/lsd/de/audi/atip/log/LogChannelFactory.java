/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.log;

import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogEntry;
import de.audi.atip.log.LogSink;
import java.util.Map;

public interface LogChannelFactory {
    public Map getAvailableChannels();

    public LogChannel getLogChannel(String var1);

    public void deleteChannel(String var1);

    public void updateChannelConfiguration();

    public void log(LogEntry var1);

    public void deinit();

    public LogSink addLogSink(LogSink var1);

    public void removeLogSink(LogSink var1);
}

