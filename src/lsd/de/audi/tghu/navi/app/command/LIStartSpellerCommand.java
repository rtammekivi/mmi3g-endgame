/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import org.dsi.ifc.navigation.LIValuelist;

public class LIStartSpellerCommand
extends LIBaseCommand {
    private int selectionCriterion;
    private int selectionCriterion2;
    private boolean removeZipCode;
    private boolean removeTown;
    private boolean removeStreet;
    protected boolean valueListResponded = false;
    protected boolean spellerResultResponded = false;

    public LIStartSpellerCommand(int n, boolean bl, boolean bl2, boolean bl3) {
        this(n, -1, bl, bl2, bl3);
    }

    public LIStartSpellerCommand(int n, int n2, boolean bl, boolean bl2, boolean bl3) {
        this.selectionCriterion = n;
        this.selectionCriterion2 = n2;
        this.removeZipCode = bl;
        this.removeTown = bl2;
        this.removeStreet = bl3;
    }

    public void execute() {
        try {
            if (this.selectionCriterion2 == -1) {
                Command.logChannel.log(10000000, 262559, (long)this.selectionCriterion);
                Navigation.getInstance().getDSINav().liStartSpeller(this.selectionCriterion, this.removeZipCode, this.removeTown, this.removeStreet);
            } else {
                Command.logChannel.log(10000000, 262560, (long)this.selectionCriterion, (long)this.selectionCriterion2);
                Navigation.getInstance().getDSINav().liStartMultiCriteriaSpeller(this.selectionCriterion, this.selectionCriterion2, this.removeZipCode, this.removeTown, this.removeStreet);
            }
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    protected void checkFinished() {
        if (this.valueListResponded && this.spellerResultResponded) {
            this.getCommandList().commandFinished();
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(10000000, 262561);
        if (l == 0L) {
            this.defLispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4, l);
            this.spellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(10000000, 262562, l);
        this.defLiValueList(lIValuelist, l);
        this.valueListResponded = true;
        this.checkFinished();
    }
}

