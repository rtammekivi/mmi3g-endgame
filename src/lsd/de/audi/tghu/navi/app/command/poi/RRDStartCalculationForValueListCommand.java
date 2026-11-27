/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;

public class RRDStartCalculationForValueListCommand
extends Command {
    private LIValuelistelement[] list;

    public RRDStartCalculationForValueListCommand(LIValuelistelement[] lIValuelistelementArray) {
        this.list = lIValuelistelementArray;
    }

    public void execute() {
        LIValuelist lIValuelist = new LIValuelist(this.list, false, false);
        try {
            Command.logChannel.log(1000000, 262638, (long)this.list.length);
            Navigation.getInstance().getDSINav().rrdStartCalculationForValueList(lIValuelist);
            this.getCommandList().commandFinished();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }
}

