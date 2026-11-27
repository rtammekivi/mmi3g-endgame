/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.timer.Timer;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;

public class DelayCommand
extends Command {
    protected Timer timer;

    public DelayCommand(long l) {
        this.timer = new Timer(l, true, NavigationDSIListener.getInstance());
    }

    public long getTimeout() {
        return super.getTimeout() + this.timer.getDelay();
    }

    public void execute() {
        Command.logChannel.log(10000000, 262489, this.timer.getDelay());
        this.timer.start();
    }

    public void stopped() {
        Command.logChannel.log(10000000, "DelayCommand#stopped()");
        this.timer.cancel();
    }

    public void fireTimer(Timer timer) {
        Command.logChannel.log(10000000, 262490);
        if (timer == this.timer) {
            this.getCommandList().commandFinished();
        }
    }
}

