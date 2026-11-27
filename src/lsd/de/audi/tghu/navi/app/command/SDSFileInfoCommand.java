/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class SDSFileInfoCommand
extends Command {
    private int destType;
    private int inputMode;

    public SDSFileInfoCommand(int n, int n2) {
        this.destType = n;
        this.inputMode = n2;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262447);
            Navigation.getInstance().getDSINav().sdsFileInfo(this.destType, this.inputMode);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void sdsFileInfoResult(String[] stringArray, String[] stringArray2, int n) {
        Command.logChannel.log(10000000, 262448);
        super.sdsFileInfoResult(stringArray, stringArray2, n);
        this.getCommandList().commandFinished();
    }
}

