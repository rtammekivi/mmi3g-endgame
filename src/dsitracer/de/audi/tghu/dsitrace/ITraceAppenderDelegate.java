/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.ITraceAppender;
import de.audi.tghu.dsitrace.ITraceEvent;
import java.util.Properties;

public interface ITraceAppenderDelegate {
    public void activateOptions(Properties var1) throws Exception;

    public void close();

    public void doAppend(ITraceEvent var1);

    public void addAppender(ITraceAppender var1);
}

