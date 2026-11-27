/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.log;

import de.audi.atip.log.AbstractLogSink;
import de.audi.atip.log.LogEntry;
import de.audi.atip.log.LogSink;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import java.io.PrintStream;
import java.util.HashMap;
import java.util.Map;

public class StandardConsoleSink
extends AbstractLogSink
implements LogSink,
MessageListener {
    private static HashMap hmiConfig = null;
    private Map backup;
    private boolean hmiLogActivated;

    public StandardConsoleSink() {
        this.getConfiguration().put("all", new Integer(10000));
        this.backup = this.getConfiguration();
        this.hmiLogActivated = false;
    }

    private static final HashMap getHmiConfig() {
        if (hmiConfig == null) {
            hmiConfig = new HashMap();
            hmiConfig.put("all", new Integer(100000000));
        }
        return hmiConfig;
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void processMessage(int n) {
        if (n == 1) {
            if (this.hmiLogActivated) {
                this.setConfiguration(this.backup);
                this.hmiLogActivated = false;
            } else {
                this.backup = this.getConfiguration();
                this.setConfiguration(StandardConsoleSink.getHmiConfig());
                this.hmiLogActivated = true;
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void writeLog(LogEntry logEntry) {
        if (logEntry != null) {
            synchronized (System.err) {
                logEntry.print(System.err);
                System.err.println();
            }
        }
    }
}

