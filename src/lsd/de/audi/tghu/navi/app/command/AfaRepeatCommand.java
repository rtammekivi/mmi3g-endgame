/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class AfaRepeatCommand
extends Command {
    private boolean demute;
    private int source;

    public AfaRepeatCommand(boolean bl, int n) {
        this.demute = bl;
        this.source = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262496, this.demute, (long)this.source);
            Navigation.getInstance().getDSINav().afaRepeat(this.demute, this.source);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

