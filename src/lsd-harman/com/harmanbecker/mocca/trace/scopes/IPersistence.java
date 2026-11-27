/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.scopes;

import com.harmanbecker.mocca.trace.scopes.ScopeManager;

public interface IPersistence {
    public int loadPersistence(ScopeManager var1);

    public boolean storePersistence(ScopeManager var1);
}

