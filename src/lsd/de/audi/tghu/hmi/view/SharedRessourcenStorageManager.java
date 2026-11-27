/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.SharedRessourcenStorage;
import java.util.HashMap;
import java.util.Iterator;

public class SharedRessourcenStorageManager {
    private HMITerminalImpl terminal;
    private HashMap storages = new HashMap();

    protected SharedRessourcenStorageManager(HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
    }

    public SharedRessourcenStorage getStorage(String string, int n, int n2, int n3) {
        SharedRessourcenStorage sharedRessourcenStorage = (SharedRessourcenStorage)this.storages.get(string);
        if (sharedRessourcenStorage == null) {
            sharedRessourcenStorage = new SharedRessourcenStorage(this.terminal.getHWGManager(), n, n2, n3);
            this.storages.put(string, sharedRessourcenStorage);
        }
        return sharedRessourcenStorage;
    }

    public void destroyRessources() {
        Iterator iterator = this.storages.values().iterator();
        while (iterator.hasNext()) {
            SharedRessourcenStorage sharedRessourcenStorage = (SharedRessourcenStorage)iterator.next();
            sharedRessourcenStorage.destroyRessources();
        }
        this.storages.clear();
    }
}

