/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.commands;

import com.harmanbecker.mocca.trace.commands.ACommandHandler;
import com.harmanbecker.mocca.trace.common.IMessageCreator;
import com.harmanbecker.mocca.trace.scopes.ScopeDefinition;
import com.harmanbecker.mocca.trace.scopes.ScopeManager;
import java.io.OutputStream;

public class GetScopeList
extends ACommandHandler {
    private final ScopeManager mScopeManager;

    public GetScopeList(IMessageCreator iMessageCreator, ScopeManager scopeManager) {
        super(iMessageCreator);
        this.mScopeManager = scopeManager;
    }

    public void execute(int n, OutputStream outputStream) {
        ScopeDefinition[] scopeDefinitionArray = this.mScopeManager.getScopes();
        this.getMessageCreator().createReply((byte)6, scopeDefinitionArray.length).send(outputStream);
        this.getMessageCreator().createProgress((byte)0, scopeDefinitionArray.length).send(outputStream);
        ScopeDefinition scopeDefinition = null;
        for (int i = 0; i < scopeDefinitionArray.length; ++i) {
            scopeDefinition = scopeDefinitionArray[i];
            if (scopeDefinition == null) {
                this.error("Java-Tracer.GetScopeList: scope list contains null entries", null);
                continue;
            }
            this.getMessageCreator().createScopeInfo(i, scopeDefinition.getName(), scopeDefinition.getMessageFilter(), scopeDefinition.getMediaFilter()).send(outputStream);
            this.getMessageCreator().createProgress((byte)1, i).send(outputStream);
        }
    }
}

