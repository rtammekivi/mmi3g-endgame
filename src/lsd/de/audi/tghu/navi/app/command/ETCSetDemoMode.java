/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;

public class ETCSetDemoMode
extends Command {
    private boolean etcDemoMode;

    public ETCSetDemoMode(boolean bl) {
        this.etcDemoMode = bl;
    }

    public void execute() {
        if (DSIResponseContainer.getInstance().isEtcDemoMode() != this.etcDemoMode) {
            try {
                Command.logChannel.log(10000000, 262585);
                Navigation.getInstance().getDSINav().etcSetDemoMode(this.etcDemoMode);
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        } else {
            this.getCommandList().commandFinished();
        }
    }

    public void updateEtcDemoModeState(boolean bl) {
        Command.logChannel.log(10000000, 262586, bl);
        super.updateEtcDemoModeState(bl);
        this.getCommandList().commandFinished();
    }
}

