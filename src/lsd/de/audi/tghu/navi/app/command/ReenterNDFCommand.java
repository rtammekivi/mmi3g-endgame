/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class ReenterNDFCommand
extends Command {
    public void execute() {
        Command.logChannel.log(10000000, 262497);
        ChoiceModelApp choiceModelApp = Navigation.getModelBank().navEditProcessAbortedChoice;
        int n = choiceModelApp.getValue();
        int n2 = n == 0 ? 1 : 0;
        choiceModelApp.setValue(n2);
        this.getCommandList().commandFinished();
    }
}

