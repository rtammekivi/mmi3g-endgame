/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.BackupStateCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LIRestoreStateCommand;
import de.audi.tghu.navi.app.command.LIStartSpellerCommand;
import org.dsi.ifc.navigation.LISpellerData;

public class HandleCitypartsCommand
extends LIStartSpellerCommand
implements BackupStateCommand.StateResultHandler {
    private NaviModelBank modelBank;
    private LISpellerData restoreState = null;

    public HandleCitypartsCommand() {
        super(16, false, false, true);
        this.modelBank = Navigation.getModelBank();
    }

    public void execute() {
        Command.logChannel.log(10000000, 262595);
        this.modelBank.navDestCityFollowupCitypartsAvailableChoice.setValue(0);
        boolean bl = DSIResponseContainer.getInstance().isLiIsZipCodeTownListAvailable();
        this.modelBank.navDestCityFollowupSubcenterAvailableChoice.setValue(bl ? 1 : 0);
        if (this.restoreState == null) {
            String string = "restoreState is still null";
            Command.logChannel.log(100000, 262596, (Object)string);
            this.getCommandList().commandAborted(string);
        }
        if (!bl && DSIResponseContainer.getInstance().selectionCriterionAvailable(16)) {
            Command.logChannel.log(10000000, 262597);
            super.execute();
        } else {
            Command.logChannel.log(10000000, 262598);
            this.getCommandList().commandFinished();
        }
    }

    protected void checkFinished() {
        if (this.valueListResponded && this.spellerResultResponded) {
            int n = (int)DSIResponseContainer.getInstance().getLispValueListCount();
            Command.logChannel.log(10000000, 262599, (long)n);
            this.modelBank.navDestCityFollowupCitypartsAvailableChoice.setValue(n > 1 ? 1 : 0);
            CommandList commandList = new CommandList();
            commandList.add(new LIRestoreStateCommand(this.restoreState, false));
            this.getCommandList().commandFinishedWithPostSequence(commandList);
        }
    }

    public void handleStateResult(LISpellerData lISpellerData) {
        this.restoreState = lISpellerData;
    }
}

