/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.offroad;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class TrDeleteAllTracesCommand
extends Command {
    public void execute() {
        try {
            Command.logChannel.log(10000000, 262610);
            Navigation.getInstance().getDSINav().trDeleteAllTraces();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void trDeleteAllTracesResult(int n, int n2) {
        Command.logChannel.log(10000000, 262611, (long)n, (long)n2);
        if (n == 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

