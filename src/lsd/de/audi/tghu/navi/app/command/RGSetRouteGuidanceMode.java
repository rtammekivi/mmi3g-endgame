/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class RGSetRouteGuidanceMode
extends Command {
    private int mode;

    public RGSetRouteGuidanceMode(int n) {
        this.mode = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262487, (long)this.mode);
            Navigation.getInstance().getDSINav().rgSetRouteGuidanceMode(this.mode);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void rgSetRouteGuidanceModeResult() {
        Command.logChannel.log(10000000, 262488);
        this.getCommandList().commandFinished();
    }
}

