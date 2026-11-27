/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.map.MapInterface;

public class CheckMapFreezeStatusCommand
extends Command {
    public void execute() {
        if (MapInterface.GetInstance().isMapFrozen()) {
            Command.logChannel.log(10000000, 262582);
        } else {
            this.getCommandList().commandFinished();
        }
    }

    public void refreshMapFreeze() {
        boolean bl = MapInterface.GetInstance().isMapFrozen();
        Command.logChannel.log(10000000, "CheckMapFreezeStatusCommand#refreshMapFreeze() - frozen: %1", bl);
        if (!bl) {
            this.getCommandList().commandFinished();
        }
    }
}

