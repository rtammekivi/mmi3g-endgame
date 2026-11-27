/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.trace;

import com.harmanbecker.trace.IConfigurationListener;
import com.harmanbecker.trace.IConfigurationProvider;
import com.harmanbecker.trace.ITraceAdapter;
import com.harmanbecker.trace.TraceAdapter;
import java.util.HashMap;

public final class Tracer
implements IConfigurationProvider {
    public static final int TRACE_ERROR = 2;
    public static final int TRACE_WARN = 32;
    public static final int TRACE_MSG = 64;
    static ITraceAdapter impl = TraceAdapter.getInstance();
    static IConfigurationProvider config = TraceAdapter.getInstance();
    private String scope;
    private static HashMap tracerByScope = new HashMap();
    private static final String MSG1 = "The scope must not be null or of zero length";
    private static final String MSG2 = "The message must not be null or of zero length";
    private static final String MSG3 = "The level must be one of the TRACE_ constants, but is ";

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static Tracer getTracer(String string) {
        if (string == null || string.length() == 0) {
            throw new IllegalArgumentException(MSG1);
        }
        synchronized (tracerByScope) {
            Tracer tracer = (Tracer)tracerByScope.get(string);
            if (tracer == null) {
                tracer = new Tracer(string);
                tracerByScope.put(string, tracer);
                impl.announceScope(string);
            }
            return tracer;
        }
    }

    private Tracer(String string) {
        this.scope = string;
    }

    public void warn(String string) {
        impl.trace((byte)32, this.scope, string);
    }

    public void error(String string) {
        impl.trace((byte)2, this.scope, string);
    }

    public void msg(String string) {
        impl.trace((byte)64, this.scope, string);
    }

    public void trace(final int n, final String s, final String s2) {
        if (s == null || s.length() == 0) {
            throw new IllegalArgumentException("The scope must not be null or of zero length");
        }
        if (s2 == null || s2.length() == 0) {
            throw new IllegalArgumentException("The message must not be null or of zero length");
        }
        if (n == 2 || n == 32 || n == 64) {
            Tracer.impl.trace((byte)n, s, s2);
        }
        else {
            throw new IllegalArgumentException("The level must be one of the TRACE_ constants, but is " + n);
        }
    }

    public boolean addConfigListener(IConfigurationListener iConfigurationListener) {
        return config.addConfigListener(iConfigurationListener);
    }

    public boolean removeConfigListener(IConfigurationListener iConfigurationListener) {
        return config.removeConfigListener(iConfigurationListener);
    }

    public void updateConfig(boolean bl) {
        config.updateConfig(bl);
    }

    public void updateConfig(String string, int n) {
        config.updateConfig(string, n);
    }
}

