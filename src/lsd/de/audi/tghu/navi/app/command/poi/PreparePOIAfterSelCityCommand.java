/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.poi.POIWorkflowManager;
import org.dsi.ifc.navigation.Location;

public class PreparePOIAfterSelCityCommand
extends Command {
    public void execute() {
        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
        CommandList commandList = POIWorkflowManager.getInstance().preparePOIAfterSelCitySearch(location);
        if (commandList == null) {
            String string = "received post-commandList is null";
            Command.logChannel.log(10000, 262664, (Object)string);
            this.getCommandList().commandAborted(string);
        } else {
            this.getCommandList().commandFinishedWithPostSequence(commandList);
        }
    }
}

