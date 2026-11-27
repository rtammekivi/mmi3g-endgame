/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import org.dsi.ifc.navigation.Location;

public class SDSAbortCommand
extends LIBaseCommand {
    private boolean liCurrentStateResponded = false;

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262518);
            Navigation.getInstance().getDSINav().sdsAbort();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.liCurrentStateResponded) {
            this.getCommandList().commandFinished();
        }
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(10000000, 262519);
        if (l == 0L) {
            super.defLiCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
            this.liCurrentStateResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

