/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.common;

import com.harmanbecker.mocca.trace.common.TraceServerMessage;

public interface IMessageCreator {
    public TraceServerMessage createProgress(byte var1, int var2);

    public TraceServerMessage createProcessInfo(String var1, int var2, boolean var3);

    public TraceServerMessage createReply(byte var1, int var2);

    public TraceServerMessage createScopeInfo(int var1, String var2, byte var3, byte var4);

    public TraceServerMessage createScopeInfo(byte var1, int var2, String var3, byte var4, byte var5);

    public TraceServerMessage createDebugMessage(String var1, byte var2, int var3);

    public TraceServerMessage createLogMessage(byte var1, int var2, String var3);
}

