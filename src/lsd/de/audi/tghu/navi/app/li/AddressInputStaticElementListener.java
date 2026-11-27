/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.MetricsListener;
import de.audi.atip.hmi.model.SlidingListModelListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.GeoMetric;
import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CheckMapFreezeStatusCommand;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.FillListByCompleteSpellerResultCommand;
import de.audi.tghu.navi.app.command.FocusCountryCommand;
import de.audi.tghu.navi.app.command.LIGetLocationDescriptionTransformCommand;
import de.audi.tghu.navi.app.command.LISPCancelSpellerCommand;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.LIStartSpellerCommand;
import de.audi.tghu.navi.app.command.RefreshMultiCriterionSpellerCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.AddressInputScreenHelper;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import de.audi.tghu.navi.app.li.sc.SpellerContextManager;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.slidinglist.StreetFirstListRow;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.ListRowBuilder;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.navigation.LIValuelistelement;
import org.dsi.ifc.navigation.Location;

public final class AddressInputStaticElementListener
implements ButtonListener,
SlidingListModelListener,
MetricsListener {
    private static final int MAX_SEL_CITY_COUNT = 4;
    private NaviModelBank modelBank = Navigation.getModelBank();
    private LogChannel logChannel = Navigation.getLogChannel();
    private CountryListRowBuilder countryListRowBuilder = new CountryListRowBuilder();

    public AddressInputStaticElementListener() {
        this.logChannel.log(10000000, 263034);
    }

    public void keyTyped(int n) {
        this.logChannel.log(10000000, 263035, (long)n);
        CommandList commandList;
        GeoMetric geoMetric;
        Location location;
        AddressInputHandler addressInputHandler = null;
        switch (n) {
            case 40004: 
            case 40034: 
            case 40053: 
            case 40544: {
                FunctionCounter.getInstance().incCounter(0);
                addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                commandList = new CommandList(0);
                commandList.add(AddressInputManager.getInstance().startAddressInput(addressInputHandler, SpellerContextManager.getSpellerContext(0)));
                commandList.add(new LISPCancelSpellerCommand());
                commandList.add(new FillListByCompleteSpellerResultCommand(this.modelBank.countryList, this.countryListRowBuilder, 1, true, true, true));
                commandList.add(new FocusCountryCommand(this.modelBank.countryList, DSIResponseContainer.getInstance().getLiCurrentLD()));
                commandList.execute("AddressInputStaticElementListener#keyTyped." + n);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40003: 
            case 40023: 
            case 40052: 
            case 40542: {
                FunctionCounter.getInstance().incCounter(1);
                addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                Util.resetMatchspeller(this.modelBank.cityMatchspeller, this.modelBank.navEditCitynamePreviewList);
                this.startMultiSpeller(2, 6, this.modelBank.navEditCitySubtitleChoice, true, true, true, addressInputHandler, 0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40014: 
            case 40066: 
            case 40550: 
            case 40572: {
                this.updateStreetSelCityList();
                Navigation.fireModelEvent(n);
                break;
            }
            case 40010: 
            case 40044: 
            case 40061: 
            case 40547: {
                FunctionCounter.getInstance().incCounter(5);
                location = DSIResponseContainer.getInstance().getLiCurrentLD();
                this.modelBank.navStreetFollowupValidDestinationChoice.setValue(location.isNavigable() ? 1 : 0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40006: 
            case 40039: 
            case 40055: 
            case 40545: {
                FunctionCounter.getInstance().incCounter(4);
                location = DSIResponseContainer.getInstance().getLiCurrentLD();
                this.modelBank.navStreetFollowupValidDestinationChoice.setValue(location.isNavigable() ? 1 : 0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40042: {
                location = DSIResponseContainer.getInstance().getLiCurrentLD();
                this.modelBank.navStreetFollowupValidDestinationChoice.setValue(location.isNavigable() ? 1 : 0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40077: {
                FunctionCounter.getInstance().incCounter(2);
                addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                Util.resetMatchspeller(this.modelBank.navDestEditStreetAfterCityMatchspeller, this.modelBank.navDestEditStreetAfterCityList);
                this.startSpeller(3, false, false, true, addressInputHandler, 0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40248: {
                FunctionCounter.getInstance().incCounter(6);
                addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                Util.resetMatchspeller(this.modelBank.navDestEditStreetAfterCityMatchspeller, this.modelBank.navDestEditStreetAfterCityList);
                this.startSpeller(3, true, true, true, addressInputHandler, 1);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40563: {
                FunctionCounter.getInstance().incCounter(5);
                addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                Util.resetMatchspeller(this.modelBank.housenumberMatchspeller, null);
                this.startSpeller(5, false, false, false, addressInputHandler, 0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40561: {
                FunctionCounter.getInstance().incCounter(4);
                addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                Util.resetMatchspeller(this.modelBank.crossMatchspeller, this.modelBank.navEditCrossPreviewList);
                this.startSpeller(4, false, false, false, addressInputHandler, 0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40073: {
                FunctionCounter.getInstance().incCounter(8);
                commandList = new CommandList(0);
                commandList.add(new LISPCancelSpellerCommand());
                commandList.add(AddressInputManager.getInstance().stopAddressInput());
                commandList.execute("AddressInputStaticElementListener.keyTyped.NAV_CITY_FOLLOWUP_CENTER_BUTTON");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40579: {
                this.modelBank.navDestSelAmbZipSubtitleZipcodeLabel.setText(DSIResponseContainer.getInstance().getLiCurrentLD().getZipCode());
                addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                this.startSpeller(2, false, false, true, addressInputHandler, 3);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40578: {
                addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                Util.resetMatchspeller(this.modelBank.navDestCityFollowUpPartsMatchspeller, this.modelBank.navDestCityFollowUpPartsPreviewList);
                this.startSpeller(16, false, false, true, addressInputHandler, 0);
                Navigation.fireModelEvent(n);
                break;
            }
            case 40560: {
                commandList = new CommandList(0);
                commandList.add(new Command("StreetFollowupCenterCommand"){

                    public void execute() {
                        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
                        ((AddressInputStaticElementListener)AddressInputStaticElementListener.this).modelBank.navStreetFollowupValidDestinationChoice.setValue(location.isNavigable() ? 1 : 0);
                        CommandList commandList = null;
                        if (location.isNavigable()) {
                            Command.logChannel.log(10000000, "StreetFollowupCenterCommand#execute() - accept valid destination!");
                            commandList = new CommandList(0);
                            commandList.add(new LISPCancelSpellerCommand());
                            commandList.add(AddressInputManager.getInstance().stopAddressInput());
                        } else {
                            boolean bl = DSIResponseContainer.getInstance().isLiIsRefinementRequired();
                            AddressInputScreenHelper.getInstance().setRefineByCity(!bl);
                            AddressInputHandler addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                            if (bl) {
                                Command.logChannel.log(10000000, "StreetFollowupCenterCommand#execute() - location not valid, start refinement speller!");
                                ((AddressInputStaticElementListener)AddressInputStaticElementListener.this).modelBank.navSelectAmbStreetLabel.setText(LocationFormatter.formatStreet(location));
                                AddressInputStaticElementListener.this.startSpeller(127, false, false, false, addressInputHandler, 2);
                            } else {
                                Command.logChannel.log(10000000, "StreetFollowupCenterCommand#execute() - location not valid, start city speller!");
                                Util.resetMatchspeller(((AddressInputStaticElementListener)AddressInputStaticElementListener.this).modelBank.navDestSelStreetAmbCityMatchspeller, ((AddressInputStaticElementListener)AddressInputStaticElementListener.this).modelBank.navDestSelStreetAmbCityPreviewList);
                                AddressInputStaticElementListener.this.startMultiSpeller(2, 6, ((AddressInputStaticElementListener)AddressInputStaticElementListener.this).modelBank.navEditCitySubtitleChoice, false, false, false, addressInputHandler, 2);
                            }
                        }
                        this.getCommandList().commandFinishedWithPostSequence(commandList);
                    }
                });
                commandList.execute("AddressInputStaticElementListener.keyTyped.NAV_STREET_FOLLOWUP_CENTER_BUTTON");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40059: 
            case 40106: {
                geoMetric = (GeoMetric)this.modelBank.navDestEditGeoposMetrics.getMetric();
                geoMetric.setGeoValues(Util.getVehiclePosition().getLatitude(), Util.getVehiclePosition().getLongitude());
                Navigation.fireModelEvent(n);
                break;
            }
            case 40094:
                geoMetric = (GeoMetric)this.modelBank.navDestEditGeoposMetrics.getMetric();
                GeoMetric geoMetric2 = new GeoMetric(this.modelBank.navDestFormGeoposTextfield.getText1());
                geoMetric.setGeoValues(geoMetric2.getGeoValues());
                Navigation.fireModelEvent(n);
                break;
            case 40060:
                geoMetric = (GeoMetric)this.modelBank.navDestEditGeoposMetrics.getMetric();
                GeoMetric geoMetric3 = new GeoMetric(this.modelBank.navAddDestFormGeoposTextfield.getText1());
                geoMetric.setGeoValues(geoMetric3.getGeoValues());
                Navigation.fireModelEvent(n);
                break;
            case 40009:
                geoMetric = (GeoMetric)this.modelBank.navDestEditGeoposMetrics.getMetric();
                GeoMetric geoMetric4 = new GeoMetric(this.modelBank.adrEditNavDestFormGeoposTextfield.getText1());
                geoMetric.setGeoValues(geoMetric4.getGeoValues());
                Navigation.fireModelEvent(n);
                break;
            case 40075: {
                location = DSIResponseContainer.getInstance().getLiCurrentLD();
                MapInterface.GetInstance().crosshairEnterInMap(location);
                commandList = new CommandList(0);
                commandList.add(new CheckMapFreezeStatusCommand());
                commandList.execute("AddressInputStaticElementListener#keyTyped." + n);
                Navigation.fireModelEvent(n);
                break;
            }
            default: {
                this.logChannel.log(10000, 263036, (long)n);
            }
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void itemFocused(int n, ListRow listRow, int n2, int n3) {
    }

    public void itemSelected(int n, ListRow listRow, int n2) {
        this.logChannel.log(10000000, 263037, (Object)listRow, (long)n);
        switch (n) {
            case 40247: {
                FunctionCounter.getInstance().incCounter(2);
                AddressInputHandler addressInputHandler = RouteManager.getInstance().createAddressInputHandler(false);
                SpellerContext spellerContext = SpellerContextManager.getSpellerContext(0);
                Util.resetMatchspeller(this.modelBank.navDestEditStreetAfterCityMatchspeller, this.modelBank.navDestEditStreetAfterCityList);
                CommandList commandList = new CommandList(0);
                commandList.add(AddressInputManager.getInstance().startAddressInput(addressInputHandler, spellerContext));
                commandList.add(new LISetCurrentLDCommand(((StreetFirstListRow)listRow).getLocation()));
                commandList.add(new LIStartSpellerCommand(3, false, false, true));
                commandList.execute("AddressInputStaticElementListener#itemSelected.NAV_EDIT_STREET_SEL_CITY_SLIDING_LIST");
                Navigation.fireModelEvent(n);
                break;
            }
            default: {
                this.logChannel.log(10000, 263038);
            }
        }
    }

    public void requestRowsAfter(int n, ListRow listRow, int n2) {
    }

    public void requestRowsBefore(int n, ListRow listRow, int n2) {
    }

    public void rebuildListFromStart(int n) {
    }

    public void rebuildListFromEnd(int n) {
    }

    public void fastScrolling(int n, byte by, ListRow listRow) {
    }

    public void scrollingActive(int n, boolean bl) {
    }

    private void startSpeller(int n, boolean bl, boolean bl2, boolean bl3, AddressInputHandler addressInputHandler, int n2) {
        this.logChannel.log(10000000, 263039);
        CommandList commandList = new CommandList(0);
        commandList.add(AddressInputManager.getInstance().startAddressInput(addressInputHandler, SpellerContextManager.getSpellerContext(n2)));
        commandList.add(new LISPCancelSpellerCommand());
        commandList.add(new LIStartSpellerCommand(n, bl, bl2, bl3));
        commandList.execute("AddressInputStaticElementListener#startSpeller");
    }

    private void startMultiSpeller(int n, int n2, ChoiceModelApp choiceModelApp, boolean bl, boolean bl2, boolean bl3, AddressInputHandler addressInputHandler, int n3) {
        this.logChannel.log(10000000, 263039);
        CommandList commandList = new CommandList(0);
        commandList.add(AddressInputManager.getInstance().startAddressInput(addressInputHandler, SpellerContextManager.getSpellerContext(n3)));
        commandList.add(new LISPCancelSpellerCommand());
        if (DSIResponseContainer.getInstance().selectionCriterionAvailable(n) && DSIResponseContainer.getInstance().selectionCriterionAvailable(n2)) {
            commandList.add(new LIStartSpellerCommand(n, n2, bl, bl2, bl3));
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(n)) {
            commandList.add(new LIStartSpellerCommand(n, bl, bl2, bl3));
        } else if (DSIResponseContainer.getInstance().selectionCriterionAvailable(n2)) {
            commandList.add(new LIStartSpellerCommand(n2, bl, bl2, bl3));
        }
        commandList.add(new RefreshMultiCriterionSpellerCommand(n, n2, choiceModelApp));
        commandList.execute("AddressInputStaticElementListener#startMultiSpeller");
    }

    private void updateStreetSelCityList() {
        Navigation.getLogChannel().log(10000000, 263040);
        SlidingListModelApp slidingListModelApp = this.modelBank.navEditStreetSelCitySlidingList;
        slidingListModelApp.clear();
        ArrayList arrayList2 = new ArrayList();
        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
        String string = null;
        if (DSIResponseContainer.getInstance().isLiIsStreetNameInCityAvailable()) {
            string = LocationFormatter.formatCityZipTextfield(location);
        }
        if (!Util.isEmpty(string)) {
            arrayList2.add(new StreetFirstListRow(string, location, false));
        }
        ArrayList arrayList;
        if ((arrayList = CityHistory.getInstance().getAllMatchingLastCities(location.getCountryAbbreviation(), true)) != null) {
            int n = arrayList.size();
            for (int i = 0; i < n && arrayList2.size() < 4; ++i) {
                Location location2 = (Location)arrayList.get(i);
                String string2 = LocationFormatter.formatCityTitle(location2);
                if (!string2.equals(string)) {
                    arrayList2.add(new StreetFirstListRow(string2, location2, true));
                }
            }
        }
        slidingListModelApp.set((ListRow[])(Object)arrayList2.toArray(new StreetFirstListRow[arrayList2.size()]), true, true, arrayList2.size());
    }

    public void metricsUpdated(int n) {
        Navigation.getLogChannel().log(10000000, 263041, (long)n);
        GeoMetric geoMetric = (GeoMetric)this.modelBank.navDestEditGeoposMetrics.getMetric();
        Location location = new Location(geoMetric.getLongitude(), geoMetric.getLatitude());
        CommandList commandList = new CommandList(0);
        commandList.add(new LIGetLocationDescriptionTransformCommand(location));
        commandList.add(new LISetCurrentLDCommand(null){

            public void execute() {
                this.setLocation(DSIResponseContainer.getInstance().getTransformedLocation());
                super.execute();
            }
        });
        commandList.add(AddressInputManager.getInstance().acceptCurrentInput(RouteManager.getInstance().createAddressInputHandler(false)));
        commandList.execute("AddressInputStaticElementListener#metricsUpdated");
        Navigation.fireModelEvent(n);
    }

    private static final class CountryListRowBuilder
    implements ListRowBuilder {
        private CountryListRowBuilder() {
        }

        public ListCell[] buildListRow(LIValuelistelement lIValuelistelement, int n) {
            ListCell[] listCellArray = new ListCell[2];
            listCellArray[0] = new TextListCell(lIValuelistelement.getData());
            listCellArray[1] = new TextListCell(lIValuelistelement.getCountryAbbreviation());
            return listCellArray;
        }
    }
}

