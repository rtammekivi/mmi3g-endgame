/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.offroad;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class TrRenameTraceCommand
extends Command {
    private long traceId;
    private String name;

    public TrRenameTraceCommand(long l, String string) {
        this.traceId = l;
        this.name = string;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262618, (Object)this.name, this.traceId);
            Navigation.getInstance().getDSINav().trRenameTrace(this.traceId, this.name);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void trRenameTraceResult(int n, int n2) {
        Command.logChannel.log(10000000, 262619, (long)n, (long)n2);
        if (n == 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

