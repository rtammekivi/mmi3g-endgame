/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class RRDStartCalculationForPositionCommand
extends Command {
    private String[] positionList;

    public RRDStartCalculationForPositionCommand(String[] stringArray) {
        this.positionList = stringArray;
    }

    public void execute() {
        try {
            Command.logChannel.log(1000000, 262663);
            Navigation.getInstance().getDSINav().rrdStartCalculationForPosition(this.positionList);
            this.getCommandList().commandFinished();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }
}

