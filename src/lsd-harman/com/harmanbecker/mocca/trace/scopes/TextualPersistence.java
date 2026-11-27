/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.scopes;

import com.harmanbecker.mocca.trace.scopes.IPersistence;
import com.harmanbecker.mocca.trace.scopes.ScopeManager;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;

public class TextualPersistence
implements IPersistence {
    private File persistFile = null;

    public TextualPersistence() {
        this.persistFile = new File("/etc/DefaultScopeJ9.hbtc");
    }

    public int loadPersistence(ScopeManager scopeManager) {
        FileInputStream fileInputStream = null;
        try {
            fileInputStream = new FileInputStream(this.persistFile);
        }
        catch (FileNotFoundException fileNotFoundException) {
            return -1;
        }
        return scopeManager.loadTextualPersistence(fileInputStream);
    }

    public boolean storePersistence(ScopeManager scopeManager) {
        return false;
    }
}

