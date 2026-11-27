/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class RGDetourRemoveCommand
extends Command {
    public void execute() {
        try {
            Command.logChannel.log(10000000, 262464);
            Navigation.getInstance().getDSINav().rgDetourRemove();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

