/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.log;

import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.log.LogEntry;
import de.audi.atip.log.LogSink;
import java.util.HashMap;
import java.util.Map;

public abstract class AbstractLogSink
implements LogSink {
    private static final int defaultLevel = 0;
    private Map availableChannels = null;
    private Map config = new HashMap();
    private LogChannelFactory owner = null;

    public final void registerFactory(LogChannelFactory logChannelFactory) {
        this.owner = logChannelFactory;
    }

    public void setAvailableChannel(Map map) {
        this.availableChannels = map;
    }

    public Map getAvailableChannel() {
        return this.availableChannels;
    }

    public void setConfiguration(Map map) {
        if (map == null) {
            throw new IllegalArgumentException();
        }
        this.config = map;
        if (this.owner != null) {
            this.owner.updateChannelConfiguration();
        }
    }

    public Map getConfiguration() {
        return this.config;
    }

    public int getLogThreshold(String string) {
        if (this.getConfiguration().containsKey((Object)string)) {
            return ((Integer)this.getConfiguration().get((Object)string)).intValue();
        }
        if (this.getConfiguration().containsKey((Object)"all")) {
            return ((Integer)this.getConfiguration().get((Object)"all")).intValue();
        }
        return 0;
    }

    public abstract void writeLog(LogEntry var1);
}

