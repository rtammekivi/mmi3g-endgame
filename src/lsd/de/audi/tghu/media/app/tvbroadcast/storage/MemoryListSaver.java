/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast.storage;

import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.media.app.tvbroadcast.MemoryList;
import de.audi.tghu.media.app.tvbroadcast.storage.TVStorage;

public class MemoryListSaver
implements Runnable {
    private final MemoryList memoryList;
    private final TVStorage storage;
    private boolean saveRequests = false;
    private boolean currentlySaving = false;

    public MemoryListSaver(MemoryList memoryList, TVStorage tVStorage) {
        this.memoryList = memoryList;
        this.storage = tVStorage;
    }

    public void save() {
        this.saveRequests = true;
        if (!this.currentlySaving) {
            ATIPThreadPool.getDefault().execute(this);
        }
    }

    public void run() {
        this.currentlySaving = true;
        Thread.currentThread().setName(Thread.currentThread().getName() + "TV MemoryList Saver");
        while (this.saveRequests) {
            this.saveRequests = false;
            this.storage.saveMemoryList(this.memoryList.getServices());
        }
        this.currentlySaving = false;
    }
}

