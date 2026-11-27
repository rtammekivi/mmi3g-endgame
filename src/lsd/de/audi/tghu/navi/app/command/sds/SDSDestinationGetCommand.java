/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.sds;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class SDSDestinationGetCommand
extends Command {
    private int destinationType;

    public SDSDestinationGetCommand(int n) {
        this.destinationType = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 264007, (long)this.destinationType);
            Navigation.getInstance().getDSINav().sdsDestinationGet(this.destinationType);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
        Command.logChannel.log(10000000, 264008, (Object)string, (Object)string2, (long)n2);
        Navigation.getInstance().getSdsHandler().sdsDestinationGetResult(n, n2, string, string2);
        this.getCommandList().commandFinished();
    }
}

