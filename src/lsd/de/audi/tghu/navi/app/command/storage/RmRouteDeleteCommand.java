/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.storage;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class RmRouteDeleteCommand
extends Command {
    private int rmID;
    private long routeID;

    public RmRouteDeleteCommand(int n, long l) {
        this.rmID = n;
        this.routeID = l;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262701, (long)this.rmID, this.routeID);
            Navigation.getInstance().getDSINav().rmRouteDelete(this.rmID, this.routeID);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void rmRouteDeleteResult(int n) {
        Command.logChannel.log(10000000, 262702, (long)n);
        if (n == 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

