/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.PosPosition;

public class LIGetLocationDescriptionTransformCommand
extends Command {
    private Location location2Transform;

    public LIGetLocationDescriptionTransformCommand(PosPosition posPosition) {
        Command.logChannel.log(1000000, 262571, (Object)posPosition);
        this.location2Transform = new Location(posPosition.getLongitude(), posPosition.getLatitude());
    }

    public LIGetLocationDescriptionTransformCommand(Location location) {
        Command.logChannel.log(1000000, 262572, (Object)location);
        this.location2Transform = location;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262573);
            Navigation.getInstance().getDSINav().liGetLocationDescriptionTransform(this.location2Transform);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void liGetLocationDescriptionTransformResult(Location location) {
        Command.logChannel.log(10000000, 262574);
        DSIResponseContainer.getInstance().setTransformedLocation(location);
        this.getCommandList().commandFinished();
    }
}

