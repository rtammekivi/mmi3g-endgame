/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.model.SlidingListModelListener;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.HandleCityHistoryCommand;
import de.audi.tghu.navi.app.command.LIGetStateCommand;
import de.audi.tghu.navi.app.command.LISPRequestValueList;
import de.audi.tghu.navi.app.command.LISPRequestValueListLD;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.poi.LispSetInputCommand;
import de.audi.tghu.navi.app.command.poi.PreparePOIAfterSelCityCommand;
import de.audi.tghu.navi.app.command.poi.SpellerTextChangedCommand;
import de.audi.tghu.navi.app.command.poi.StartNonPOISpellerCommand;
import de.audi.tghu.navi.app.poi.POIDataManager;
import de.audi.tghu.navi.app.poi.POIModelManager;
import de.audi.tghu.navi.app.slidinglist.poi.AmbiguousSelCityRow;
import de.audi.tghu.navi.app.slidinglist.poi.SelCityRow;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;

public class POISpellCityListener
implements MatchSpellerListener,
SlidingListModelListener {
    private NaviModelBank modelBank = Navigation.getModelBank();

    public POISpellCityListener() {
        this.setListeners();
    }

    private void setListeners() {
        this.modelBank.navDestPOISelCitySpellerMatchspeller.setMaxLength(128);
        this.modelBank.navDestPOISelCitySpellerMatchspeller.setSpellerListener(this);
        this.modelBank.navDestPOISelCityListSlidingList.setListListener(this);
        this.modelBank.navDestPOISelAmbCitySlidingList.setListListener(this);
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        Navigation.getLogChannel().log(10000000, 263533, (long)n);
        CommandList commandList = this.specialSignTyped();
        if (commandList != null) {
            commandList.execute("POISpellCityListener#keyTyped");
        }
        Navigation.fireModelEvent(40207);
    }

    public void textChanged(int n, String string, char c) {
        this.modelBank.navDestPOISelCitySpellerMatchspeller.setStatus(0);
        CommandList commandList = new CommandList();
        boolean bl = DSIResponseContainer.getInstance().isLispIsUndoAvailable();
        boolean bl2 = Util.hasCharacter(this.modelBank.navDestPOISelCitySpellerMatchspeller.getValidChars(), 37);
        commandList.add(new SpellerTextChangedCommand(0, bl, bl2, string, c));
        commandList.add(new Command("POISpellCityListener#textChanged#jump5"){

            public void execute() {
                CommandList commandList = null;
                long l = DSIResponseContainer.getInstance().getLispValueListCount();
                if (0L < l && l < 6L) {
                    commandList = POISpellCityListener.this.specialSignTyped();
                    Navigation.fireModelEvent(40207);
                }
                this.getCommandList().commandFinishedWithPostSequence(commandList);
            }
        });
        commandList.execute("POISpellCityListener#textChanged");
    }

    public void itemFocused(int n, ListRow listRow, int n2, int n3) {
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(10000000, 263534, (Object)listRow, (long)n);
        String string;
        CommandList commandList;
        if (n == 40205) {
            SelCityRow selCityRow = (SelCityRow)listRow;
            Location location = selCityRow.getLastCity();
            boolean bl = selCityRow.isToRefine();
            string = selCityRow.getSelectionInput();
            this.updateAmbigiousCityModels(string, bl);
            commandList = this.selectListItem(string, bl, location);
            commandList.execute("POISpellCityListener#itemSelected");
            Navigation.fireModelEvent(n);
        } else if (n == 40202) {
            AmbiguousSelCityRow ambiguousSelCityRow = (AmbiguousSelCityRow)listRow;
            string = ambiguousSelCityRow.getSelectionInput();
            commandList = this.selectListItem(string, false, null);
            commandList.execute("POISpellCityListener#itemSelected");
            Navigation.fireModelEvent(n);
        } else {
            Navigation.getLogChannel().log(100000, 263535, (long)n);
        }
    }

    private CommandList specialSignTyped() {
        CommandList commandList = null;
        boolean bl = DSIResponseContainer.getInstance().getLispValueListCount() == 1L;
        if (bl) {
            LIValuelistelement lIValuelistelement = POIDataManager.getInstance().getFirstElementOfCitySpeller();
            boolean bl3 = lIValuelistelement.toRefine;
            String string = lIValuelistelement.getDataForSetInput();
            this.updateAmbigiousCityModels(string, bl3);
            commandList = this.selectListItem(string, bl3, null);
        }
        return commandList;
    }

    private CommandList selectListItem(String string, boolean bl, Location location) {
        CommandList commandList = new CommandList();
        commandList.add(new LIGetStateCommand(string));
        if (location == null) {
            commandList.add(LispSetInputCommand.constructNonPOISetInputCommand(string));
            if (bl) {
                commandList.add(new StartNonPOISpellerCommand(127, 1, false, false, false));
            } else {
                commandList.add(new HandleCityHistoryCommand());
                commandList.add(new PreparePOIAfterSelCityCommand());
            }
        } else {
            commandList.add(new LISetCurrentLDCommand(location));
            commandList.add(new HandleCityHistoryCommand());
            commandList.add(new PreparePOIAfterSelCityCommand());
        }
        return commandList;
    }

    private void updateAmbigiousCityModels(String string, boolean bl) {
        this.modelBank.navDestPOICityAmbigChoice.setValue(bl ? 1 : 0);
        if (bl) {
            POIModelManager.updateAmbiguousCityName(Util.unrollRotatingEntry(string));
        }
    }

    public void requestRowsAfter(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(1000000, 263536, (Object)listRow, (long)n);
        if (n == 40205) {
            SelCityRow selCityRow = (SelCityRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOISelCityListSlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(selCityRow.getAnchor(), true, selCityRow.getOffset(), slidingListModelApp, selCityRow.getBuilder()));
            commandList.execute("POISpellCityListener#requestRowsAfter");
        } else if (n == 40202) {
            AmbiguousSelCityRow ambiguousSelCityRow = (AmbiguousSelCityRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOISelAmbCitySlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(ambiguousSelCityRow.getAnchor(), true, ambiguousSelCityRow.getOffset(), slidingListModelApp, ambiguousSelCityRow.getBuilder()));
            commandList.execute("POISpellCityListener#requestRowsAfter");
        }
    }

    public void requestRowsBefore(int n, ListRow listRow, int n2) {
        Navigation.getLogChannel().log(1000000, 263537, (Object)listRow, (long)n);
        if (n == 40205) {
            SelCityRow selCityRow = (SelCityRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOISelCityListSlidingList;
            int n3 = selCityRow.getOffset();
            if (n3 >= 0) {
                ArrayList arrayList = CityHistory.getInstance().getMatchingLastCities(DSIResponseContainer.getInstance().getLispCurrentInput(), DSIResponseContainer.getInstance().getLiCurrentLD().getCountryAbbreviation());
                boolean bl = DSIResponseContainer.getInstance().isLispIsFullMatch();
                CommandList commandList = new CommandList();
                commandList.add(new LISPRequestValueListLD(selCityRow.getAnchor(), false, n3, slidingListModelApp, SelCityRow.getLastDestinationRowBuilder(), arrayList, bl));
                commandList.execute("POISpellCityListener#requestRowsBefore");
            } else {
                Navigation.getLogChannel().log(100000, 263538, (long)n3);
            }
        } else if (n == 40202) {
            AmbiguousSelCityRow ambiguousSelCityRow = (AmbiguousSelCityRow)listRow;
            SlidingListModelApp slidingListModelApp = this.modelBank.navDestPOISelAmbCitySlidingList;
            CommandList commandList = new CommandList();
            commandList.add(new LISPRequestValueList(ambiguousSelCityRow.getAnchor(), false, ambiguousSelCityRow.getOffset(), slidingListModelApp, ambiguousSelCityRow.getBuilder()));
            commandList.execute("POISpellCityListener#requestRowsBefore");
        }
    }

    public void rebuildListFromStart(int n) {
    }

    public void rebuildListFromEnd(int n) {
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }

    public void fastScrolling(int n, byte by, ListRow listRow) {
    }

    public void scrollingActive(int n, boolean bl) {
    }
}

