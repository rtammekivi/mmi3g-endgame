/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.mocca.trace.scopes;

import com.harmanbecker.mocca.trace.scopes.IPersistence;
import com.harmanbecker.mocca.trace.scopes.ScopeManager;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;

public class BinaryPersistence
implements IPersistence {
    private File persistFile = null;

    public BinaryPersistence(String string) {
        this.persistFile = new File("/HBpersistence/persistTrace" + string + ".bin");
    }

    public int loadPersistence(ScopeManager scopeManager) {
        FileInputStream fileInputStream = null;
        try {
            fileInputStream = new FileInputStream(this.persistFile);
        }
        catch (FileNotFoundException fileNotFoundException) {
            return -1;
        }
        return scopeManager.loadBinaryPersistence(fileInputStream);
    }

    public boolean storePersistence(ScopeManager scopeManager) {
        FileOutputStream fileOutputStream;
        try {
            fileOutputStream = new FileOutputStream(this.persistFile);
        }
        catch (FileNotFoundException fileNotFoundException) {
            return false;
        }
        return scopeManager.storeBinaryPersistence(fileOutputStream);
    }

    public boolean remove() {
        if (this.persistFile.exists()) {
            return this.persistFile.delete();
        }
        return true;
    }
}

