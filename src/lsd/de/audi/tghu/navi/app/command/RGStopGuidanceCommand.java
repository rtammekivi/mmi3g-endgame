/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.guidance.TravelGuide;

public class RGStopGuidanceCommand
extends Command {
    private boolean rgActiveResponded;
    private boolean rgStoppedResponded;

    public void execute() {
        TravelGuide.getInstance().setCurrentTrip(null);
        if (DSIResponseContainer.getInstance().isRgActive()) {
            try {
                Command.logChannel.log(10000000, 262588);
                Navigation.getInstance().getDSINav().rgStopGuidance();
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        } else {
            this.getCommandList().commandFinished();
        }
    }

    private void checkFinished() {
        if (this.rgActiveResponded && this.rgStoppedResponded) {
            this.getCommandList().commandFinished();
        }
    }

    public void updateRgActive(boolean bl) {
        Command.logChannel.log(10000000, 262589, bl);
        super.updateRgActive(bl);
        this.rgActiveResponded = true;
        this.checkFinished();
    }

    public void updateRgStopped(boolean bl) {
        Command.logChannel.log(10000000, 262590, bl);
        super.updateRgStopped(bl);
        this.rgStoppedResponded = true;
        this.checkFinished();
    }
}

