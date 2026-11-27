/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class SDSSetPOIModeCommand
extends Command {
    private int poiMode;

    public SDSSetPOIModeCommand(int n) {
        this.poiMode = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262565, (long)this.poiMode);
            Navigation.getInstance().getDSINav().sdsSetPoiMode(this.poiMode);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void sdsSetPoiModeResult() {
        Command.logChannel.log(10000000, 262566);
        Navigation.getInstance().getSdsHandler().sdsPOIModeSetResult();
        this.getCommandList().commandFinished();
    }
}

