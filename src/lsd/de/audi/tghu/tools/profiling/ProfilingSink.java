/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tools.profiling;

import de.audi.atip.log.AbstractLogSink;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogEntry;
import de.audi.tghu.tools.profiling.NativeProfAdapter;

public class ProfilingSink
extends AbstractLogSink {
    LogChannel logger;
    NativeProfAdapter adapter = NativeProfAdapter.getInstance();

    public ProfilingSink() {
        if (this.adapter == null) {
            return;
        }
        this.getConfiguration().put("Benchmark", new Integer(100000000));
        this.getConfiguration().put("Ext.Benchmark", new Integer(100000000));
    }

    public void writeLog(LogEntry logEntry) {
        try {
            this.adapter.createKernelUserEvent(logEntry.getMsg());
        }
        catch (Exception exception) {
            exception.printStackTrace();
        }
    }
}

