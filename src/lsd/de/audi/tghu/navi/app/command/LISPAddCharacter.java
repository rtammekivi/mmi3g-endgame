/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import org.dsi.ifc.navigation.LIValuelist;

public class LISPAddCharacter
extends LIBaseCommand {
    private String input;
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;

    public LISPAddCharacter(String string) {
        this.input = string;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262556, (Object)this.input);
            Navigation.getInstance().getDSINav().lispAddCharacter(this.input);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.valueListResponded && this.spellerResultResponded) {
            this.getCommandList().commandFinished();
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(10000000, 262557);
        if (l == 0L) {
            this.defLispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4, l);
            this.spellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(10000000, 262558, l);
        this.defLiValueList(lIValuelist, l);
        this.valueListResponded = true;
        this.checkFinished();
    }
}

