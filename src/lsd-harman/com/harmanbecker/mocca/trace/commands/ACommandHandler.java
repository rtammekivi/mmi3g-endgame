/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.commands;

import com.harmanbecker.mocca.trace.commands.ITraceCommandHandler;
import com.harmanbecker.mocca.trace.common.IMessageCreator;
import com.harmanbecker.mocca.trace.common.SlogCapable;

public abstract class ACommandHandler
extends SlogCapable
implements ITraceCommandHandler {
    private final IMessageCreator mMessageCreator;

    protected ACommandHandler(IMessageCreator iMessageCreator) {
        this.mMessageCreator = iMessageCreator;
    }

    protected IMessageCreator getMessageCreator() {
        return this.mMessageCreator;
    }
}

