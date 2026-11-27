/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIModelManager;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;

public class LispSetInputCommand
extends Command {
    private boolean poiValueListResponded;
    private boolean liCurrentStateResponded;
    private boolean updateDetails;
    private String selectionInput;

    private LispSetInputCommand(String string, boolean bl, boolean bl2) {
        this.selectionInput = string;
        this.poiValueListResponded = !bl;
        this.liCurrentStateResponded = !bl2;
        this.updateDetails = bl && bl2;
    }

    public static LispSetInputCommand constructNonPOISetInputCommand(String string) {
        return new LispSetInputCommand(string, false, true);
    }

    public static LispSetInputCommand constructPOISetInputCommand(String string, boolean bl) {
        return new LispSetInputCommand(string, true, !bl);
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262682, (Object)this.selectionInput);
            Navigation.getInstance().getDSINav().lispSetInput(this.selectionInput, true);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.poiValueListResponded && this.liCurrentStateResponded) {
            if (this.updateDetails) {
                Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
                POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
                pOIContext.setSelectedPOILocation(location);
                POIModelManager.updateSelectedPOIDetails(pOIContext);
            }
            this.getCommandList().commandFinished();
        }
    }

    public void poiValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, 262683, l);
        DSIResponseContainer.getInstance().setPOIValueList(lIValuelist);
        DSIResponseContainer.getInstance().setPOIValueListCount(l);
        this.poiValueListResponded = true;
        this.checkFinished();
    }

    public void liCurrentState(boolean bl, Location location, boolean bl2, boolean bl3, boolean bl4, int[] nArray, long l) {
        Command.logChannel.log(1000000, 262684);
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLiCurrentState(bl, location, bl2, bl3, bl4, nArray);
            this.liCurrentStateResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

