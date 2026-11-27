/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.BackupStateCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.poi.FetchCategoriesCommand;
import de.audi.tghu.navi.app.command.poi.POISetSortOrderCommand;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelistelement;

public class POICategoryManager
implements BackupStateCommand.StateResultHandler {
    private static POICategoryManager categoryManager;
    private LogChannel logChannel = Navigation.getLogChannel();
    private LIValuelistelement[] categories = null;
    private LISpellerData spellerBackup = null;
    private POICategoriesObserver observer = null;
    private boolean active = false;

    private POICategoryManager() {
    }

    public static POICategoryManager getInstance() {
        if (categoryManager == null) {
            categoryManager = new POICategoryManager();
        }
        return categoryManager;
    }

    public void setCategories(ArrayList arrayList) {
        this.logChannel.log(10000000, 263504, (Object)arrayList);
        if (arrayList != null) {
            this.categories = new LIValuelistelement[arrayList.size()];
            for (int i = 0; i < this.categories.length; ++i) {
                this.categories[i] = (LIValuelistelement)arrayList.get(i);
            }
        } else {
            this.categories = null;
        }
    }

    public CommandList languageChanged() {
        this.logChannel.log(10000000, 263505, this.active);
        this.setCategories(null);
        CommandList commandList = null;
        if (this.active) {
            commandList = new CommandList();
            commandList.add(this.fetchPOICategories());
        }
        return commandList;
    }

    public void registerObserver(POICategoriesObserver pOICategoriesObserver) {
        this.logChannel.log(10000000, 263506, (Object)pOICategoriesObserver);
        this.observer = pOICategoriesObserver;
    }

    public CommandList fetchPOICategories() {
        this.logChannel.log(10000000, 263507);
        CommandList commandList = new CommandList();
        if (this.observer != null) {
            if (this.categories == null) {
                this.active = true;
                commandList.add(new BackupStateCommand(this));
                commandList.add(new POISetSortOrderCommand(0));
                commandList.add(new FetchCategoriesCommand());
            }
            commandList.add(new Command("fetchPOICategories.notifyObserver"){

                public void execute() {
                    POICategoryManager.this.observer.processCategories(POICategoryManager.this.categories);
                    this.getCommandList().commandFinished();
                }
            });
        }
        return commandList;
    }

    public LISpellerData removeSpellerBackup() {
        LISpellerData lISpellerData = this.spellerBackup;
        this.spellerBackup = null;
        return lISpellerData;
    }

    public void handleStateResult(LISpellerData lISpellerData) {
        this.spellerBackup = lISpellerData;
    }

    public static interface POICategoriesObserver {
        public void processCategories(LIValuelistelement[] var1);
    }
}

