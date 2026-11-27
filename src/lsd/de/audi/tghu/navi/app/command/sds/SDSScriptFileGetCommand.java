/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.sds;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class SDSScriptFileGetCommand
extends Command {
    private int destinationType;
    private String proposedFileName;

    public SDSScriptFileGetCommand(int n, String string) {
        this.destinationType = n;
        this.proposedFileName = string;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 264005, (Object)this.proposedFileName, (long)this.destinationType);
            Navigation.getInstance().getDSINav().sdsScriptFileGet(this.destinationType, this.proposedFileName);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void sdsScriptFileGetResult(int n, String string) {
        Command.logChannel.log(10000000, 264006, (Object)string, (long)n);
        Navigation.getInstance().getSdsHandler().sdsScriptFileGetResult(n, string);
        this.getCommandList().commandFinished();
    }
}

