/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;

public class RGStartGuidanceCalculatedRoute
extends Command {
    private int index;

    public RGStartGuidanceCalculatedRoute(int n) {
        this.index = n;
    }

    public void execute() {
        boolean bl = DSIResponseContainer.getInstance().isRgActive();
        try {
            Command.logChannel.log(10000000, 262576, (long)this.index);
            Navigation.getInstance().getDSINav().rgStartGuidanceCalculatedRoute(this.index);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        if (bl) {
            this.getCommandList().commandFinished();
        }
    }

    public void updateRgActive(boolean bl) {
        Command.logChannel.log(10000000, 262577, bl);
        super.updateRgActive(bl);
        this.getCommandList().commandFinished();
    }
}

