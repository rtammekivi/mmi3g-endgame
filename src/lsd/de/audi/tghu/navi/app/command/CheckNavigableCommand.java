/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public class CheckNavigableCommand
extends Command {
    private ChoiceModelApp navigableChoice;

    public CheckNavigableCommand(ChoiceModelApp choiceModelApp) {
        this.navigableChoice = choiceModelApp;
    }

    public void execute() {
        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
        Command.logChannel.log(10000000, "CheckNavigableCommand#execute() - currentLD: %1", (Object)LocationFormatter.formatLocationShort(location));
        this.navigableChoice.setValue(location.isNavigable() ? 1 : 0);
        this.getCommandList().commandFinished();
    }
}

