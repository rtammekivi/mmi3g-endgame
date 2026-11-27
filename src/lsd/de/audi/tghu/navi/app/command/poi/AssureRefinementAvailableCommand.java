/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.poi.CommandUtil;
import org.dsi.ifc.navigation.LIValuelist;

public class AssureRefinementAvailableCommand
extends Command {
    private int refinement;
    private ChoiceModelApp refinementAvailable;

    public AssureRefinementAvailableCommand(int n, ChoiceModelApp choiceModelApp) {
        this.refinement = n;
        this.refinementAvailable = choiceModelApp;
    }

    public void execute() {
        Command.logChannel.log(10000000, 262650, (long)this.refinement);
        LIValuelist lIValuelist = DSIResponseContainer.getInstance().getPOIValueList();
        int n = CommandUtil.getIndexForRefinementCriterion(this.refinement, lIValuelist);
        this.refinementAvailable.setValue(n == -1 ? 0 : 1);
        this.getCommandList().commandFinished();
    }
}

