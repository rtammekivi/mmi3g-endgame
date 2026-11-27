/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import org.dsi.ifc.navigation.Location;

public class HandleCityHistoryCommand
extends Command {
    public void execute() {
        Command.logChannel.log(10000000, 262591);
        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
        boolean bl = DSIResponseContainer.getInstance().isLiIsRefinementRequired();
        int n = DSIResponseContainer.getInstance().getLispCurrentSelectionCriterion();
        int n2 = DSIResponseContainer.getInstance().getLispPreviousSelectionCriterion();
        boolean bl2 = false;
        if (n == 2) {
            bl2 = !bl;
        }
        if (n == 127) {
            bl2 = n2 == 2;
        }
        if (bl2) {
            boolean bl5 = DSIResponseContainer.getInstance().isLiIsStreetNameInCityAvailable();
            CityHistory.getInstance().addLastCity(location, bl5);
        }
        this.getCommandList().commandFinished();
    }
}

