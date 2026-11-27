/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.offroad;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class TrDeleteTraceCommand
extends Command {
    private long traceId;

    public TrDeleteTraceCommand(long l) {
        this.traceId = l;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262612, this.traceId);
            Navigation.getInstance().getDSINav().trDeleteTrace(this.traceId);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void trDeleteTraceResult(int n, int n2) {
        Command.logChannel.log(10000000, 262613, (long)n, (long)n2);
        if (n == 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

