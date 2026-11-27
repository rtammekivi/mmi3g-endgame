/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.tasks;

import de.audi.tghu.redengineering.app.ie.IEApp;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import java.util.ListIterator;

public class ExportTask
extends IETask {
    public ExportTask(IEApp iEApp, ListIterator listIterator) {
        super(iEApp, listIterator, "ExportTask");
    }

    void startNexTask() {
        this.getNextIEClient().startExport(this);
    }

    void finished(boolean bl) {
        this.ieApp.exportFinished(bl);
    }
}

