/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.commands;

import com.harmanbecker.mocca.trace.commands.ACommandHandler;
import com.harmanbecker.mocca.trace.common.IMessageCreator;
import com.harmanbecker.mocca.trace.scopes.ScopeManager;
import java.io.OutputStream;

public class GetProcessInfo
extends ACommandHandler {
    private final ScopeManager mScopeManager;

    public GetProcessInfo(IMessageCreator iMessageCreator, ScopeManager scopeManager) {
        super(iMessageCreator);
        this.mScopeManager = scopeManager;
    }

    public void execute(int n, OutputStream outputStream) {
        this.getMessageCreator().createProcessInfo(this.mScopeManager.getProcessName(), this.mScopeManager.getScopeCount(), this.mScopeManager.isProcessSilent()).send(outputStream);
    }
}

