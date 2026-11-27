/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;

public class LISPCancelSpellerCommand
extends Command {
    private boolean liResultResponded = false;
    private boolean isSpellerActiveResponded = false;

    public void execute() {
        if (DSIResponseContainer.getInstance().isLiIsSpellerActive()) {
            try {
                Command.logChannel.log(10000000, 262600);
                Navigation.getInstance().getDSINav().lispCancelSpeller();
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        } else {
            this.getCommandList().commandFinished();
        }
    }

    private void checkFinished() {
        if (this.isSpellerActiveResponded && this.liResultResponded) {
            this.getCommandList().commandFinished();
        }
    }

    public void updateLispIsSpellerActive(boolean bl) {
        Command.logChannel.log(10000000, 262601, bl);
        super.updateLispIsSpellerActive(bl);
        this.isSpellerActiveResponded = true;
        this.checkFinished();
    }

    public void liResult(long l) {
        Command.logChannel.log(10000000, 262602, l);
        super.liResult(l);
        this.liResultResponded = true;
        this.checkFinished();
    }
}

