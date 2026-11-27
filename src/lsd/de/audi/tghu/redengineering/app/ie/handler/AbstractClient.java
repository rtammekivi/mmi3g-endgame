/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.handler;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.redengineering.app.ie.tasks.IETask;
import java.io.File;

public abstract class AbstractClient
implements IEClient {
    static final int DSI_IDLE = 0;
    static final int DSI_ACTIVE = 1;
    private int dsiState = 0;
    private IETask ieTask;
    final LogChannel lc;
    final String file;

    AbstractClient(LogChannel logChannel, File file) {
        this.lc = logChannel;
        this.file = file.getAbsolutePath();
    }

    public void asyncException(int n, String string, int n2) {
        this.lc.log(10000, this + ".asyncException(%2, %1, %3)", (Object)string, (long)n, (long)n2);
        if (this.dsiState == 1) {
            this.dsiState = 0;
            try {
                this.ieTask.updateClientResult(this, this.file, false);
            }
            catch (NullPointerException nullPointerException) {
                this.lc.log(10000, this + ".asyncException(): No IERunner found!");
            }
        }
    }

    void setTask(IETask iETask) {
        this.ieTask = iETask;
    }

    IETask getTask() {
        return this.ieTask;
    }

    void setDSIState(int n) {
        this.dsiState = n;
    }
}

