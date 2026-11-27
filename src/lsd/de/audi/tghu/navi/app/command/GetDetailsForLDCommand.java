/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import org.dsi.ifc.navigation.Location;

public class GetDetailsForLDCommand
extends Command {
    private Location location;

    public GetDetailsForLDCommand(Location location) {
        this.location = location;
    }

    public void setLocation(Location location) {
        this.location = location;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262449);
            Navigation.getInstance().getDSINav().getDetailsForLD(this.location);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void poiGetDetailsResult(Location location) {
        Command.logChannel.log(10000000, 262450);
        DSIResponseContainer.getInstance().setDetailedLocation(location);
        this.getCommandList().commandFinished();
    }
}

