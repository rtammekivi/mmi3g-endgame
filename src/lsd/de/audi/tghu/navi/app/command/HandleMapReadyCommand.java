/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.timer.Timer;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DelayCommand;

public class HandleMapReadyCommand
extends DelayCommand {
    public static final long MAX_WAIT_DELAY = 30000L;

    public HandleMapReadyCommand() {
        super(30000L);
    }

    public long getTimeout() {
        return -1L;
    }

    public void execute() {
        if (!OperationManager.getInstance().isMapInitialized()) {
            Command.logChannel.log(10000000, 262546);
            this.timer.start();
        } else {
            Command.logChannel.log(10000000, 262547);
            this.getCommandList().commandFinished();
        }
    }

    public void updateMapReady(boolean bl) {
        Command.logChannel.log(10000000, 262548, bl);
        super.updateMapReady(bl);
        if (bl) {
            this.timer.cancel();
            this.getCommandList().commandFinished();
        }
    }

    public void fireTimer(Timer timer) {
        Command.logChannel.log(10000000, 262549);
        if (timer == this.timer) {
            Command.logChannel.log(100000, "HandleMapReadyCommand#fireTimer() - Map is still not ready after %1ms!", 30000L);
        }
    }
}

