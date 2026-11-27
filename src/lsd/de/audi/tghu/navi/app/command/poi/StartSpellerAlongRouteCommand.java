/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIDataManager;
import org.dsi.ifc.navigation.LIValuelist;

public class StartSpellerAlongRouteCommand
extends Command {
    public static final int CORRIDOR_WIDTH = 150;
    public static final int CORRIDOR_LENGTH = 100000;
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;
    private CommandList postCommandList = null;
    private int spellerType;
    private int dataType;

    public StartSpellerAlongRouteCommand(int n, int n2) {
        this.spellerType = n;
        this.dataType = n2;
    }

    public void execute() {
        try {
            POIContextManager.getInstance().getCurrentContext().setActive(true);
            Command.logChannel.log(10000000, 262655, (long)this.spellerType, 150L, 100000L);
            Navigation.getInstance().getDSINav().poiStartSpellerAlongRoute(this.spellerType, 150L, 100000L);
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
        Command.logChannel.log(1000000, 262656);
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
        Command.logChannel.log(1000000, 262657, l);
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        POIDataManager.getInstance().updateSpellerList(this.dataType, lIValuelist, l);
        this.postCommandList = POIDataManager.getInstance().handleValueList(this.dataType, lIValuelist, l);
        this.valueListResponded = true;
        this.checkFinished();
    }
}

