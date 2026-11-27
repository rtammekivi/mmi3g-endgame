/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;

public class RRDStopCalculationCommand
extends Command {
    public void execute() {
        if (DSIResponseContainer.getInstance().isRRDActive()) {
            try {
                Command.logChannel.log(1000000, 262662);
                Navigation.getInstance().getDSINav().rrdStopCalculation();
                this.getCommandList().commandFinished();
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        } else {
            this.getCommandList().commandFinished();
        }
    }
}

