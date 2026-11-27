/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.commands;

import com.harmanbecker.mocca.trace.commands.ACommandHandler;
import com.harmanbecker.mocca.trace.common.ByteOperations;
import com.harmanbecker.mocca.trace.common.IMessageCreator;
import com.harmanbecker.mocca.trace.scopes.ScopeDefinition;
import com.harmanbecker.mocca.trace.scopes.ScopeManager;
import com.harmanbecker.trace.IConfigurationProvider;
import java.io.OutputStream;

public class SetScopeFilter
extends ACommandHandler {
    private final ScopeManager mScopeManager;
    private final IConfigurationProvider mConfig;

    public SetScopeFilter(IMessageCreator iMessageCreator, ScopeManager scopeManager, IConfigurationProvider iConfigurationProvider) {
        super(iMessageCreator);
        this.mScopeManager = scopeManager;
        this.mConfig = iConfigurationProvider;
    }

    public void execute(int n, OutputStream outputStream) {
        int n2 = ByteOperations.getLoShortUnsigned(n);
        byte by = (byte)ByteOperations.getLoByteUnsigned((short)ByteOperations.getHiShortUnsigned(n));
        ScopeDefinition scopeDefinition = this.mScopeManager.getScopeDefinition(n2);
        scopeDefinition.setMessageFilter(by);
        this.mConfig.updateConfig(scopeDefinition.getName(), by & 0xFF);
    }
}

