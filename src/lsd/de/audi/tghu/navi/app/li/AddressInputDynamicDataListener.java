/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li;

import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.model.MatchspellerModel;
import de.audi.atip.hmi.model.SlidingListModelListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelApp;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.BackupStateCommand;
import de.audi.tghu.navi.app.command.CheckNavigableCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.HandleCityHistoryCommand;
import de.audi.tghu.navi.app.command.HandleCitypartsCommand;
import de.audi.tghu.navi.app.command.LIGetStateCommand;
import de.audi.tghu.navi.app.command.LISPAddCharacter;
import de.audi.tghu.navi.app.command.LISPCancelSpellerCommand;
import de.audi.tghu.navi.app.command.LISPDeleteAllCharacters;
import de.audi.tghu.navi.app.command.LISPRequestValueList;
import de.audi.tghu.navi.app.command.LISPRequestValueListLD;
import de.audi.tghu.navi.app.command.LISPSetInputCommand;
import de.audi.tghu.navi.app.command.LISPUndoCharacter;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.LIStartSpellerCommand;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.RefreshMultiCriterionSpellerCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.AddressInputScreenHelper;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import de.audi.tghu.navi.app.li.sc.SpellerContextManager;
import de.audi.tghu.navi.app.slidinglist.AddressPartListRow;
import de.audi.tghu.navi.app.slidinglist.CountryListRow;
import de.audi.tghu.navi.app.slidinglist.LastCityListRow;
import de.audi.tghu.navi.app.slidinglist.NavigationSlidingListRow;
import de.audi.tghu.navi.app.util.LastDestinationSpellerUtil;
import de.audi.tghu.navi.app.util.ListUtils;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;

public class AddressInputDynamicDataListener
implements MatchSpellerListener,
SlidingListModelListener,
ListListener {
    private static LogChannel logChannel;
    private NaviModelBank modelBank;

    public AddressInputDynamicDataListener() {
        logChannel = Navigation.getLogChannel();
        this.modelBank = Navigation.getModelBank();
        logChannel.log(10000000, 263042);
    }

    public void keyTyped(int n) {
        logChannel.log(10000000, 263043, (long)n);
        String string;
        int n2;
        CommandList commandList;
        switch (n) {
            case 40022: {
                n2 = this.modelBank.navEditCitynameChoice.getValue();
                if (n2 != 3) {
                    string = LastDestinationSpellerUtil.getFirstValueListElement().getData();
                    commandList = new CommandList(0);
                    commandList.add(new LIGetStateCommand(string));
                    commandList.add(new LISPSetInputCommand(string, true));
                    commandList.add(new CheckNavigableCommand(this.modelBank.navCityFollowupValidDestinationChoice));
                    this.modelBank.navDestCityFollowupSubcenterAvailableChoice.setValue(0);
                    this.modelBank.navDestSelAmbZipContainsCitiesChoice.setValue(0);
                    if (n2 == 1) {
                        this.modelBank.navSelectAmbCityLabel.setText(Util.unrollRotatingEntry(string));
                        commandList.add(new LISPCancelSpellerCommand());
                        commandList.add(new LIStartSpellerCommand(127, false, false, true));
                    } else {
                        HandleCitypartsCommand handleCitypartsCommand = new HandleCitypartsCommand();
                        commandList.add(new BackupStateCommand(handleCitypartsCommand));
                        commandList.add(handleCitypartsCommand);
                    }
                    commandList.execute("AddressInputDynamicDataListener#keyTyped.CITY_MATCHSPELLER");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40087: {
                n2 = this.modelBank.navEditStreetnameChoice.getValue();
                if (n2 != 3) {
                    string = ListUtils.getListText(0, 40086);
                    commandList = new CommandList(0);
                    commandList.add(new LIGetStateCommand(string));
                    commandList.add(new LISPSetInputCommand(string, true));
                    commandList.add(new CheckNavigableCommand(this.modelBank.navStreetFollowupValidDestinationChoice));
                    commandList.execute("AddressInputDynamicDataListener#keyTyped.NAV_DEST_EDIT_STREET_AFTER_CITY_MATCHSPELLER");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40045: {
                n2 = this.modelBank.navEditHnChoice.getValue();
                commandList = this.selectCrossingHN(n2, this.modelBank.housenumberMatchspeller.getText());
                commandList.execute("AddressInputDynamicDataListener#keyTyped.HOUSENUMBER_MATCHSPELLER");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40037: {
                n2 = this.modelBank.navEditCrossChoice.getValue();
                if (n2 != 3) {
                    commandList = this.selectCrossingHN(n2, ListUtils.getListText(0, 40239));
                    commandList.execute("AddressInputDynamicDataListener#keyTyped.CROSS_MATCHSPELLER");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40221: {
                n2 = this.modelBank.navDestSelStreetAmbCityAmbiguousChoice.getValue();
                if (n2 != 3) {
                    string = ListUtils.getListText(0, 40226);
                    commandList = new CommandList(0);
                    commandList.add(new LIGetStateCommand(string));
                    commandList.add(new LISPSetInputCommand(string, true));
                    if (n2 == 1) {
                        this.modelBank.navDestSelStreetAmbCityChoiceSubtitleLabel.setText(Util.unrollRotatingEntry(string));
                        commandList.add(new LISPCancelSpellerCommand());
                        commandList.add(new LIStartSpellerCommand(127, false, false, true));
                    }
                    if (n2 == 0) {
                        commandList.add(AddressInputManager.getInstance().stopAddressInput());
                    }
                    commandList.execute("AddressInputDynamicDataListener#keyTyped.NAV_DEST_SEL_STREET_AMB_CITY_MATCHSPELLER");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40575: {
                n2 = this.modelBank.navDestCityFollowupEditCitypartsChoice.getValue();
                if (n2 != 3) {
                    commandList = this.selectAndCheckAddressComplete(n2, ListUtils.getListText(0, 40576));
                    commandList.execute("AddressInputDynamicDataListener#keyTyped.NAV_DEST_CITY_FOLLOW_UP_PARTS_MATCHSPELLER");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            default: {
                logChannel.log(10000, 263044, (long)n);
            }
        }
    }

    private CommandList selectAndCheckAddressComplete(int n, String string) {
        CommandList commandList = new CommandList(0);
        if (n != 3) {
            commandList.add(new LIGetStateCommand(string));
            if (AddressInputScreenHelper.getInstance().isNavDestFormEditActive()) {
                commandList.add(new RGStopGuidanceCommand());
            }
            commandList.add(new LISPSetInputCommand(string, true));
        }
        if (n == 0) {
            commandList.add(AddressInputManager.getInstance().stopAddressInput());
        }
        return commandList;
    }

    private CommandList selectCrossingHN(int n, String string) {
        CommandList commandList = new CommandList(0);
        if (n != 3) {
            commandList.add(new LIGetStateCommand(string, null, SpellerContextManager.getSpellerContext(2)));
            commandList.add(new LISPSetInputCommand(string, true));
            commandList.add(new Command("SelectCrossingHNCommand"){

                public void execute() {
                    CommandList commandList = new CommandList();
                    Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
                    if (location.isNavigable()) {
                        Command.logChannel.log(10000000, "SelectCrossingHNCommand#execute() - accept valid destination!");
                        ((AddressInputDynamicDataListener)AddressInputDynamicDataListener.this).modelBank.navCrossHnValidDestinationChoice.setValue(1);
                        if (AddressInputScreenHelper.getInstance().isNavDestFormEditActive()) {
                            commandList.add(new RGStopGuidanceCommand());
                        }
                        commandList.add(AddressInputManager.getInstance().stopAddressInput());
                    } else {
                        ((AddressInputDynamicDataListener)AddressInputDynamicDataListener.this).modelBank.navCrossHnValidDestinationChoice.setValue(0);
                        boolean bl = DSIResponseContainer.getInstance().isLiIsRefinementRequired();
                        AddressInputScreenHelper.getInstance().setRefineByCity(!bl);
                        if (bl) {
                            Command.logChannel.log(10000000, "SelectCrossingHNCommand#execute() - location not valid, start refinement speller!");
                            ((AddressInputDynamicDataListener)AddressInputDynamicDataListener.this).modelBank.navSelectAmbStreetLabel.setText(LocationFormatter.formatStreet(location));
                            commandList.add(new LISPCancelSpellerCommand());
                            commandList.add(new LIStartSpellerCommand(127, false, false, false));
                        } else {
                            Command.logChannel.log(10000000, "SelectCrossingHNCommand#execute() - location not valid, start city speller!");
                            commandList.add(AddressInputDynamicDataListener.this.getStreetFirstSelectTownCommandList());
                        }
                    }
                    this.getCommandList().commandFinishedWithPostSequence(commandList);
                }
            });
        }
        return commandList;
    }

    public void textChanged(final int id, String string, char c) {
        logChannel.log(10000000, 263045);
        Navigation.getInstance().getModel(id).setStatus(0);
        CommandList commandList = new CommandList(1);
        if ("".equals(string)) {
            commandList.add(new LISPDeleteAllCharacters());
        } else if (c == '\b') {
            commandList.add(new LISPUndoCharacter());
        } else if (c == ',' && ((MatchspellerModel)Navigation.getInstance().getModel(id)).getValidChars().indexOf(37) > -1) {
            commandList.add(new LISPAddCharacter(new String(new char[]{'%'})));
        } else {
            commandList.add(new LISPAddCharacter(new String(new char[]{c})));
        }
        if (id == 40022) {
            commandList.add(new RefreshMultiCriterionSpellerCommand(2, 6, this.modelBank.navEditCitySubtitleChoice));
        } else if (id == 40221) {
            commandList.add(new RefreshMultiCriterionSpellerCommand(2, 6, this.modelBank.navDestSelStreetAmbCitySubtitleChoice));
        }
        commandList.add(new Command("AddressInputDynamicDataListener#textChanged#jump5"){

            public void execute() {
                long l = DSIResponseContainer.getInstance().getLispValueListCount();
                if (0L < l && l < 6L && !DSIResponseContainer.getInstance().isLispMultiCriteriaIsAmbiguous() && id != 40045) {
                    AddressInputDynamicDataListener.this.keyTyped(id);
                } else {
                    Navigation.getInstance().getModel(id).setStatus(1);
                }
                this.getCommandList().commandFinished();
            }
        });
        commandList.execute("AddressInputDynamicDataListener#textChanged");
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void itemFocused(int n, ListRow listRow, int n2, int n3) {
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
        logChannel.log(10000000, 263046, (Object)listRow, (long)n);
        String string;
        int n3;
        CommandList commandList = null;
        switch (n) {
            case 40523:
                AddressPartListRow addressPartListRow = (AddressPartListRow)listRow;
                Util.updateChoice(this.modelBank.navEditCitynameChoice, true, addressPartListRow.isToRefine());
                string = addressPartListRow.getText();
                n3 = this.modelBank.navEditCitynameChoice.getValue();
                if (n3 != 3) {
                    commandList = new CommandList(0);
                    int n4 = addressPartListRow.getOffset();
                    if (n4 == -1) {
                        Location location = ((LastCityListRow)addressPartListRow).getLastCity();
                        commandList.add(new LIGetStateCommand(string));
                        commandList.add(new LISetCurrentLDCommand(location));
                        commandList.add(new CheckNavigableCommand(this.modelBank.navCityFollowupValidDestinationChoice));
                        commandList.add(new HandleCityHistoryCommand());
                        HandleCitypartsCommand handleCitypartsCommand = new HandleCitypartsCommand();
                        commandList.add(new BackupStateCommand(handleCitypartsCommand));
                        commandList.add(handleCitypartsCommand);
                    } else {
                        commandList.add(new LIGetStateCommand(string));
                        commandList.add(new LISPSetInputCommand(string, true));
                        commandList.add(new CheckNavigableCommand(this.modelBank.navCityFollowupValidDestinationChoice));
                        if (n3 == 1) {
                            this.modelBank.navSelectAmbCityLabel.setText(Util.unrollRotatingEntry(string));
                            commandList.add(new LISPCancelSpellerCommand());
                            commandList.add(new LIStartSpellerCommand(127, false, false, false));
                        } else {
                            HandleCitypartsCommand handleCitypartsCommand = new HandleCitypartsCommand();
                            commandList.add(new BackupStateCommand(handleCitypartsCommand));
                            commandList.add(handleCitypartsCommand);
                        }
                    }
                    commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_SELECT_CITY_SLIDING_LIST");
                }
                Navigation.fireModelEvent(n);
                break;
            case 40519: {
                Util.updateChoice(this.modelBank.navEditCitynameChoice, true, false);
                string = ((AddressPartListRow)listRow).getText();
                n3 = this.modelBank.navEditCitynameChoice.getValue();
                if (n3 != 3) {
                    commandList = new CommandList(0);
                    commandList.add(new LIGetStateCommand(string));
                    commandList.add(new LISPSetInputCommand(string, true));
                    commandList.add(new CheckNavigableCommand(this.modelBank.navCityFollowupValidDestinationChoice));
                    HandleCitypartsCommand handleCitypartsCommand = new HandleCitypartsCommand();
                    commandList.add(new BackupStateCommand(handleCitypartsCommand));
                    commandList.add(handleCitypartsCommand);
                    commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_SELECT_AMB_CITY_SLIDING_LIST");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40079: {
                string = ((AddressPartListRow)listRow).getText();
                commandList = new CommandList(0);
                if (AddressInputScreenHelper.getInstance().isNavDestFormEditActive()) {
                    commandList.add(new RGStopGuidanceCommand());
                }
                commandList.add(new LISPSetInputCommand(string, true));
                commandList.add(AddressInputManager.getInstance().stopAddressInput());
                commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_DEST_CITY_FOLLOWUP_CENTER_SLIDING_LIST");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40217: {
                string = ((AddressPartListRow)listRow).getText();
                commandList = new CommandList(0);
                commandList.add(new LISPSetInputCommand(string, true));
                commandList.add(AddressInputManager.getInstance().stopAddressInput());
                commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_DEST_SEL_AMB_ZIP_SLIDING_LIST");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40220: {
                Util.updateChoice(this.modelBank.navDestSelStreetAmbCityAmbiguousChoice, true, ((AddressPartListRow)listRow).isToRefine());
                string = ((AddressPartListRow)listRow).getText();
                n3 = this.modelBank.navDestSelStreetAmbCityAmbiguousChoice.getValue();
                if (n3 != 3) {
                    commandList = new CommandList(0);
                    commandList.add(new LIGetStateCommand(string));
                    commandList.add(new LISPSetInputCommand(string, true));
                    if (n3 == 1) {
                        this.modelBank.navDestSelStreetAmbCityChoiceSubtitleLabel.setText(Util.unrollRotatingEntry(string));
                        commandList.add(new LISPCancelSpellerCommand());
                        commandList.add(new LIStartSpellerCommand(127, false, false, false));
                    }
                    if (n3 == 0) {
                        if (AddressInputScreenHelper.getInstance().isNavDestFormEditActive()) {
                            commandList.add(new RGStopGuidanceCommand());
                        }
                        commandList.add(AddressInputManager.getInstance().stopAddressInput());
                    }
                    commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_DEST_SEL_STREET_AMB_CITY_SLIDING_LIST");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40223: {
                Util.updateChoice(this.modelBank.navDestSelStreetAmbCityAmbiguousChoice, true, false);
                string = ((AddressPartListRow)listRow).getText();
                n3 = this.modelBank.navDestSelStreetAmbCityAmbiguousChoice.getValue();
                if (n3 != 3) {
                    commandList = new CommandList(0);
                    commandList.add(new LIGetStateCommand(string));
                    commandList.add(new LISPSetInputCommand(string, true));
                    if (AddressInputScreenHelper.getInstance().isNavDestFormEditActive()) {
                        commandList.add(new RGStopGuidanceCommand());
                    }
                    commandList.add(AddressInputManager.getInstance().stopAddressInput());
                    commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_DEST_SEL_STREET_AMB_CITY_CHOICE_SLIDING_LIST");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40525: {
                Util.updateChoice(this.modelBank.navEditStreetnameChoice, true, ((AddressPartListRow)listRow).isToRefine());
                string = ((AddressPartListRow)listRow).getText();
                n3 = this.modelBank.navEditStreetnameChoice.getValue();
                if (n3 != 3) {
                    commandList = new CommandList(0);
                    commandList.add(new LIGetStateCommand(string));
                    commandList.add(new LISPSetInputCommand(string, true));
                    commandList.add(new CheckNavigableCommand(this.modelBank.navStreetFollowupValidDestinationChoice));
                    commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_SELECT_STREET_SLIDING_LIST");
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40521: {
                Util.updateChoice(this.modelBank.navEditStreetnameChoice, true, false);
                string = ((AddressPartListRow)listRow).getText();
                n3 = this.modelBank.navEditStreetnameChoice.getValue();
                commandList = new CommandList(0);
                if (n3 != 3) {
                    commandList = new CommandList(0);
                    commandList.add(new LIGetStateCommand(string));
                    commandList.add(new LISPSetInputCommand(string, true));
                }
                if (n3 == 0) {
                    if (AddressInputScreenHelper.getInstance().isNavDestFormEditActive()) {
                        commandList.add(new RGStopGuidanceCommand());
                    }
                    commandList.add(AddressInputManager.getInstance().stopAddressInput());
                }
                commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_SELECT_AMB_STREET_SLIDING_LIST");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40038: {
                Util.updateChoice(this.modelBank.navEditCrossChoice, true, ((AddressPartListRow)listRow).isToRefine());
                string = ((AddressPartListRow)listRow).getText();
                n3 = this.modelBank.navEditCrossChoice.getValue();
                commandList = this.selectCrossingHN(n3, string);
                commandList.execute("AddressInputDynamicDataListener#itemSelected.CROSS_SLIDING_LIST");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40524: {
                Util.updateChoice(this.modelBank.navEditHnChoice, true, ((AddressPartListRow)listRow).isToRefine());
                string = ((AddressPartListRow)listRow).getText();
                n3 = this.modelBank.navEditHnChoice.getValue();
                commandList = this.selectCrossingHN(n3, string);
                commandList.execute("AddressInputDynamicDataListener#itemSelected.NAV_SELECT_HN_SLIDING_LIST");
                Navigation.fireModelEvent(n);
                break;
            }
            default: {
                logChannel.log(100000, 263047);
            }
        }
    }

    private CommandList getStreetFirstSelectTownCommandList() {
        Util.resetMatchspeller(this.modelBank.navDestSelStreetAmbCityMatchspeller, this.modelBank.navDestSelStreetAmbCityPreviewList);
        CommandList commandList = new CommandList();
        commandList.add(new LISPCancelSpellerCommand());
        int n = 2;
        int n2 = 6;
        if (DSIResponseContainer.getInstance().selectionCriterionAvailable(n) && DSIResponseContainer.getInstance().selectionCriterionAvailable(n2)) {
            commandList.add(new LIStartSpellerCommand(n, n2, false, false, false));
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(n)) {
            commandList.add(new LIStartSpellerCommand(n, false, false, false));
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(n2)) {
            commandList.add(new LIStartSpellerCommand(n2, false, false, false));
        }
        commandList.add(new RefreshMultiCriterionSpellerCommand(n, n2, this.modelBank.navDestSelStreetAmbCitySubtitleChoice));
        return commandList;
    }

    public void requestRowsAfter(int n, ListRow listRow, int n2) {
        logChannel.log(10000000, 263048, (Object)listRow, (long)n);
        NavigationSlidingListRow navigationSlidingListRow = null;
        SlidingListModelApp slidingListModelApp = null;
        try {
            navigationSlidingListRow = (NavigationSlidingListRow)listRow;
            slidingListModelApp = (SlidingListModelApp)((Object)this.modelBank.getModel(n));
        }
        catch (Exception exception) {
            logChannel.log(10000, 263049, (Object)"", (Throwable)exception);
            return;
        }
        CommandList commandList = new CommandList(0);
        commandList.add(new LISPRequestValueList(navigationSlidingListRow.getAnchor(), true, navigationSlidingListRow.getOffset(), slidingListModelApp, navigationSlidingListRow.getBuilder()));
        commandList.execute("AddressInputDynamicDataListener#requestRowsAfter");
    }

    public void requestRowsBefore(int n, ListRow listRow, int n2) {
        logChannel.log(10000000, 263050, (Object)listRow, (long)n);
        NavigationSlidingListRow navigationSlidingListRow = null;
        SlidingListModelApp slidingListModelApp = null;
        try {
            navigationSlidingListRow = (NavigationSlidingListRow)listRow;
            slidingListModelApp = (SlidingListModelApp)((Object)this.modelBank.getModel(n));
        }
        catch (Exception exception) {
            logChannel.log(10000, 263051, (Throwable)exception);
            return;
        }
        int n3 = navigationSlidingListRow.getOffset();
        CommandList commandList = new CommandList(0);
        if (n == 40523) {
            if (n3 >= 0) {
                ArrayList arrayList = CityHistory.getInstance().getMatchingLastCities(DSIResponseContainer.getInstance().getLispCurrentInput(), DSIResponseContainer.getInstance().getLiCurrentLD().getCountryAbbreviation());
                boolean bl = DSIResponseContainer.getInstance().isLispIsFullMatch();
                commandList.add(new LISPRequestValueListLD(navigationSlidingListRow.getAnchor(), false, n3, slidingListModelApp, LastCityListRow.getLastDestinationRowBuilder(), arrayList, bl));
            } else {
                logChannel.log(10000000, 263052, (long)n3);
            }
        } else {
            commandList.add(new LISPRequestValueList(navigationSlidingListRow.getAnchor(), false, n3, slidingListModelApp, navigationSlidingListRow.getBuilder()));
        }
        commandList.execute("AddressInputDynamicDataListener#requestRowsBefore");
    }

    public void rebuildListFromStart(int n) {
    }

    public void rebuildListFromEnd(int n) {
    }

    public void fastScrolling(int n, byte by, ListRow listRow) {
    }

    public void scrollingActive(int n, boolean bl) {
    }

    public void liValueList() {
        logChannel.log(10000000, 263053);
        LIValuelist lIValuelist = DSIResponseContainer.getInstance().getLispValueList();
        long l = DSIResponseContainer.getInstance().getLispValueListCount();
        String string = DSIResponseContainer.getInstance().getLispCurrentInput();
        SpellerContext spellerContext = AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        int n = spellerContext == null ? 0 : spellerContext.getContextID();
        int n2 = DSIResponseContainer.getInstance().getLispCurrentSelectionCriterion();
        if (n2 == 0 && DSIResponseContainer.getInstance().isLispMultiCriteriaIsActive()) {
            n2 = DSIResponseContainer.getInstance().getLispMultiCriteriaCriterion1();
        }
        this.updateListChoiceModels();
        switch (n2) {
            case 1: {
                this.updateAvailableCountries(lIValuelist);
                break;
            }
            case 127: {
                if (n == 2) {
                    if (AddressInputScreenHelper.getInstance().isRefineByCity()) {
                        ListUtils.initializeAddressPartSlidingList(this.modelBank.navDestSelStreetAmbCityChoiceSlidingList, lIValuelist, l);
                        break;
                    }
                    ListUtils.initializeAddressPartSlidingList(this.modelBank.navSelectAmbStreetSlidingList, lIValuelist, l);
                    break;
                }
                ListUtils.initializeAddressPartSlidingList(this.modelBank.navSelectAmbCitySlidingList, lIValuelist, l);
                break;
            }
            case 2: 
            case 6: {
                if (n == 3) {
                    ListUtils.initializeAddressPartSlidingList(this.modelBank.navDestSelAmbZipSlidingList, lIValuelist, l);
                    break;
                }
                if (n == 2) {
                    MatchspellerModelApp matchspellerModelApp = this.modelBank.navDestSelStreetAmbCityMatchspeller;
                    ListModelApp listModelApp = this.modelBank.navDestSelStreetAmbCityPreviewList;
                    SlidingListModelApp slidingListModelApp = this.modelBank.navDestSelStreetAmbCitySlidingList;
                    if (string.length() > 0) {
                        matchspellerModelApp.setMatchCount((int)l, 1);
                        ListUtils.updateList(listModelApp, lIValuelist);
                    } else {
                        matchspellerModelApp.setMatchCount((int)l, 0);
                        listModelApp.clear();
                    }
                    ListUtils.initializeAddressPartSlidingList(slidingListModelApp, lIValuelist, l);
                    break;
                }
                MatchspellerModelApp matchspellerModelApp = this.modelBank.cityMatchspeller;
                ListModelApp listModelApp = this.modelBank.navEditCitynamePreviewList;
                SlidingListModelApp slidingListModelApp = this.modelBank.navSelectCitySlidingList;
                ArrayList arrayList = CityHistory.getInstance().getMatchingLastCities(string, DSIResponseContainer.getInstance().getLiCurrentLD().getCountryAbbreviation());
                boolean bl = DSIResponseContainer.getInstance().isLispIsFullMatch();
                LastDestinationSpellerUtil.refreshMatchCount(matchspellerModelApp);
                LastDestinationSpellerUtil.setPreviewList(listModelApp, arrayList, lIValuelist, l, LastCityListRow.getLastDestinationRowBuilder(), string, bl);
                LastDestinationSpellerUtil.set(slidingListModelApp, arrayList, lIValuelist, l, LastCityListRow.getLastDestinationRowBuilder(), bl);
                break;
            }
            case 3: {
                if (string.length() > 0) {
                    this.modelBank.navDestEditStreetAfterCityMatchspeller.setMatchCount((int)l, 1);
                    ListUtils.updateList(this.modelBank.navDestEditStreetAfterCityList, lIValuelist);
                } else {
                    this.modelBank.navDestEditStreetAfterCityMatchspeller.setMatchCount((int)l, 0);
                    this.modelBank.navDestEditStreetAfterCityList.clear();
                }
                ListUtils.initializeAddressPartSlidingList(this.modelBank.navSelectStreetSlidingList, lIValuelist, l);
                break;
            }
            case 4: {
                if (string.length() > 0) {
                    this.modelBank.crossMatchspeller.setMatchCount((int)l, 1);
                    ListUtils.updateList(this.modelBank.navEditCrossPreviewList, lIValuelist);
                } else {
                    this.modelBank.crossMatchspeller.setMatchCount((int)l, 0);
                    this.modelBank.navEditCrossPreviewList.clear();
                }
                ListUtils.initializeAddressPartSlidingList(this.modelBank.crossSlidingList, lIValuelist, l);
                break;
            }
            case 5: {
                this.modelBank.housenumberMatchspeller.setMatchCount(1, 0);
                this.modelBank.navEditHnPreviewList.clear();
                ListUtils.initializeAddressPartSlidingList(this.modelBank.navSelectHnSlidingList, lIValuelist, l);
                break;
            }
            case 16: {
                if (string.length() > 0) {
                    this.modelBank.navDestCityFollowUpPartsMatchspeller.setMatchCount((int)l, 1);
                    ListUtils.updateList(this.modelBank.navDestCityFollowUpPartsPreviewList, lIValuelist);
                } else {
                    this.modelBank.navDestCityFollowUpPartsMatchspeller.setMatchCount((int)l, 0);
                    this.modelBank.navDestCityFollowUpPartsPreviewList.clear();
                }
                ListUtils.initializeAddressPartSlidingList(this.modelBank.navDestCityFollowupCenterSlidingList, lIValuelist, l);
                break;
            }
            default: {
                logChannel.log(10000, 263054, (long)n2);
            }
        }
    }

    public void updateListChoiceModels() {
        logChannel.log(10000000, 263055);
        LIValuelist lIValuelist = DSIResponseContainer.getInstance().getLispValueList();
        long l = DSIResponseContainer.getInstance().getLispValueListCount();
        boolean bl = DSIResponseContainer.getInstance().isLispIsFullMatch() && DSIResponseContainer.getInstance().getLispValidCharacters().length() == 0;
        SpellerContext spellerContext = AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        int n = spellerContext == null ? 0 : spellerContext.getContextID();
        int n2 = DSIResponseContainer.getInstance().getLispCurrentSelectionCriterion();
        if (n2 == 0 && DSIResponseContainer.getInstance().isLispMultiCriteriaIsActive()) {
            n2 = DSIResponseContainer.getInstance().getLispMultiCriteriaCriterion1();
        }
        switch (n2) {
            case 2: 
            case 6: {
                if (n == 3) break;
                if (n == 2) {
                    this.modelBank.navDestSelStreetAmbCityCountChoice.setValue((int)l);
                    Util.updateChoice(this.modelBank.navDestSelStreetAmbCityAmbiguousChoice, bl, lIValuelist == null || lIValuelist.getList().length == 0 ? false : lIValuelist.getList()[0].toRefine);
                    break;
                }
                this.modelBank.navCityCountChoice.setValue((int)l);
                Util.updateChoice(this.modelBank.navEditCitynameChoice, bl, lIValuelist == null || lIValuelist.getList().length == 0 ? false : lIValuelist.getList()[0].toRefine);
                break;
            }
            case 3: {
                this.modelBank.navDestCityFollowupStreetCountChoice.setValue((int)l);
                Util.updateChoice(this.modelBank.navEditStreetnameChoice, bl, lIValuelist == null || lIValuelist.getList().length == 0 ? false : lIValuelist.getList()[0].toRefine);
                break;
            }
            case 4: {
                this.modelBank.navDestStreetFollowupJunctionCountChoice.setValue((int)l);
                Util.updateChoice(this.modelBank.navEditCrossChoice, bl, lIValuelist == null || lIValuelist.getList().length == 0 ? false : lIValuelist.getList()[0].toRefine);
                break;
            }
            case 5: {
                Util.updateChoice(this.modelBank.navEditHnChoice, true, false);
                break;
            }
            case 16: {
                this.modelBank.navDestCityFollowupCitypartsCountChoice.setValue((int)l);
                Util.updateChoice(this.modelBank.navDestCityFollowupEditCitypartsChoice, bl, lIValuelist == null || lIValuelist.getList().length == 0 ? false : lIValuelist.getList()[0].toRefine);
                break;
            }
            default: {
                logChannel.log(10000000, 263056);
            }
        }
    }

    public void lispUpdateSpellerResult() {
        AddressInputDynamicDataListener.logChannel.log(10000000, 263057);
        final String lispValidCharacters = DSIResponseContainer.getInstance().getLispValidCharacters();
        final String lispCurrentInput = DSIResponseContainer.getInstance().getLispCurrentInput();
        final boolean lispIsFullMatch = DSIResponseContainer.getInstance().isLispIsFullMatch();
        final boolean lispIsUndoAvailable = DSIResponseContainer.getInstance().isLispIsUndoAvailable();
        final SpellerContext activeSC = AddressInputManager.getInstance().getSpellerStack().getActiveSC();
        final int n = (activeSC == null) ? 0 : activeSC.getContextID();
        int lispCurrentSelectionCriterion = DSIResponseContainer.getInstance().getLispCurrentSelectionCriterion();
        if (DSIResponseContainer.getInstance().isLispMultiCriteriaIsActive()) {
            lispCurrentSelectionCriterion = 2;
        }
        switch (lispCurrentSelectionCriterion) {
            case 1: {
                break;
            }
            case 127: {
                break;
            }
            case 2: {
                if (n == 3) {
                    break;
                }
                if (n == 2) {
                    Util.updateSpeller(this.modelBank.navDestSelStreetAmbCityMatchspeller, lispValidCharacters, lispCurrentInput, null, lispIsFullMatch, lispIsUndoAvailable);
                    break;
                }
                if (n == 0) {
                    String formatCityTitle = null;
                    final ArrayList matchingLastCities = CityHistory.getInstance().getMatchingLastCities(lispCurrentInput, DSIResponseContainer.getInstance().getLiCurrentLD().getCountryAbbreviation());
                    if (matchingLastCities != null && matchingLastCities.size() > 0) {
                        formatCityTitle = LocationFormatter.formatCityTitle((Location)matchingLastCities.get(0));
                    }
                    Util.updateSpeller(this.modelBank.cityMatchspeller, lispValidCharacters, lispCurrentInput, formatCityTitle, lispIsFullMatch, lispIsUndoAvailable);
                    break;
                }
                break;
            }
            case 3: {
                Util.updateSpeller(this.modelBank.navDestEditStreetAfterCityMatchspeller, lispValidCharacters, lispCurrentInput, null, lispIsFullMatch, lispIsUndoAvailable);
                break;
            }
            case 4: {
                Util.updateSpeller(this.modelBank.crossMatchspeller, lispValidCharacters, lispCurrentInput, null, lispIsFullMatch, lispIsUndoAvailable);
                break;
            }
            case 5: {
                Util.updateHousenmuberSpeller(lispValidCharacters, lispCurrentInput, lispIsFullMatch, lispIsUndoAvailable);
                break;
            }
            case 16: {
                Util.updateSpeller(this.modelBank.navDestCityFollowUpPartsMatchspeller, lispValidCharacters, lispCurrentInput, null, lispIsFullMatch, lispIsUndoAvailable);
                break;
            }
            default: {
                AddressInputDynamicDataListener.logChannel.log(10000, 263058);
                break;
            }
        }
    }

    void updateAvailableCountries(LIValuelist lIValuelist) {
        int n = lIValuelist.getList().length;
        logChannel.log(10000000, 263059, (long)n);
        this.modelBank.countryList.clear();
        ListRow[] listRowArray = new ListRow[n];
        for (int i = 0; i < n; ++i) {
            listRowArray[i] = new CountryListRow(lIValuelist.getList()[i].getData(), i);
            this.modelBank.countryList.addRow(listRowArray[i].getCells());
        }
    }

    public void textChanged(int n, String string) {
    }

    public void commandPressed(int n, int n2) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
        logChannel.log(10000000, 263060, (long)n, (long)n2);
        if (n == 40036) {
            TextListCell textListCell = (TextListCell)this.modelBank.countryList.getCell(n2, 0);
            CommandList commandList = new CommandList(0);
            if (AddressInputScreenHelper.getInstance().isNavDestFormEditActive()) {
                commandList.add(new RGStopGuidanceCommand());
            }
            commandList.add(new LISPSetInputCommand(textListCell.getText(), true));
            commandList.add(AddressInputManager.getInstance().stopAddressInput());
            commandList.execute("AddressInputDynamicDataListener#itemSelected.COUNTRY_LIST");
            Navigation.fireModelEvent(n);
        } else {
            logChannel.log(100000, 263061, (long)n);
        }
    }
}

