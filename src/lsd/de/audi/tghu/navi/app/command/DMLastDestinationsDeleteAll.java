/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class DMLastDestinationsDeleteAll
extends Command {
    public void execute() {
        try {
            Command.logChannel.log(1000000, 262504);
            Navigation.getInstance().getDSINav().dmLastDestinationsDeleteAll();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void dmResult(long l, long l2) {
        Command.logChannel.log(10000000, 262505, l, l2);
        super.dmResult(l, l2);
        this.getCommandList().commandFinished();
    }
}

