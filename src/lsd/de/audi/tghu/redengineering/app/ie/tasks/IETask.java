/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.tasks;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.ie.IEApp;
import de.audi.tghu.redengineering.app.ie.IEClient;
import java.util.ListIterator;

public abstract class IETask {
    private final ListIterator ieClients;
    protected final IEApp ieApp;
    protected final LogChannel lc;
    protected final String label;
    private boolean success;

    public IETask(IEApp iEApp, ListIterator listIterator, String string) {
        this.ieApp = iEApp;
        this.ieClients = listIterator;
        this.lc = iEApp.getLogChannel();
        this.label = string;
        this.lc.log(10000000, 0x110099, (Object)this.label);
    }

    public void start() {
        this.lc.log(10000000, 1114266, (Object)this.label);
        this.success = false;
        this.startNexTask();
    }

    abstract void startNexTask();

    abstract void finished(boolean var1);

    protected IEClient getNextIEClient() {
        return (IEClient)this.ieClients.next();
    }

    public void updateClientResult(IEClient iEClient, String string, boolean bl) {
        this.lc.log(10000000, this.label + ".updateClientResult(%2, %3, %1) ", bl, (Object)iEClient, (Object)string);
        if (bl) {
            this.success = true;
        }
        if (this.ieClients.hasNext()) {
            this.ieApp.updateProgressbar();
            this.startNexTask();
        } else {
            this.finished(this.success);
        }
    }
}

