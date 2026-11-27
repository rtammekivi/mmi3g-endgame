// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.ITraceEvent;
import java.util.Properties;
import java.lang.reflect.Method;

public class GNLogAppender extends AppenderSkeleton
{
    private Object logger;
    private Method traceMethod;
    private Object[] traceArgs;
    
    public GNLogAppender() {
        this.logger = null;
        this.traceMethod = null;
        this.traceArgs = null;
    }
    
    public void activateOptions(final Properties properties) throws Exception {
        final Class forName = Class.forName("com.harmanbecker.trace.Tracer");
        if (forName != null) {
            Method method = forName.getMethod("getTracer", new Class[] { String.class });
            if (method != null) {
                final Object invoke = method.invoke(null, new Object[] { "3Soft" });
                if (invoke != null) {
                    method = forName.getMethod("trace", new Class[] { Integer.TYPE, String.class, String.class });
                    if (method != null) {
                        this.traceMethod = method;
                        this.logger = invoke;
                        this.traceArgs = new Object[] { new Integer(64), "DSITracer", null };
                    }
                }
            }
        }
    }
    
    protected void append(final ITraceEvent traceEvent) {
        this.logToGN(traceEvent.toString());
    }
    
    private void logToGN(final String s) {
        try {
            this.traceArgs[2] = s;
            this.traceMethod.invoke(this.logger, this.traceArgs);
        }
        catch (final Throwable t) {
            TraceServerLog.error("GNLogAppender failure on writing event, appender will be closed.");
            this.close();
        }
    }
}
