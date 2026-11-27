/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.LIRestoreStateCommand;
import de.audi.tghu.navi.app.poi.POICategoryManager;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;

public class FetchCategoriesCommand
extends Command {
    private ArrayList categoryList;
    private boolean valueListResponded = false;
    private boolean spellerResultResponded = false;
    private CommandList postCommandList = null;

    public FetchCategoriesCommand() {
        this(new ArrayList());
    }

    private FetchCategoriesCommand(ArrayList arrayList) {
        this.categoryList = arrayList;
    }

    public void execute() {
        try {
            int n = this.categoryList.size();
            if (n == 0) {
                Command.logChannel.log(10000000, 262644);
                Navigation.getInstance().getDSINav().poiSetContext(Util.TOR9);
                Command.logChannel.log(10000000, 262645);
                Navigation.getInstance().getDSINav().liStartSpeller(32770, false, false, false);
            } else {
                this.spellerResultResponded = true;
                String string = ((LIValuelistelement)this.categoryList.remove((int)(n - 1))).data;
                Command.logChannel.log(10000000, 262646, (Object)string);
                Navigation.getInstance().getDSINav().lispRequestValueList(string, true);
            }
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    private void checkFinished() {
        if (this.valueListResponded && this.spellerResultResponded) {
            this.getCommandList().commandFinishedWithPostSequence(this.postCommandList);
        }
    }

    public void lispUpdateSpellerResult(String string, int n, boolean bl, boolean bl2, String string2, int n2, int n3, boolean bl3, boolean bl4, long l) {
        Command.logChannel.log(1000000, 262647);
        if (l == 0L) {
            this.spellerResultResponded = true;
            this.checkFinished();
        } else {
            this.getCommandList().commandAborted(l);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(1000000, 262648, l);
        this.valueListResponded = true;
        LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
        for (int i = 0; i < lIValuelistelementArray.length; ++i) {
            this.categoryList.add(lIValuelistelementArray[i]);
        }
        this.postCommandList = new CommandList();
        if ((long)this.categoryList.size() < l) {
            this.postCommandList.add(new FetchCategoriesCommand(this.categoryList));
        } else {
            POICategoryManager.getInstance().setCategories(this.categoryList);
            this.postCommandList.add(new LIRestoreStateCommand(POICategoryManager.getInstance().removeSpellerBackup(), false));
        }
        this.checkFinished();
    }
}

