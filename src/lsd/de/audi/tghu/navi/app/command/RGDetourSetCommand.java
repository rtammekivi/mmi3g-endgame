/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class RGDetourSetCommand
extends Command {
    private int meters;

    public RGDetourSetCommand(int n) {
        this.meters = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262609, (long)this.meters);
            Navigation.getInstance().getDSINav().rgDetourSet(this.meters);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

