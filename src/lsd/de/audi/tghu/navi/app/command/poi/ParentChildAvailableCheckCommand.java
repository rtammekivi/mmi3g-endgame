/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.BackupStateCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.LIRestoreStateCommand;
import de.audi.tghu.navi.app.poi.POIModelManager;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;

public class ParentChildAvailableCheckCommand
extends Command
implements BackupStateCommand.StateResultHandler {
    private Location location;
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;
    private boolean parentChildAvailable = false;
    private LISpellerData restoreState = null;

    public ParentChildAvailableCheckCommand(Location location) {
        this.location = location;
    }

    public void execute() {
        if (this.location.getType() != 32768) {
            Command.logChannel.log(100000, 262665);
            this.getCommandList().commandFinished();
        }
        if (this.restoreState == null) {
            String string = "restoreState is still null";
            Command.logChannel.log(100000, 262666, (Object)string);
            this.getCommandList().commandAborted(string);
        }
        try {
            Command.logChannel.log(10000000, 262667, (Object)LocationFormatter.formatLocationShort(this.location));
            Navigation.getInstance().getDSINav().poiSetContext(this.location);
            Command.logChannel.log(10000000, 262668);
            Navigation.getInstance().getDSINav().liStartSpeller(32774, false, false, false);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.valueListResponded && this.spellerResultResponded) {
            Command.logChannel.log(1000000, 262669, this.parentChildAvailable);
            POIModelManager.updatePOIFilter(this.parentChildAvailable, this.location);
            CommandList commandList = new CommandList();
            commandList.add(new LIRestoreStateCommand(this.restoreState, false));
            this.getCommandList().commandFinishedWithPostSequence(commandList);
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(1000000, 262670);
        if (l == 0L) {
            this.spellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, 262671, l);
        if (l > 0L) {
            this.parentChildAvailable = true;
        }
        this.valueListResponded = true;
        this.checkFinished();
    }

    public void handleStateResult(LISpellerData lISpellerData) {
        this.restoreState = lISpellerData;
    }
}

