/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.IErrorHandler;
import de.audi.tghu.dsitrace.ITraceEvent;
import java.util.Properties;

public interface ITraceAppender {
    public void activateOptions(Properties var1) throws Exception;

    public void close();

    public void doAppend(ITraceEvent var1);

    public String getName();

    public void setName(String var1);

    public void setErrorHandler(IErrorHandler var1);

    public IErrorHandler getErrorHandler();
}

