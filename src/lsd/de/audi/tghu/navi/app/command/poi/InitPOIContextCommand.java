/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;

public class InitPOIContextCommand
extends Command {
    private int poiInputType;
    private String countryAbbreviation;

    public InitPOIContextCommand(int n, String string) {
        this.poiInputType = n;
        this.countryAbbreviation = string;
    }

    public void execute() {
        Command.logChannel.log(10000000, "InitPOIContextCommand#execute() - poiInputType: %2, countryAbbreviation: %1", (Object)this.countryAbbreviation, (long)this.poiInputType);
        POIContext pOIContext = POIContextManager.getInstance().getCurrentContext();
        if (pOIContext == null) {
            Command.logChannel.log(100000, "InitPOIContextCommand#execute() - current context is null!");
        } else {
            pOIContext.setPOIInputType(this.poiInputType, this.countryAbbreviation);
        }
        this.getCommandList().commandFinished();
    }
}

