/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.offroad;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.DateMetric;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.RGStartGuidanceRoute;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.command.storage.RmRouteAddCommand;
import de.audi.tghu.navi.app.command.storage.RmRouteDeleteAllCommand;
import de.audi.tghu.navi.app.command.storage.RmRouteDeleteCommand;
import de.audi.tghu.navi.app.command.storage.RmRouteGet;
import de.audi.tghu.navi.app.command.storage.RmRouteRenameCommand;
import de.audi.tghu.navi.app.util.MMIInternalData;
import de.audi.tghu.navi.app.util.ScreenUtil;
import de.audi.tghu.navi.app.util.Title;
import java.util.Date;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.NavRmRouteListData;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;
import org.dsi.ifc.navigation.RouteOptions;

public class OffroadWPListener
implements ButtonListener,
ListListener,
SpellerListener {
    private NaviModelBank modelBank = Navigation.getModelBank();
    private static LogChannel logChannel;
    private static DateMetric dateMetric;
    private Location currentWaypoint = null;
    private int currentWaypointIndex = -1;
    private int lastSelectedIndex;
    private int routelistCursorPosition;

    public OffroadWPListener() {
        logChannel = Navigation.getLogChannel();
        Navigation.getModelBank().navOffrWPRecordingChoice.setValue(0);
        logChannel.log(10000000, 263428);
    }

    private CommandList getStartGuidanceCommand() {
        CommandList commandList = new CommandList();
        RouteOptions routeOptions = new RouteOptions(8L, 0L);
        RouteDestination[] routeDestinationArray = RouteManager.getInstance().getCurrentRoute().getRoutelist();
        for (int i = 0; i < routeDestinationArray.length; ++i) {
            routeDestinationArray[i].setRouteOptions(routeOptions);
        }
        commandList.add(new RGStartGuidanceRoute(1, true));
        return commandList;
    }

    public void keyTyped(int n) {
        logChannel.log(10000000, 263429);
        CommandList commandList = null;
        RouteOptions routeOptions = null;
        String string;
        String string2;
        MMIInternalData mMIInternalData;
        switch (n) {
            case 40397:
                ScreenUtil.preScreenNavAddDestForm();
                commandList = new CommandList(0);
                Location location = null;
                if (location == null) {
                    location = Location.createAndReturnCountryLocation(DSIResponseContainer.getInstance().getSoPosPositionDescription().getCountry());
                }
                commandList.add(new LISetCurrentLDCommand(location));
                this.modelBank.navOffrWPRecordingChoice.setValue(1);
                break;
            case 40398:
                routeOptions = new RouteOptions();
                Location location2 = DSIResponseContainer.getInstance().getLiCurrentLD();
                RouteManager.getInstance().getCurrentRoute().addDestinationAtPosition(new RouteDestination(location2, routeOptions), RouteManager.getInstance().getCurrentRoute().getRoutelist().length);
                commandList = new CommandList();
                commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
                break;
            case 40415:
                Route route = RouteManager.getInstance().getCurrentRoute();
                if (!(route.getRoutelist().length <= 0)) {
                    commandList = new CommandList();
                    route.deleteAllStopovers();
                    route.deleteDestinationAtPosition(0);
                    commandList.add(new RmMakeRoutePersistentCommand(route));
                }
                break;
            case 40420: {
                this.modelBank.navOffrWPRenameTourSpeller.setText(RouteManager.getInstance().getCurrentRoute().getRoutename());
                break;
            }
            case 40424: {
                commandList = this.getStartGuidanceCommand();
                break;
            }
            case 40425: {
                this.modelBank.navOffrWPRecordingChoice.setValue(0);
                break;
            }
            case 40423:
                this.modelBank.navOffrWPRecordingChoice.setValue(1);
                route = OffroadWPListener.getEmptyOffroadTour();
                this.modelBank.navOffrWPTournameLabel.setText(route.getRoutename());
                commandList = new CommandList();
                commandList.add(new RmMakeRoutePersistentCommand(route));
                break;
            case 40426: {
                commandList = new CommandList();
                commandList.add(new RGStopGuidanceCommand());
                break;
            }
            case 40428: {
                this.modelBank.navOffrWPStoreSpeller.setText(RouteManager.getInstance().getCurrentRoute().getRoutename());
                break;
            }
            case 40421: {
                commandList = new CommandList();
                string = this.modelBank.navOffrWPRenameTourSpeller.getText();
                RouteManager.getInstance().getCurrentRoute().routename = string;
                commandList.add(new RmRouteRenameCommand(0, RouteManager.getInstance().getCurrentRoute().getRouteID(), string));
                commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
                break;
            }
            case 40427: {
                commandList = new CommandList();
                string = this.modelBank.navOffrWPStoreSpeller.getText();
                RouteManager.getInstance().getCurrentRoute().routename = string;
                commandList.add(new RmRouteAddCommand(0, RouteManager.getInstance().getCurrentRoute(), string));
                commandList.add(new Command(){

                    public void execute() {
                        RouteManager.getInstance().getCurrentRoute().routeID = DSIResponseContainer.getInstance().getAddedRouteId();
                        this.getCommandList().commandFinished();
                    }
                });
                commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
                break;
            }
            case 40399: {
                RouteManager.getInstance().getCurrentRoute().setIndexOfCurrentDestination(this.currentWaypointIndex);
                commandList = this.getStartGuidanceCommand();
                commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
                break;
            }
            case 40400: {
                RouteManager.getInstance().getCurrentRoute().deleteDestinationAtPosition(this.currentWaypointIndex);
                commandList = new CommandList();
                commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
                break;
            }
            case 40401: {
                break;
            }
            case 40402: {
                ScreenUtil.preScreenNavRPStageForm();
                commandList = new CommandList();
                commandList.add(new LISetCurrentLDCommand(this.currentWaypoint));
                break;
            }
            case 40407: {
                ScreenUtil.preScreenNavRouteplanDestPos();
                break;
            }
            case 40409: {
                if (this.modelBank.navOffrWPCurrentWaypointIsLastChoice.getValue() == 1) {
                    this.selectWaypointByIndex(0);
                    break;
                }
                this.selectWaypointByIndex(this.currentWaypointIndex + 1);
                break;
            }
            case 40410: {
                mMIInternalData = new MMIInternalData(this.currentWaypoint);
                string2 = mMIInternalData.getValue("Title");
                if (string2 == null) {
                    string2 = "";
                }
                this.modelBank.navOffrWPCurrentWaypointRenameSpeller.setText(string2);
                break;
            }
            case 40411: {
                string2 = this.modelBank.navOffrWPCurrentWaypointRenameSpeller.getText();
                if (!(string2 == null || string2.length() <= 0)) {
                    mMIInternalData = new MMIInternalData(this.currentWaypoint);
                    mMIInternalData.setValue("Title", string2);
                    mMIInternalData.setInLocation(this.currentWaypoint);
                    this.updateCurrentWaypointInformation();
                    commandList = new CommandList();
                    commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
                }
                break;
            }
            default: {
                logChannel.log(10000, 263430);
            }
        }
        if (commandList != null) {
            commandList.execute("OffroadWPListener.keyTyped");
        }
        Navigation.fireModelEvent(n);
        logChannel.log(10000000, 263431);
    }

    public static Route getEmptyOffroadTour() {
        String string = OffroadWPListener.getNextTourName();
        return new Route(new RouteDestination[0], string);
    }

    public void keyPressed(int n) {
        logChannel.log(10000000, 263432);
    }

    public void keyReleased(int n) {
        logChannel.log(10000000, 263433);
    }

    public void itemFocused(int n, int n2, int n3) {
        if (n2 == this.lastSelectedIndex) {
            return;
        }
        if (n2 > -1 && n == 40408) {
            int n4 = this.cursorPosToIndex(n, n2);
            RouteManager.getInstance().getCurrentRoute().moveDestination(this.routelistCursorPosition, n4);
            this.routelistCursorPosition = n4;
            this.fillRouteLists();
        }
        this.lastSelectedIndex = n2;
        logChannel.log(10000000, 263434);
    }

    private int cursorPosToIndex(int n, int n2) {
        int n3 = RouteManager.getInstance().getCurrentRoute().getRoutelist().length;
        return n3 - 1 - n2;
    }

    public void itemReleased(int n, int n2, int n3) {
        logChannel.log(10000000, 263435);
    }

    public void itemSelected(int n, int n2, int n3) {
        logChannel.log(10000000, 263436);
        CommandList commandList = null;
        ListModelApp listModelApp = (ListModelApp)((Object)Navigation.getModelBank().getModel(n));
        switch (n) {
            case 40413: {
                String selectedName = ((TextListCell)listModelApp.getCell(n2, 0)).getText();
                long selectedId = ((LongListCell)listModelApp.getCell(n2, 1)).getValue();
                commandList = new CommandList();
                commandList.add(new RmRouteDeleteCommand(0, selectedId));
                Navigation.getModelBank().navOffrWPDeletedNameLabel.setText(selectedName);
                break;
            }
            case 40416:
                final String selectedName = ((TextListCell)listModelApp.getCell(n2, 0)).getText();
                final long selectedId = ((LongListCell)listModelApp.getCell(n2, 1)).getValue();
                commandList = new CommandList();
                commandList.add(new RmRouteGet(0, selectedId));
                commandList.add(new Command("OffroadWPListenen.itemSelected.NAV_OFFR_W_P_LOAD_LIST"){

                    public void execute() {
                        RouteManager.getInstance().initializeRoute(1, DSIResponseContainer.getInstance().getRmRouteGet());
                        RouteManager.getInstance().getCurrentRoute().routeID = selectedId;
                        RouteManager.getInstance().getCurrentRoute().routename = selectedName;
                        CommandList commandList = new CommandList();
                        commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
                        this.getCommandList().commandFinishedWithPostSequence(commandList);
                    }
                });
                break;
            case 40431: {
                break;
            }
            case 40430: {
                int n4 = Integer.parseInt(((TextListCell)listModelApp.getCell(n2, 0)).getText()) - 1;
                this.selectWaypointByIndex(n4);
                break;
            }
            case 40408: {
                break;
            }
            default: {
                logChannel.log(10000, 263437);
            }
        }
        if (commandList != null) {
            commandList.execute("OffroadWPListener.itemSelected");
        }
        Navigation.fireModelEvent(n);
        logChannel.log(10000000, 263438);
    }

    private void selectWaypointByIndex(int n) {
        this.currentWaypointIndex = n;
        this.currentWaypoint = RouteManager.getInstance().getCurrentRoute().getDestinationAtPosition(n).getRouteLocation();
        if (this.currentWaypointIndex + 1 == RouteManager.getInstance().getCurrentRoute().getRoutelist().length) {
            this.modelBank.navOffrWPCurrentWaypointIsLastChoice.setValue(1);
        } else {
            this.modelBank.navOffrWPCurrentWaypointIsLastChoice.setValue(0);
        }
        this.updateCurrentWaypointInformation();
    }

    private void updateCurrentWaypointInformation() {
        this.modelBank.navOffrWPCurrentWaypointGeoLatLabel.setText("" + this.currentWaypoint.getLatitude());
        this.modelBank.navOffrWPCurrentWaypointGeoLongLabel.setText("" + this.currentWaypoint.getLongitude());
        this.modelBank.navOffrWPCurrentWaypointGeoHeightLabel.setText("ToDo");
        String string = this.currentWaypointIndex + 1 + "/" + RouteManager.getInstance().getCurrentRoute().getRoutelist().length + " WP " + (this.currentWaypointIndex + 1) + ":" + new Title(this.currentWaypoint, false).getDefaultTitle();
        this.modelBank.navOffrWPCurrentWaypointSubtitleLabel.setText(string);
    }

    public void fillRouteLists() {
        Route route = RouteManager.getInstance().getRoute(1);
        if (route == null) {
            return;
        }
        this.modelBank.navOffrWPWaypointAlreadyReachedList.beginTransaction();
        this.modelBank.navOffrWPWaypointList.beginTransaction();
        this.modelBank.navOffrWPCurrentWaypointMoveList.beginTransaction();
        this.modelBank.navOffrWPWaypointAlreadyReachedList.clear();
        this.modelBank.navOffrWPWaypointList.clear();
        this.modelBank.navOffrWPCurrentWaypointMoveList.clear();
        if (route.getRoutename().startsWith("Tour ")) {
            this.modelBank.navOffrWPTournameLabel.setText(route.getRoutename().substring("Tour ".length()));
        } else {
            this.modelBank.navOffrWPTournameLabel.setText(route.getRoutename());
        }
        RouteDestination[] routeDestinationArray = route.getRoutelist();
        if (routeDestinationArray != null) {
            int n2 = (int)route.getIndexOfCurrentDestination();
            this.modelBank.navOffrWPNrOfWaypointsChoice.setValue(routeDestinationArray.length);
            if (n2 > routeDestinationArray.length) {
                n2 = 0;
            }
            ListCell[] listCellArray = null;
            String string = null;
            int n;
            for (n = n2; n > 0; --n) {
                string = new Title(routeDestinationArray[n - 1].getRouteLocation(), false).getDefaultTitle();
                listCellArray = new ListCell[]{new TextListCell("" + n), new TextListCell(string), new ObjectListCell(routeDestinationArray[n - 1].getRouteLocation())};
                this.modelBank.navOffrWPWaypointAlreadyReachedList.addRow(listCellArray);
                this.modelBank.navOffrWPCurrentWaypointMoveList.addRow(listCellArray);
            }
            for (n = routeDestinationArray.length; n > n2; --n) {
                string = new Title(routeDestinationArray[n - 1].getRouteLocation(), false).getDefaultTitle();
                listCellArray = new ListCell[]{new TextListCell("" + n), new TextListCell(string), new ObjectListCell(routeDestinationArray[n - 1].getRouteLocation())};
                this.modelBank.navOffrWPWaypointList.addRow(listCellArray);
                this.modelBank.navOffrWPCurrentWaypointMoveList.addRow(listCellArray);
            }
        } else {
            this.modelBank.navOffrWPNrOfWaypointsChoice.setValue(0);
        }
        this.modelBank.navOffrWPWaypointAlreadyReachedList.endTransaction();
        this.modelBank.navOffrWPWaypointList.endTransaction();
        this.modelBank.navOffrWPCurrentWaypointMoveList.endTransaction();
    }

    public void textChanged(int n, String string) {
        logChannel.log(10000000, 263439);
    }

    public void commandPressed(int n, int n2) {
        logChannel.log(10000000, 263440);
    }

    public void updateRmRouteList(NavRmRouteListData[] navRmRouteListDataArray) {
        if (navRmRouteListDataArray != null) {
            this.modelBank.navOffrWPDeleteList.setStatus(0);
            this.modelBank.navOffrWPLoadList.setStatus(0);
            this.modelBank.navOffrWPDeleteList.beginTransaction();
            this.modelBank.navOffrWPLoadList.beginTransaction();
            this.modelBank.navOffrWPDeleteList.clear();
            this.modelBank.navOffrWPLoadList.clear();
            ListCell[] listCellArray;
            for (int i = 0; i < navRmRouteListDataArray.length; ++i) {
                listCellArray = new ListCell[]{new TextListCell(navRmRouteListDataArray[i].getName()), new LongListCell(navRmRouteListDataArray[i].getRouteId())};
                this.modelBank.navOffrWPDeleteList.addRow(listCellArray);
                this.modelBank.navOffrWPLoadList.addRow(listCellArray);
            }
            this.modelBank.navOffrWPDeleteList.endTransaction();
            this.modelBank.navOffrWPLoadList.endTransaction();
            this.modelBank.navOffrWPNrOfStoredToursChoice.setValue(navRmRouteListDataArray.length);
            this.modelBank.navOffrWPDeleteList.setStatus(1);
            this.modelBank.navOffrWPLoadList.setStatus(1);
        }
    }

    public static String getNextTourName() {
        return "Tour " + (Navigation.getModelBank().navOffrWPNrOfStoredToursChoice.getValue() + 1) + ": " + dateMetric.format();
    }

    public void deleteWaypointRoutes() {
        CommandList commandList = new CommandList();
        commandList.add(new RmRouteDeleteAllCommand(0));
        commandList.execute("OffroadWPListener.deleteWaypointRoutes");
    }

    public void resetMemory() {
        this.deleteWaypointRoutes();
    }

    static {
        dateMetric = new DateMetric(new Date(), 0);
    }
}

