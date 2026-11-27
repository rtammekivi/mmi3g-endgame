/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.log;

import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.log.LogEntry;
import java.util.Map;

public interface LogSink {
    public void registerFactory(LogChannelFactory var1);

    public void setAvailableChannel(Map var1);

    public Map getAvailableChannel();

    public void setConfiguration(Map var1);

    public Map getConfiguration();

    public int getLogThreshold(String var1);

    public void writeLog(LogEntry var1);
}

