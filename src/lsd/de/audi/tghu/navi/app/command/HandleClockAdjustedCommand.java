/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DelayCommand;

public class HandleClockAdjustedCommand
extends DelayCommand {
    public static final long MAX_WAIT_DELAY = 20000L;

    public HandleClockAdjustedCommand() {
        super(20000L);
    }

    public void execute() {
        boolean bl = SysApp.getInstance().isClockAdjusted();
        Navigation.getBenchmarkLogChannel().log(100000, 262476, bl);
        if (!bl) {
            Command.logChannel.log(10000000, 262477);
            this.timer.start();
        } else {
            Command.logChannel.log(10000000, 262478);
            this.getCommandList().commandFinished();
        }
    }

    public void updateClockAdjusted(boolean bl) {
        Navigation.getBenchmarkLogChannel().log(100000, 262479, bl);
        Command.logChannel.log(10000000, 262480, bl);
        super.updateClockAdjusted(bl);
        if (bl) {
            this.timer.cancel();
            this.getCommandList().commandFinished();
        }
    }

    public void fireTimer(Timer timer) {
        Command.logChannel.log(10000000, 262481);
        if (timer == this.timer) {
            Command.logChannel.log(100000, 262482, 20000L);
            this.getCommandList().commandFinished();
        }
    }
}

