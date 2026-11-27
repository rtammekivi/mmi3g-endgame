/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.tasks;

import de.audi.tghu.redengineering.app.ie.IEApp;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import java.util.ListIterator;

public class ImportTask
extends IETask {
    public ImportTask(IEApp iEApp, ListIterator listIterator) {
        super(iEApp, listIterator, "ImportTask");
    }

    void startNexTask() {
        IEClient iEClient = this.getNextIEClient();
        iEClient.startImport(this);
    }

    void finished(boolean bl) {
        this.ieApp.importFinished(bl);
    }
}

