/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.RGSetRouteGuidanceMode;

public class LoadPersistencyCommand
extends Command {
    private static boolean persistencyLoaded = false;

    public void execute() {
        Command.logChannel.log(10000000, "LoadPersistencyCommand#execute() - persistencyLoaded: %1", persistencyLoaded);
        CommandList commandList = null;
        if (!persistencyLoaded) {
            CityHistory.getInstance().loadState();
            HMIListenerManager.getInstance().getRouteListener().loadState();
            HMIListenerManager.getInstance().getGuidanceListener().loadState();
            HMIListenerManager.getInstance().getSetupListener().loadState();
            int n = HMIListenerManager.getInstance().getSetupListener().getGuidanceMode();
            commandList = new CommandList();
            commandList.add(new RGSetRouteGuidanceMode(n));
            persistencyLoaded = true;
        }
        this.getCommandList().commandFinishedWithPostSequence(commandList);
    }
}

