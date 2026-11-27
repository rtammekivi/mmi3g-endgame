/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;

public class SetLanguageCommand
extends Command {
    private String language;

    public SetLanguageCommand(String string) {
        this.language = string;
    }

    public void execute() {
        String string = DSIResponseContainer.getInstance().getLanguage();
        if (!this.language.equalsIgnoreCase(string)) {
            try {
                Command.logChannel.log(10000000, 262493, (Object)string, (Object)this.language);
                Navigation.getInstance().getDSINav().setLanguage(this.language);
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        } else {
            Command.logChannel.log(10000000, 262494, (Object)this.language);
            this.getCommandList().commandFinished();
        }
    }

    public void updateLanguage(String string) {
        Command.logChannel.log(10000000, 262495, (Object)string);
        super.updateLanguage(string);
        this.getCommandList().commandFinished();
    }
}

