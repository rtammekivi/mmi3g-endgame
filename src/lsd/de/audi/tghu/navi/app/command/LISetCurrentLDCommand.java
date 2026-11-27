/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.Location;

public class LISetCurrentLDCommand
extends LIBaseCommand {
    private Location location;

    public LISetCurrentLDCommand() {
        this(null);
    }

    public LISetCurrentLDCommand(Location location) {
        this.location = location;
    }

    public void setLocation(Location location) {
        this.location = location;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262485, (Object)LocationFormatter.formatLocationShort(this.location));
            Navigation.getInstance().getDSINav().liSetCurrentLD(this.location);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(10000000, 262486);
        if (l == 0L) {
            this.defLiCurrentState(bl, location, bl2, bl3, bl4, nArray, l);
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

