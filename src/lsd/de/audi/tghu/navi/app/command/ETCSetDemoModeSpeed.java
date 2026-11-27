/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class ETCSetDemoModeSpeed
extends Command {
    private long etcDemoModeSpeed;

    public ETCSetDemoModeSpeed(long l) {
        this.etcDemoModeSpeed = l;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262555, this.etcDemoModeSpeed);
            Navigation.getInstance().getDSINav().etcSetDemoModeSpeed(this.etcDemoModeSpeed);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

