/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.offroad;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class TrRestartGuidanceAfterRebootCommand
extends Command {
    public void execute() {
        try {
            Command.logChannel.log(10000000, 262620);
            Navigation.getInstance().getDSINav().trRestartGuidanceAfterReboot();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void trRestartGuidanceAfterRebootResult(int n) {
        Command.logChannel.log(10000000, 262621);
        if (n == 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

