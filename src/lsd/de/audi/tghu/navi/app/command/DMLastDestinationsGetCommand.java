/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public class DMLastDestinationsGetCommand
extends Command {
    private long destId;

    public DMLastDestinationsGetCommand(long l) {
        this.destId = l;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262491, this.destId);
            Navigation.getInstance().getDSINav().dmLastDestinationsGet(this.destId);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void dmLastDestinationsGetResult(long l, Location location) {
        Command.logChannel.log(10000000, 262492, (Object)LocationFormatter.formatLocationShort(location), l);
        if (l == 0L) {
            DSIResponseContainer.getInstance().setDmLastDestination(location);
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

