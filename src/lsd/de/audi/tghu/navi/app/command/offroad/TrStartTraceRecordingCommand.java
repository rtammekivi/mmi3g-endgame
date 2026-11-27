/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.offroad;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;

public class TrStartTraceRecordingCommand
extends Command {
    private int recordingMode;

    public TrStartTraceRecordingCommand(int n) {
        this.recordingMode = n;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262624, (long)this.recordingMode);
            Navigation.getInstance().getDSINav().trStartTraceRecording(this.recordingMode);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void trStartTraceRecordingResult(int n, long l, int n2) {
        Command.logChannel.log(10000000, 262625, (long)n, l, (long)n2);
        if (n == 0) {
            this.getCommandList().commandFinished();
        } else {
            this.getCommandList().commandAborted(n);
        }
    }
}

