/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import org.dsi.ifc.navigation.LISpellerData;

public class BackupStateCommand
extends Command {
    private StateResultHandler stateResultHandler;

    public BackupStateCommand(StateResultHandler stateResultHandler) {
        this.stateResultHandler = stateResultHandler;
    }

    public void execute() {
        if (this.stateResultHandler == null) {
            String string = "stateResultHandler is null";
            Command.logChannel.log(10000, 262672, (Object)string);
            this.getCommandList().commandAborted(string);
        } else {
            try {
                Command.logChannel.log(10000000, 262673);
                Navigation.getInstance().getDSINav().liGetState();
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        }
    }

    public void liGetStateResult(LISpellerData lISpellerData) {
        Command.logChannel.log(1000000, 262674);
        this.stateResultHandler.handleStateResult(lISpellerData);
        this.getCommandList().commandFinished();
    }

    public static interface StateResultHandler {
        public void handleStateResult(LISpellerData var1);
    }
}

