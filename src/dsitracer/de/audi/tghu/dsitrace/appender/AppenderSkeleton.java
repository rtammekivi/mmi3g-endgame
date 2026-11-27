// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.appender;

import java.util.Properties;
import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import de.audi.tghu.dsitrace.IErrorHandler;
import de.audi.tghu.dsitrace.ITraceAppender;

public abstract class AppenderSkeleton implements ITraceAppender
{
    protected String name;
    protected boolean closed;
    protected IErrorHandler errorHandler;
    protected IExtensionPointRegistry registry;
    
    public AppenderSkeleton() {
        this.closed = false;
        this.errorHandler = new OnlyOnceErrorHandler();
        this.registry = null;
    }
    
    protected abstract void append(final ITraceEvent p0);
    
    public final String getName() {
        return this.name;
    }
    
    public void setName(final String name) {
        this.name = name;
    }
    
    public void close() {
        this.closed = true;
    }
    
    public synchronized void doAppend(final ITraceEvent traceEvent) {
        if (this.closed) {
            TraceServerLog.error("Attempted to append to closed appender named [" + this.name + "].");
            return;
        }
        this.append(traceEvent);
    }
    
    public synchronized void setErrorHandler(final IErrorHandler errorHandler) {
        if (errorHandler == null) {
            TraceServerLog.warn("You have tried to set a null error-handler.");
        }
        else {
            this.errorHandler = errorHandler;
        }
    }
    
    public IErrorHandler getErrorHandler() {
        return this.errorHandler;
    }
    
    static int toInt(final String s, final int n) {
        if (s != null) {
            final String trim = s.trim();
            try {
                return Integer.valueOf(trim).intValue();
            }
            catch (final NumberFormatException ex) {
                TraceServerLog.error("[" + trim + "] is not in proper int form.");
            }
        }
        return n;
    }
    
    static boolean toBoolean(final String s, final boolean b) {
        if (s == null) {
            return b;
        }
        final String trim = s.trim();
        if ("true".equalsIgnoreCase(trim)) {
            return true;
        }
        if ("false".equalsIgnoreCase(trim)) {
            return false;
        }
        return b;
    }
    
    static void log(final String s, final Throwable t) {
        TraceServerLog.debug(s, t);
    }
    
    static void log(final String s) {
        TraceServerLog.debug(s);
    }
    
    static void logError(final String s, final Throwable t) {
        TraceServerLog.error(s, t);
    }
    
    static void logError(final String s) {
        TraceServerLog.error(s);
    }
    
    static void logWarning(final String s, final Throwable t) {
        TraceServerLog.warn(s, t);
    }
    
    static void logWarning(final String s) {
        TraceServerLog.warn(s);
    }
    
    public void setExtensionPointRegistry(final IExtensionPointRegistry registry) {
        this.registry = registry;
    }
    
    private class OnlyOnceErrorHandler implements IErrorHandler
    {
        boolean firstTime;
        
        private OnlyOnceErrorHandler() {
            this.firstTime = true;
        }
        
        public void error(final String s, final Throwable t, final int n) {
            if (this.firstTime) {
                TraceServerLog.error(s, t);
                this.firstTime = false;
            }
        }
        
        public void error(final String s) {
            if (this.firstTime) {
                TraceServerLog.error(s);
                this.firstTime = false;
            }
        }
    }
}
