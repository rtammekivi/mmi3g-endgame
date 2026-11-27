/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.poi.CommandUtil;
import de.audi.tghu.navi.app.poi.POIDataManager;
import org.dsi.ifc.navigation.LIValuelist;

public class InitializePOIByNameSpellerCommand
extends Command {
    private boolean lispUpdateSpellerResultResponded = false;
    private boolean liValueListResponded = false;
    private CommandList postCommandList = null;
    private int dataType;

    public InitializePOIByNameSpellerCommand(int n) {
        this.dataType = n;
    }

    public void execute() {
        LIValuelist lIValuelist = DSIResponseContainer.getInstance().getPOIValueList();
        int n = CommandUtil.getIndexForRefinementCriterion(2, lIValuelist);
        if (n != -1) {
            try {
                Command.logChannel.log(10000000, 262658);
                Navigation.getInstance().getDSINav().poiSelectSelectionCriteria(n);
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        } else {
            String string = "Expected selection criterion not found";
            Command.logChannel.log(10000, 262659, (Object)string);
            this.getCommandList().commandAborted(string);
        }
    }

    private void checkFinished() {
        if (this.lispUpdateSpellerResultResponded && this.liValueListResponded) {
            this.getCommandList().commandFinishedWithPostSequence(this.postCommandList);
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(1000000, 262660);
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLispValidCharacters(string2);
            DSIResponseContainer.getInstance().setLispCurrentInput(string);
            DSIResponseContainer.getInstance().setLispIsFullMatch(bl);
            DSIResponseContainer.getInstance().setLispIsUndoAvailable(bl2);
            POIDataManager.getInstance().updateSpellerData(this.dataType, string2, string, bl, bl2);
            this.lispUpdateSpellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, "InitializePOIByNameSpellerCommand#liValueList() - (# %1)", l);
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        POIDataManager.getInstance().updateSpellerList(this.dataType, lIValuelist, l);
        this.postCommandList = POIDataManager.getInstance().handleValueList(this.dataType, lIValuelist, l);
        this.liValueListResponded = true;
        this.checkFinished();
    }
}

