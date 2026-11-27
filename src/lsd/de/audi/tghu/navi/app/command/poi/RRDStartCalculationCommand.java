/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class RRDStartCalculationCommand
extends Command {
    private String anchor;
    private long numberToCalc;

    public RRDStartCalculationCommand(String string, long l) {
        this.anchor = string;
        this.numberToCalc = l;
    }

    public void execute() {
        try {
            Command.logChannel.log(1000000, 262649);
            Navigation.getInstance().getDSINav().rrdStartCalculation(this.anchor, this.numberToCalc);
            this.getCommandList().commandFinished();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }
}

