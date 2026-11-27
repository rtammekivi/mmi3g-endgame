/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.util.ListRowBuilder;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;

public class FillListByCompleteSpellerResultCommand
extends Command {
    private int selectionCriterion;
    private int selectionCriterion2;
    private boolean removeZipCode;
    private boolean removeTown;
    private boolean removeStreet;
    private CommandList postCommandList = null;
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;
    private ListRowBuilder listRowBuilder;
    private ListModelApp list;

    public FillListByCompleteSpellerResultCommand(ListModelApp listModelApp, ListRowBuilder listRowBuilder, int n, boolean bl, boolean bl2, boolean bl3) {
        this(listModelApp, listRowBuilder, n, -1, bl, bl2, bl3);
    }

    public FillListByCompleteSpellerResultCommand(ListModelApp listModelApp, ListRowBuilder listRowBuilder, int n, int n2, boolean bl, boolean bl2, boolean bl3) {
        this.list = listModelApp;
        this.listRowBuilder = listRowBuilder;
        this.selectionCriterion = n;
        this.selectionCriterion2 = n2;
        this.removeZipCode = bl;
        this.removeTown = bl2;
        this.removeStreet = bl3;
        listModelApp.clear();
    }

    private FillListByCompleteSpellerResultCommand(ListModelApp listModelApp, ListRowBuilder listRowBuilder) {
        this.list = listModelApp;
        this.listRowBuilder = listRowBuilder;
    }

    public void execute() {
        try {
            if (this.list.getLength() == 0) {
                if (this.selectionCriterion2 == -1) {
                    Command.logChannel.log(10000000, 262513);
                    Navigation.getInstance().getDSINav().liStartSpeller(this.selectionCriterion, this.removeZipCode, this.removeTown, this.removeStreet);
                } else {
                    Command.logChannel.log(10000000, 262514);
                    Navigation.getInstance().getDSINav().liStartMultiCriteriaSpeller(this.selectionCriterion, this.selectionCriterion2, this.removeZipCode, this.removeTown, this.removeStreet);
                }
            } else {
                Command.logChannel.log(10000000, 262515);
                String string = ((TextListCell)this.list.getCell(this.list.getLength() - 1, 0)).getText();
                Navigation.getInstance().getDSINav().lispRequestValueList(string, true);
            }
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        int n = this.list.getLength();
        if (n == 0) {
            if (this.valueListResponded && this.spellerResultResponded) {
                this.getCommandList().commandFinishedWithPostSequence(this.postCommandList);
            }
        } else if (this.valueListResponded) {
            this.getCommandList().commandFinishedWithPostSequence(this.postCommandList);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        int n3;
        Command.logChannel.log(10000000, 262516, l);
        DSIResponseContainer.getInstance().setLiValueList(lIValuelist, l);
        this.valueListResponded = true;
        n3 = this.list.getLength();
        if (l - (long)n3 <= 0L) {
            this.checkFinished();
            return;
        }
        if (n3 == 0 && (long)this.list.getMaxRows() < l) {
            this.list.setMaxRows((int)l);
        }
        int n4 = lIValuelist.getList().length;
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        int n;
        int n2;
        for (n2 = n = n3 > 0 ? 1 : 0; n2 < n4; ++n2) {
            this.list.addRow(this.listRowBuilder.buildListRow(lIValuelistelementArray[n2], n2));
        }
        n2 = this.list.getLength();
        if ((long)n2 < l) {
            this.postCommandList = new CommandList();
            this.postCommandList.add(new FillListByCompleteSpellerResultCommand(this.list, this.listRowBuilder));
        }
        this.checkFinished();
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(10000000, 262517);
        if (l == 0L) {
            DSIResponseContainer.getInstance().setLispUpdateSpellerResult(string, n, bl, bl2, string2, n2, n3, bl3, bl4);
            this.spellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }
}

