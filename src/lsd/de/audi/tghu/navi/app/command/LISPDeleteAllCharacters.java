/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import org.dsi.ifc.navigation.LIValuelist;

public class LISPDeleteAllCharacters
extends LIBaseCommand {
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;

    public void execute() {
        if (DSIResponseContainer.getInstance().isLispIsUndoAvailable()) {
            try {
                Command.logChannel.log(10000000, 262592);
                Navigation.getInstance().getDSINav().lispDeleteAllCharacters();
            }
            catch (Exception exception) {
                this.getCommandList().commandAborted(exception);
            }
        } else {
            this.getCommandList().commandFinished();
        }
    }

    private void checkFinished() {
        if (this.valueListResponded && this.spellerResultResponded) {
            this.getCommandList().commandFinished();
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(10000000, 262593);
        if (l == 0L) {
            this.defLispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4, l);
            this.spellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(10000000, 262594, l);
        this.defLiValueList(lIValuelist, l);
        this.valueListResponded = true;
        this.checkFinished();
    }
}

