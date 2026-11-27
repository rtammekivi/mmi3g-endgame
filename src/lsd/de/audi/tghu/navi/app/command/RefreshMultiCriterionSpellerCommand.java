/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;

public class RefreshMultiCriterionSpellerCommand
extends Command {
    private final int criterion1;
    private final int criterion2;
    private ChoiceModelApp criterionChoice;

    public RefreshMultiCriterionSpellerCommand(int n, int n2, ChoiceModelApp choiceModelApp) {
        this.criterion1 = n;
        this.criterion2 = n2;
        this.criterionChoice = choiceModelApp;
    }

    public void execute() {
        int n = DSIResponseContainer.getInstance().getLispCurrentSelectionCriterion();
        Command.logChannel.log(10000000, 262520, (long)n);
        if (n == this.criterion1) {
            this.criterionChoice.setValue(0);
        } else if (n == this.criterion2) {
            this.criterionChoice.setValue(1);
        } else {
            this.criterionChoice.setValue(0);
        }
        this.getCommandList().commandFinished();
    }
}

