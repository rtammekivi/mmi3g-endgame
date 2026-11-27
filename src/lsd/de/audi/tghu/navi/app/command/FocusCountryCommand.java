/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.navi.app.command.Command;
import org.dsi.ifc.navigation.Location;

public class FocusCountryCommand
extends Command {
    private ListModelApp countryList;
    private Location location;

    public FocusCountryCommand(ListModelApp listModelApp, Location location) {
        this.countryList = listModelApp;
        this.location = location;
    }

    public void execute() {
        String string = this.location.getCountryAbbreviation();
        Command.logChannel.log(10000000, 262466, (Object)string);
        int n = 0;
        int n2 = this.countryList.getLength();
        for (int i = 0; i < n2; ++i) {
            String string2 = ((TextListCell)this.countryList.getCell(i, 1)).getText();
            if (string2.equals(string)) {
                n = i;
                break;
            }
        }
        this.countryList.setSelected(n);
        this.getCommandList().commandFinished();
    }
}

