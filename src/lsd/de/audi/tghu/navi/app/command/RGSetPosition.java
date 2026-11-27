/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public class RGSetPosition
extends Command {
    private Location location = null;

    public RGSetPosition(Location location) {
        this.location = location;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262584, (Object)LocationFormatter.formatLocationShort(this.location));
            Navigation.getInstance().getDSINav().rgSetPosition(this.location);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
        this.getCommandList().commandFinished();
    }
}

