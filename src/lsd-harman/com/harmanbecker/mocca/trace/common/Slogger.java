// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.mocca.trace.common;

import com.harmanbecker.slog.Slog;
import com.harmanbecker.slog.SlogStream;

public class Slogger
{
    public static final int SLOG_MINOR = 1;
    public static final int SLOG_MAJOR = 20003;
    private SlogStream slogStream;
    private Slog slog;
    private static Object guard;
    private static Slogger instance;
    
    private Slogger() {
        this.slogStream = new SlogStream();
        this.slog = new Slog(this.slogStream.getOutputStream());
    }
    
    public static Slogger getInstance() {
        synchronized (Slogger.guard) {
            if (Slogger.instance == null) {
                Slogger.instance = new Slogger();
            }
        }
        return Slogger.instance;
    }
    
    public void log(final byte b, final int n, final int n2, final String s) {
        this.slog.log(b, n, n2, s);
    }
    
    static {
        Slogger.guard = new Object();
    }
}
