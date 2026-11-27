/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class EnableRgStreetListCommand
extends Command {
    private boolean enable;

    public EnableRgStreetListCommand(boolean bl) {
        this.enable = bl;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262473, this.enable);
            Navigation.getInstance().getDSINav().enableRgStreetList(this.enable);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

