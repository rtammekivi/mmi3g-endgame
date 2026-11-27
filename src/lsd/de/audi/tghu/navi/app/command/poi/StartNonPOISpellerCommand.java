/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIDataManager;
import org.dsi.ifc.navigation.LIValuelist;

public class StartNonPOISpellerCommand
extends Command {
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;
    private int spellerType;
    private int dataType;
    private boolean removeZipCode;
    private boolean removeTown;
    private boolean removeStreet;

    public StartNonPOISpellerCommand(int n, int n2, boolean bl, boolean bl2, boolean bl3) {
        this.spellerType = n;
        this.dataType = n2;
        this.removeZipCode = bl;
        this.removeTown = bl2;
        this.removeStreet = bl3;
    }

    public void execute() {
        try {
            POIContextManager.getInstance().getCurrentContext().setActive(true);
            if (DSIResponseContainer.getInstance().isLiIsSpellerActive()) {
                Command.logChannel.log(10000000, 262651);
                Navigation.getInstance().getDSINav().lispCancelSpeller();
            }
            Command.logChannel.log(10000000, 262652);
            Navigation.getInstance().getDSINav().liStartSpeller(this.spellerType, this.removeZipCode, this.removeTown, this.removeStreet);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.valueListResponded && this.spellerResultResponded) {
            this.getCommandList().commandFinished();
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(1000000, 262653);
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
        Command.logChannel.log(1000000, 262654, l);
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        POIDataManager.getInstance().updateSpellerList(this.dataType, lIValuelist, l);
        this.valueListResponded = true;
        this.checkFinished();
    }
}

