/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public class DMLastDestinationsAddCommand
extends Command {
    private Location location;
    private String title;

    public DMLastDestinationsAddCommand(Location location, String string) {
        this.location = location;
        this.title = string;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262483, (Object)LocationFormatter.formatLocationShort(this.location), (Object)this.title);
            Navigation.getInstance().getDSINav().dmLastDestinationsAdd(this.location, this.title);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void dmResult(long l, long l2) {
        Command.logChannel.log(10000000, 262484, l, l2);
        super.dmResult(l, l2);
        this.getCommandList().commandFinished();
    }
}

