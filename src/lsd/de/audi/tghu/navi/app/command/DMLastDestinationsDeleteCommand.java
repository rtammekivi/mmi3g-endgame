/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class DMLastDestinationsDeleteCommand
extends Command {
    private long destId;

    public DMLastDestinationsDeleteCommand(long l) {
        this.destId = l;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262563);
            Navigation.getInstance().getDSINav().dmLastDestinationsDelete(this.destId);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void dmResult(long l, long l2) {
        Command.logChannel.log(10000000, 262564, l, l2);
        super.dmResult(l, l2);
        this.getCommandList().commandFinished();
    }
}

