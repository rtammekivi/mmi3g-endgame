/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.log;

import de.audi.tghu.log.LogEntryImpl;
import java.util.ArrayList;

public final class LogEntryFactory {
    private static final short LOGENTRY_POOL_SIZE = 100;
    private static final ArrayList entries = new ArrayList(100);

    protected static synchronized LogEntryImpl getLogEntry() {
        if (entries.isEmpty()) {
            return new LogEntryImpl();
        }
        return (LogEntryImpl)entries.remove(0);
    }

    protected static synchronized void returnLogEntry(LogEntryImpl logEntryImpl) {
        entries.add(logEntryImpl);
    }
}

