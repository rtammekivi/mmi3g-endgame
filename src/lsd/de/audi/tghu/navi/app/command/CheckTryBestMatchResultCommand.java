/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.FunctionCounter;

public class CheckTryBestMatchResultCommand
extends Command {
    public void execute() {
        boolean bl = DSIResponseContainer.getInstance().getTryBestMatchResultData().getLocation().isNavigable();
        if (!bl) {
            FunctionCounter.getInstance().incCounter(52);
            Command.logChannel.log(10000000, 262498);
            Navigation.getModelBank().adbTryBestMatchChoice.setValue(0);
        } else {
            Command.logChannel.log(10000000, 262499);
            Navigation.getModelBank().adbTryBestMatchChoice.setValue(1);
        }
        this.getCommandList().commandFinished();
    }
}

