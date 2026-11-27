/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.commands;

import com.harmanbecker.mocca.trace.commands.ACommandHandler;
import com.harmanbecker.mocca.trace.scopes.ScopeManager;
import com.harmanbecker.trace.IConfigurationProvider;
import java.io.OutputStream;

public class SetSilentMode
extends ACommandHandler {
    private final ScopeManager mScopeManager;
    private final IConfigurationProvider mConfig;

    public SetSilentMode(ScopeManager scopeManager, IConfigurationProvider iConfigurationProvider) {
        super(null);
        this.mScopeManager = scopeManager;
        this.mConfig = iConfigurationProvider;
    }

    public void execute(int n, OutputStream outputStream) {
        this.mScopeManager.setProcessSilent(0 != n);
        this.mConfig.updateConfig(0 != n);
    }
}

