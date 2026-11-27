/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class ETCSetMetricSystemCommand
extends Command {
    private int metricsSystem;

    public ETCSetMetricSystemCommand(int n) {
        this.metricsSystem = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262587, (long)this.metricsSystem);
            Navigation.getInstance().getDSINav().etcSetMetricSystem(this.metricsSystem);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

