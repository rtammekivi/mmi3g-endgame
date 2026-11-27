/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.offroad;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class TrStopTraceRecordingCommand
extends Command {
    public void execute() {
        try {
            Command.logChannel.log(10000000, 262616);
            Navigation.getInstance().getDSINav().trStopTraceRecording();
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void trStopTraceRecordingResult(int n, long l, int n2) {
        Command.logChannel.log(10000000, 262617, (long)n, l, (long)n2);
        if (n == 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

