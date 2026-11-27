/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.storage;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class RmRouteDeleteAllCommand
extends Command {
    private int rmID;

    public RmRouteDeleteAllCommand(int n) {
        this.rmID = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262695, (long)this.rmID);
            Navigation.getInstance().getDSINav().rmRouteDeleteAll(this.rmID);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void rmRouteDeleteAllResult(int n) {
        Command.logChannel.log(10000000, 262696, (long)n);
        if (n == 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

