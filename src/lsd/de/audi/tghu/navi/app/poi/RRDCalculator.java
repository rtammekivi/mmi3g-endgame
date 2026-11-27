/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.hmi.model.ListRow;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.poi.RRDStartCalculationForValueListCommand;
import de.audi.tghu.navi.app.command.poi.RRDStopCalculationCommand;
import de.audi.tghu.navi.app.slidinglist.poi.DistanceDifferentiationRow;
import org.dsi.ifc.navigation.LIValuelistelement;

class RRDCalculator {
    RRDCalculator() {
    }

    public void startRRDCalculation(LIValuelistelement[] lIValuelistelementArray) {
        if (lIValuelistelementArray != null && lIValuelistelementArray.length > 0) {
            Navigation.getLogChannel().log(1000000, 263508, (long)lIValuelistelementArray.length);
            CommandList commandList = new CommandList(1);
            commandList.add(new RRDStopCalculationCommand());
            commandList.add(new RRDStartCalculationForValueListCommand(lIValuelistelementArray));
            commandList.execute("RRDCalculator#startRRDCalculation(LIValuelistelement[])");
        } else {
            Navigation.getLogChannel().log(100000, 263509, (Object)lIValuelistelementArray);
        }
    }

    public void startRRDCalculation(ListRow[] listRowArray) {
        if (listRowArray != null && listRowArray.length > 0) {
            Navigation.getLogChannel().log(1000000, 263510, (long)listRowArray.length);
            LIValuelistelement[] lIValuelistelementArray = new LIValuelistelement[listRowArray.length];
            for (int i = 0; i < lIValuelistelementArray.length; ++i) {
                DistanceDifferentiationRow distanceDifferentiationRow = (DistanceDifferentiationRow)((Object)listRowArray[i]);
                lIValuelistelementArray[i] = new LIValuelistelement();
                lIValuelistelementArray[i].longitude = distanceDifferentiationRow.getLongitude();
                lIValuelistelementArray[i].latitude = distanceDifferentiationRow.getLatitude();
            }
            this.startRRDCalculation(lIValuelistelementArray);
        } else {
            Navigation.getLogChannel().log(100000, 263511, (Object)listRowArray);
        }
    }

    public void stopRRDCalculation() {
        Navigation.getLogChannel().log(10000000, 263512);
        CommandList commandList = new CommandList(1);
        commandList.add(new RRDStopCalculationCommand());
        commandList.execute("RRDCalculator#stopRRDCalculation");
    }
}

