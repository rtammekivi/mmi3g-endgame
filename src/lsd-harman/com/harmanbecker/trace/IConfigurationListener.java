/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.trace;

public interface IConfigurationListener {
    public static final int TRACE_FILTER_NONE = 0;
    public static final int TRACE_FILTER_ERR = 2;
    public static final int TRACE_FILTER_WARN = 32;
    public static final int TRACE_FILTER_MSG = 64;
    public static final int TRACE_FILTER_ALL = 255;

    public void processConfigChanged(boolean var1);

    public void scopeConfigChanged(String var1, int var2);
}

