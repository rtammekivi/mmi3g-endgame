/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIDataManager;
import de.audi.tghu.navi.app.util.LocationFormatter;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;

public class StartPOIInCountrySearchCommand
extends Command {
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;
    private CommandList postCommandList = null;
    private Location location;
    private int spellerType;
    private int dataType;

    public StartPOIInCountrySearchCommand(Location location, int n, int n2) {
        this.location = location;
        this.spellerType = n;
        this.dataType = n2;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262632);
            Navigation.getInstance().getDSINav().liGetLocationDescriptionTransform(this.location);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void liGetLocationDescriptionTransformResult(Location location) {
        Command.logChannel.log(1000000, 262633);
        Location location2 = Location.createAndReturnCountryLocation(location.getCountry());
        try {
            POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
            pOIContext.setActive(true);
            pOIContext.setPOIContext(location2);
            Command.logChannel.log(1000000, 262634, (Object)LocationFormatter.formatLocationShort(location2));
            Navigation.getInstance().getDSINav().poiSetContext(location2);
            Command.logChannel.log(1000000, 262635);
            Navigation.getInstance().getDSINav().liStartSpeller(this.spellerType, false, false, false);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.valueListResponded && this.spellerResultResponded) {
            this.getCommandList().commandFinishedWithPostSequence(this.postCommandList);
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(1000000, 262636);
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4);
            POIDataManager.getInstance().updateSpellerData(this.dataType, string2, string, bl, bl2);
            this.spellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, 262637, l);
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        POIDataManager.getInstance().updateSpellerList(this.dataType, lIValuelist, l);
        this.postCommandList = POIDataManager.getInstance().handleValueList(this.dataType, lIValuelist, l);
        this.valueListResponded = true;
        this.checkFinished();
    }
}

