/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.poi.POIDataManager;
import org.dsi.ifc.navigation.LIValuelist;

public class SpellerTextChangedCommand
extends Command {
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;
    private int dataType;
    private boolean undoAvailable;
    private boolean rotationAvailable;
    private String text;
    private char latestChar;

    public SpellerTextChangedCommand(int n, boolean bl, boolean bl2, String string, char c) {
        this.dataType = n;
        this.undoAvailable = bl;
        this.rotationAvailable = bl2;
        this.text = string;
        this.latestChar = c;
    }

    public void execute() {
        try {
            if ("".equals(this.text)) {
                Command.logChannel.log(1000000, 262675);
                Navigation.getInstance().getDSINav().lispDeleteAllCharacters();
            } else if (this.latestChar == '\b' && this.undoAvailable) {
                Command.logChannel.log(1000000, 262676);
                Navigation.getInstance().getDSINav().lispUndoCharacter();
            } else if (this.latestChar == '\b' && !this.undoAvailable) {
                Command.logChannel.log(10000, 262677);
                this.getCommandList().commandAborted("undo not available");
            } else if (this.latestChar == ',' && this.rotationAvailable) {
                Command.logChannel.log(1000000, 262678);
                Navigation.getInstance().getDSINav().lispAddCharacter(String.valueOf('%'));
            } else {
                Command.logChannel.log(1000000, 262679, this.latestChar);
                Navigation.getInstance().getDSINav().lispAddCharacter(String.valueOf(this.latestChar));
            }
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
        Command.logChannel.log(1000000, 262680);
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLispValidCharacters(string2);
            DSIResponseContainer.getInstance().setLispCurrentInput(string);
            DSIResponseContainer.getInstance().setLispIsFullMatch(bl);
            DSIResponseContainer.getInstance().setLispIsUndoAvailable(bl2);
            POIDataManager.getInstance().updateSpellerData(this.dataType, string2, string, bl, bl2);
            this.spellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, 262681, l);
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        POIDataManager.getInstance().updateSpellerList(this.dataType, lIValuelist, l);
        this.valueListResponded = true;
        this.checkFinished();
    }
}

