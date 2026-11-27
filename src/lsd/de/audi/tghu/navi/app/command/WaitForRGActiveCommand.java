/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.timer.Timer;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.DelayCommand;

public class WaitForRGActiveCommand
extends DelayCommand {
    private static final int MAX_WAIT_DELAY = 20000;

    public WaitForRGActiveCommand() {
        super(20000L);
    }

    public void execute() {
        if (DSIResponseContainer.getInstance().isRgActive()) {
            Command.logChannel.log(10000000, 262467);
            this.getCommandList().commandFinished();
        } else {
            Command.logChannel.log(10000000, 262468);
            this.timer.start();
        }
    }

    public void updateRgActive(boolean bl) {
        super.updateRgActive(bl);
        Command.logChannel.log(10000000, 262469, bl);
        if (bl) {
            this.timer.cancel();
            this.getCommandList().commandFinished();
        }
    }

    public void rgNotPossible() {
        Command.logChannel.log(10000000, 262470);
        super.rgNotPossible();
        this.getCommandList().commandFinished();
    }

    public void fireTimer(Timer timer) {
        Command.logChannel.log(10000000, 262471);
        if (timer == this.timer) {
            Command.logChannel.log(100000, 262472, 20000L);
            this.getCommandList().commandFinished();
        }
    }
}

