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

public class RefinePOISelectionCommand
extends Command {
    private boolean updateSpellerResultResponded = false;
    private boolean liValueListResponded = false;
    private int refinementCriterion;
    private int dataType;
    private CommandList postCommandList = null;

    public RefinePOISelectionCommand(int n, int n2) {
        this.dataType = n2;
        this.refinementCriterion = n;
    }

    public void execute() {
        LIValuelist lIValuelist = DSIResponseContainer.getInstance().getPOIValueList();
        int n = CommandUtil.getIndexForRefinementCriterion(this.refinementCriterion, lIValuelist);
        if (n != -1) {
            try {
                Command.logChannel.log(10000000, 262639, (long)n);
                Navigation.getInstance().getDSINav().poiSelectSelectionCriteria(n);
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        } else {
            String string = "Expected selection criterion ( " + this.refinementCriterion + " ) not found";
            Command.logChannel.log(10000, 262640, (Object)string);
            long l = DSIResponseContainer.getInstance().getPOIValueListCount();
            if (l == 0L) {
                Command.logChannel.log(10000, 262641);
            }
            this.getCommandList().commandAborted(string);
        }
    }

    private void checkFinished() {
        if (this.updateSpellerResultResponded && this.liValueListResponded) {
            this.getCommandList().commandFinishedWithPostSequence(this.postCommandList);
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(1000000, 262642);
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4);
            POIDataManager.getInstance().updateSpellerData(this.dataType, string2, string, bl, bl2);
            this.updateSpellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, 262643, l);
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        POIDataManager.getInstance().updateSpellerList(this.dataType, lIValuelist, l);
        this.postCommandList = POIDataManager.getInstance().handleValueList(this.dataType, lIValuelist, l);
        this.liValueListResponded = true;
        this.checkFinished();
    }
}

