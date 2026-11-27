/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class EnableRgDetailedStreetListCommand
extends Command {
    private boolean enable;

    public EnableRgDetailedStreetListCommand(boolean bl) {
        this.enable = bl;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262529, this.enable);
            Navigation.getInstance().getDSINav().enableRgDetailedStreetList(this.enable);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

