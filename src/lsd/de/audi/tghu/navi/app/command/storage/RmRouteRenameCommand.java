/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.storage;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class RmRouteRenameCommand
extends Command {
    private int rmID;
    private long routeID;
    private String name;

    public RmRouteRenameCommand(int n, long l, String string) {
        this.rmID = n;
        this.routeID = l;
        this.name = string;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262697, (Object)this.name, (long)this.rmID, this.routeID);
            Navigation.getInstance().getDSINav().rmRouteRename(this.rmID, this.routeID, this.name);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void rmRouteRenameResult(int n) {
        Command.logChannel.log(10000000, 262698, (long)n);
        if (n != 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

