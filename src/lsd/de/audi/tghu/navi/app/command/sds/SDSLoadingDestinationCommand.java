/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.sds;

import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.sds.NaviSDSProxy;

public class SDSLoadingDestinationCommand
extends Command {
    private boolean loading;

    public SDSLoadingDestinationCommand(boolean bl) {
        this.loading = bl;
    }

    public void execute() {
        Command.logChannel.log(10000000, "SDSLoadingDestinationCommand#execute() - loading: %1", this.loading);
        NaviSDSProxy.getInstance().getSDSHandler().setLoadingDestination(this.loading);
        this.getCommandList().commandFinished();
    }
}

