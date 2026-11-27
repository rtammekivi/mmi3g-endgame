/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.appender.AppenderSkeleton;
import java.util.Properties;

public class NullAppender
extends AppenderSkeleton {
    protected void append(ITraceEvent iTraceEvent) {
    }

    public void activateOptions(Properties properties) throws Exception {
    }
}

