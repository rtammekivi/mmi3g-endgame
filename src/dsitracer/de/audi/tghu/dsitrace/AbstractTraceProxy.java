// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace;

import java.util.Dictionary;

public abstract class AbstractTraceProxy
{
    public static final Class[] YY_CONSTRUCTOR_SIGNATUR;
    public static final int YY_TRACE_MODE_OFF = 0;
    public static final int YY_TRACE_MODE_SMALL = 1;
    public static final int YY_TRACE_MODE_FULL = 2;
    protected int yyTraceMode;
    protected int yyInstanceId;
    protected Object yyDestService;
    protected ITraceRegistry yyRegistry;
    
    public AbstractTraceProxy(final ITraceRegistry yyRegistry, final int yyInstanceId, final Object yyDestService, final Dictionary dictionary) {
        this.yyRegistry = yyRegistry;
        this.yyInstanceId = yyInstanceId;
        this.yyDestService = yyDestService;
        this.yyTraceMode = 0;
        final Object value = dictionary.get("trace.settings");
        if (value != null && value instanceof String) {
            TraceConfigurator.Settings settings = new TraceConfigurator.Settings((String)value);
            this.yyTraceMode = settings.getFormat(yyInstanceId);
        }
    }
    
    protected AbstractTraceProxy(final ITraceRegistry yyRegistry, final int yyInstanceId, final Object yyDestService, final int yyTraceMode) {
        this.yyRegistry = yyRegistry;
        this.yyInstanceId = yyInstanceId;
        this.yyDestService = yyDestService;
        this.yyTraceMode = yyTraceMode;
    }
    
    public int yyGetServiceInstanceId() {
        return this.yyInstanceId;
    }
    
    protected final void yyAppend(final ITraceEvent traceEvent) {
        this.yyRegistry.callAppenders(traceEvent);
    }
    
    public void yySetTraceMode(final int yyTraceMode) {
        if (0 >= yyTraceMode && yyTraceMode <= 2) {
            this.yyTraceMode = yyTraceMode;
        }
    }
    
    static {
        YY_CONSTRUCTOR_SIGNATUR = new Class[] { ITraceRegistry.class, Integer.TYPE, Object.class, Dictionary.class };
    }
}
