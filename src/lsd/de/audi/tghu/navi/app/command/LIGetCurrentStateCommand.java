/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import org.dsi.ifc.navigation.Location;

public class LIGetCurrentStateCommand
extends LIBaseCommand {
    public void execute() {
        try {
            Command.logChannel.log(10000000, 262474);
            Navigation.getInstance().getDSINav().liGetCurrentState();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(10000000, 262475);
        if (l == 0L) {
            this.defLiCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

