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

public class SetScopeFilterRange
extends ACommandHandler {
    private final ScopeManager mScopeManager;
    private final IConfigurationProvider mConfig;

    public SetScopeFilterRange(IMessageCreator iMessageCreator, ScopeManager scopeManager, IConfigurationProvider iConfigurationProvider) {
        super(iMessageCreator);
        this.mScopeManager = scopeManager;
        this.mConfig = iConfigurationProvider;
    }

    public void execute(int n, OutputStream outputStream) {
        int n2 = ByteOperations.getLoShortUnsigned(n);
        int n3 = ByteOperations.getLoByteUnsigned((short)ByteOperations.getHiShortUnsigned(n));
        int n4 = ByteOperations.getHiByteUnsigned((short)ByteOperations.getHiShortUnsigned(n));
        ScopeDefinition scopeDefinition = null;
        for (int i = 0; i < n4; ++i) {
            scopeDefinition = this.mScopeManager.getScopeDefinition(n2 + i);
            scopeDefinition.setMessageFilter((byte)n3);
            this.mConfig.updateConfig(scopeDefinition.getName(), n3 & 0xFF);
        }
    }
}

