/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.HMIListenerManager;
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
import de.audi.tghu.navi.app.command.WaitForRGActiveCommand;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.LocationFormatter;
import de.audi.tghu.navi.app.util.RPStageTitle;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.ScreenUtil;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public final class AddressInputRouteListener
implements ButtonListener,
ListListener {
    private LogChannel logChannel;
    private NaviModelBank modelBank;
    private int routelistCursorPosition = 0;
    private int lastSelectedIndex;
    private RouteDestination[] routeDestinationOrderBackup;
    private int focusedRouteplanIndex = -1;
    private int focusedReachedIndex = -1;
    private boolean addStopoverAfterDelete = false;
    private ModelGroup routeListsGroup = new ModelGroup();

    AddressInputRouteListener() {
        this.logChannel = Navigation.getLogChannel();
        this.modelBank = Navigation.getModelBank();
        this.logChannel.log(10000000, 262251);
    }

    public synchronized void fillCurrentRouteLists() {
        this.fillCurrentRouteLists(false);
    }

    private synchronized void fillCurrentRouteLists(boolean bl) {
        this.routeListsGroup.add(this.modelBank.navRouteplanDestFormList);
        this.routeListsGroup.add(this.modelBank.navRouteplanDestReachedList);
        this.routeListsGroup.add(this.modelBank.navRouteplanDestPosList);
        this.routeListsGroup.add(this.modelBank.navRPStageMoveDestList);
        this.routeListsGroup.add(this.modelBank.navRouteplanDestDeleteList);
        this.routeListsGroup.add(this.modelBank.navRouteplanStopoverToReachCountChoice);
        this.routeListsGroup.add(this.modelBank.navRouteplanDestFormCursorPosChoice);
        if (bl) {
            this.modelBank.navRouteplanDestFormList.setSelected(-1);
            this.modelBank.navRouteplanDestReachedList.setSelected(-1);
            this.modelBank.navRouteplanDestPosList.setSelected(-1);
            this.modelBank.navRPStageMoveDestList.setSelected(-1);
            this.modelBank.navRouteplanDestDeleteList.setSelected(-1);
        }
        Route route = RouteManager.getInstance().getRoute(0);
        int n = RouteManager.getInstance().getRouteLength(0);
        int n2 = (int)route.getIndexOfCurrentDestination();
        if (n2 < 0) {
            n2 = 0;
        }
        int n3 = n - n2;
        this.modelBank.navRouteplanStopoverToReachCountChoice.setValue(n3);
        RouteUtil.fillRouteListModel(this.modelBank.navRouteplanDestFormList, false, true);
        RouteUtil.fillRouteListModel(this.modelBank.navRouteplanDestReachedList, true, false);
        RouteUtil.fillRouteListModel(this.modelBank.navRouteplanDestPosList, false, true);
        RouteUtil.fillRouteListModel(this.modelBank.navRPStageMoveDestList, false, true);
        RouteUtil.fillRouteListModel(this.modelBank.navRouteplanDestDeleteList, true, true);
        this.modelBank.navRouteplanDestFormCursorPosChoice.forceUpdate(true);
        int n4 = this.modelBank.navRouteplanDestFormCursorPosChoice.getValue();
        this.modelBank.navRouteplanDestFormCursorPosChoice.setValue(n4);
        this.modelBank.navRouteplanDestFormCursorPosChoice.forceUpdate(false);
        this.routeListsGroup.flush();
        this.routeListsGroup.remove(this.modelBank.navRouteplanDestFormList);
        this.routeListsGroup.remove(this.modelBank.navRouteplanDestReachedList);
        this.routeListsGroup.remove(this.modelBank.navRouteplanDestPosList);
        this.routeListsGroup.remove(this.modelBank.navRPStageMoveDestList);
        this.routeListsGroup.remove(this.modelBank.navRouteplanDestDeleteList);
        this.routeListsGroup.remove(this.modelBank.navRouteplanStopoverToReachCountChoice);
        this.routeListsGroup.remove(this.modelBank.navRouteplanDestFormCursorPosChoice);
    }

    private CommandList routeChangedAtPosition(int n) {
        if (n != -1 && (long)n < RouteManager.getInstance().getCurrentRoute().getIndexOfCurrentDestination()) {
            RouteManager.getInstance().getCurrentRoute().setIndexOfCurrentDestination(RouteManager.getInstance().getCurrentRoute().getIndexOfCurrentDestination() + 1L);
        }
        CommandList commandList = new CommandList();
        commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
        return commandList;
    }

    public CommandList addAndPositionDestination(Location location) {
        CommandList commandList = new CommandList();
        boolean bl = RouteManager.getInstance().hasCurrentRouteMaxSize();
        this.modelBank.navRouteplanAddToFullChoice.setValue(bl ? 1 : 0);
        this.addStopoverAfterDelete = false;
        if (!bl) {
            Route route = RouteManager.getInstance().getCurrentRoute();
            int n = (int)route.getIndexOfCurrentDestination();
            final int pos = n < 0 ? 0 : n;
            route.addDestinationAtPosition(new RouteDestination(location, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions()), pos);
            commandList.add(new RGStopGuidanceCommand());
            commandList.add(new RmMakeRoutePersistentCommand(route));
            commandList.add(new Command("AddressInputRouteListener.addAndPositionDestination"){

                public void execute() {
                    AddressInputRouteListener.this.routelistCursorPosition = pos;
                    ((AddressInputRouteListener)AddressInputRouteListener.this).modelBank.navRouteplanDestPosList.setSelected(AddressInputRouteListener.this.indexToCursorPos(pos));
                    ((AddressInputRouteListener)AddressInputRouteListener.this).modelBank.navRPStageMoveDestList.setSelected(AddressInputRouteListener.this.indexToCursorPos(pos));
                    ScreenUtil.preScreenNavRouteplanDestPos();
                    this.getCommandList().commandFinished();
                }
            });
        }
        return commandList;
    }

    public CommandList prepareAddStopoverCommandList() {
        Location location = DSIResponseContainer.getInstance().getLiCurrentLD();
        String string = location.getCountry();
        Location location2;
        if (Util.isEmpty(string)) {
            location2 = Util.getVehicleCountryLocation();
        } else {
            location2 = Location.createAndReturnCountryLocation(string);
        }
        CommandList commandList = new CommandList(0);
        commandList.add(new Command("AddressInputRouteListener#prepareAddStopoverCommandList"){

            public void execute() {
                ScreenUtil.preScreenNavAddDestForm();
                this.getCommandList().commandFinished();
            }
        });
        commandList.add(new LISetCurrentLDCommand(location2));
        return commandList;
    }

    public void keyTyped(int n) {
        this.logChannel.log(10000000, 262252, (long)n);
        CommandList commandList = null;
        Location location = null;
        switch (n) {
            case 40105:
                FunctionCounter.getInstance().incCounter(7);
                commandList = this.prepareAddStopoverCommandList();
                commandList.execute("AddressInputRouteListener#keyTyped.NAV_DEST_MAIN_FORM_ADD_DEST_BUTTON");
                Navigation.fireModelEvent(40105);
                break;
            case 40051:
                FunctionCounter.getInstance().incCounter(7);
                location = (Location)DSIResponseContainer.getInstance().getLiCurrentLD().clone();
                commandList = this.addAndPositionDestination(location);
                commandList.execute("AddressInputRouteListener#keyTyped.NAV_ADD_DEST_FORM_ADD_DEST_BUTTON");
                Navigation.fireModelEvent(40051);
                break;
            case 40483:
                FunctionCounter.getInstance().incCounter(7);
                boolean bl = RouteManager.getInstance().hasCurrentRouteMaxSize();
                this.modelBank.navRouteplanAddToFullChoice.setValue(bl ? 1 : 0);
                if (bl) {
                    this.addStopoverAfterDelete = true;
                } else {
                    this.addStopoverAfterDelete = false;
                    this.modelBank.navRouteplanAddToFullChoice.setValue(0);
                    commandList = this.prepareAddStopoverCommandList();
                    commandList.execute("AddressInputRouteListener#keyTyped.NAV_ROUTEPLAN_DEST_FORM_ADD_DEST_BUTTON");
                }
                Navigation.fireModelEvent(40483);
                break;
            case 40485:
                Navigation.fireModelEvent(40485);
                break;
            case 40490:
                this.modelBank.navRouteplanAddToFullChoice.setValue(0);
                Navigation.fireModelEvent(40490);
                break;
            case 40489: 

            case 40599:
                this.modelBank.navRouteplanAddToFullChoice.setValue(0);
                Navigation.fireModelEvent(40489);
                break;
            case 40481:
                commandList = new CommandList(0);
                commandList.add(new RGStopGuidanceCommand());
                commandList.add(RouteManager.getInstance().reduceRouteToFinalDestination());
                commandList.execute("AddressInputRouteListener#keyTyped.NAV_ROUTEPLAN_DEST_DELETE_ALL_DELETE_YES_BUTTON");
                Navigation.fireModelEvent(40481);
                break;
            case 40456:
                RouteManager.getInstance().setCurrentEditPos(this.routelistCursorPosition);
                location = RouteManager.getInstance().getCurrentRoute().getDestinationAtPosition(this.routelistCursorPosition).getRouteLocation();
                commandList = new CommandList(0);
                commandList.add(new Command("AddressInputRouteListener#keyTyped.NAV_R_P_STAGE_MAIN_CHANGE_DEST_BUTTON"){

                    public void execute() {
                        ScreenUtil.preScreenNavRPStageForm();
                        this.getCommandList().commandFinished();
                    }
                });
                commandList.add(new LISetCurrentLDCommand(location));
                commandList.execute("AddressInputRouteListener#keyTyped.NAV_R_P_STAGE_MAIN_CHANGE_DEST_BUTTON");
                Navigation.fireModelEvent(40456);
                break;
            case 40457:
                ScreenUtil.preScreenNavRPStageDelete();
                Navigation.fireModelEvent(40457);
                break;
            case 40461:
                ScreenUtil.preScreenNavRPStageMove();
                this.backupDestinationOrder();
                this.modelBank.navRPStageMoveDestList.setSelected(this.indexToCursorPos(this.routelistCursorPosition));
                this.fillCurrentRouteLists();
                commandList = new CommandList(0);
                commandList.add(new RGStopGuidanceCommand());
                commandList.execute("AddressInputRouteListener#keyTyped.NAV_R_P_STAGE_MAIN_MOVE_DEST_BUTTON");
                Navigation.fireModelEvent(40461);
                break;
            case 40462:
                RouteManager.getInstance().getCurrentRoute().setIndexOfCurrentDestination(this.routelistCursorPosition);
                commandList = new CommandList(0);
                commandList.add(new RGStopGuidanceCommand());
                commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute()));
                commandList.add(new RGStartGuidanceRoute(0, false));
                commandList.add(new WaitForRGActiveCommand());
                commandList.execute("AddressInputRouteListener#keyTyped.NAV_R_P_STAGE_MAIN_REPEAT_DEST_BUTTON");
                Navigation.fireModelEvent(40462);
                break;
            case 40452:
                commandList = new CommandList(0);
                commandList.add(new RGStopGuidanceCommand());
                if (this.modelBank.navRouteplanDestFormList.getLength() == 1) {
                    commandList.add(new RmMakeRoutePersistentCommand(new Route()));
                    commandList.add(new LISetCurrentLDCommand(Util.getVehicleCountryLocation()));
                } else {
                    Route route = RouteManager.getInstance().getCurrentRoute();
                    route.deleteDestinationAtPosition(this.routelistCursorPosition);
                    if (RouteUtil.getRouteLength(route) < 2) {
                        commandList.add(RouteManager.getInstance().reduceRouteToFinalDestination());
                    } else {
                        commandList.add(new RmMakeRoutePersistentCommand(route));
                    }
                }
                commandList.execute("AddressInputRouteListener#keyTyped.NAV_R_P_STAGE_DELETE_Y_E_S_BUTTON");
                Navigation.fireModelEvent(40452);
                break;
            default:
                this.logChannel.log(100000, 262253, (long)n);
        }
    }

    private void backupDestinationOrder() {
        RouteDestination[] routeDestinationArray = RouteManager.getInstance().getCurrentRoute().getRoutelist();
        this.routeDestinationOrderBackup = new RouteDestination[routeDestinationArray.length];
        for (int i = 0; i < routeDestinationArray.length; ++i) {
            this.routeDestinationOrderBackup[i] = routeDestinationArray[i];
        }
    }

    public void leaveNavRpStageMoveWithHKReturn() {
        if (this.routeDestinationOrderBackup == null) {
            return;
        }
        RouteManager.getInstance().getCurrentRoute().routelist = this.routeDestinationOrderBackup;
        this.routeDestinationOrderBackup = null;
        this.fillCurrentRouteLists();
    }

    public int getCurrentlyFocusedRouteposition() {
        int n;
        if (this.focusedRouteplanIndex != -1) {
            n = this.cursorPosToIndex(40482, this.focusedRouteplanIndex);
        } else if (this.focusedReachedIndex != -1) {
            n = this.cursorPosToIndex(40491, this.focusedReachedIndex);
        } else {
            Navigation.getLogChannel().log(10000000, 262254);
            n = -1;
        }
        return n;
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void itemSelected(int n, int n2, int n3) {
        this.logChannel.log(10000000, 262255, (long)n, (long)n2);
        CommandList commandList;
        Location location;
        switch (n) {
            case 40480:
                int n4 = this.cursorPosToIndex(40480, n2);
                Route route = RouteManager.getInstance().getRoute(0);
                int n5 = RouteUtil.getRouteLength(route);
                long l = route.getIndexOfCurrentDestination();
                this.modelBank.navRPStageSubtitleChoice.setValue(n4 < n5 - 1 ? 0 : 1);
                this.modelBank.navRPStageSubtitleLabel.setText(Integer.toString(n4 + 1));
                route.deleteDestinationAtPosition(n4);
                if ((long)n4 < l) {
                    this.logChannel.log(10000000, 262256, (long)n4);
                    route.setIndexOfCurrentDestination(l - 1L);
                }
                commandList = new CommandList();
                commandList.add(new RmMakeRoutePersistentCommand(route));
                if (this.addStopoverAfterDelete) {
                    this.addStopoverAfterDelete = false;
                    commandList.add(this.prepareAddStopoverCommandList());
                }
                commandList.execute("AddressInputRouteListener#itemSelected.NAV_ROUTEPLAN_DEST_DELETE_LIST");
                Navigation.fireModelEvent(40480);
                break;
            case 40482:
                int n6;
                this.routelistCursorPosition = this.cursorPosToIndex(n, n2);
                location = RouteManager.getInstance().getCurrentRoute().getDestinationAtPosition(this.routelistCursorPosition).getRouteLocation();
                this.setRPStageTitles(location, this.routelistCursorPosition);
                this.modelBank.navRPStageFormDestinationNotEditableChoice.setValue(0);
                n6 = this.modelBank.navRouteplanDestFormList.getLength() == 1 ? 1 : 0;
                this.modelBank.navRPStageFormDestinationNotMoveableChoice.setValue(n6);
                int n7 = Util.isPetrolStation(location) ? 1 : 0;
                this.modelBank.navRPStageFormDestinationNotChangeableChoice.setValue(n7);
                Navigation.fireModelEvent(40482);
                break;
            case 40491: {
                this.routelistCursorPosition = this.cursorPosToIndex(n, n2);
                location = RouteManager.getInstance().getCurrentRoute().getDestinationAtPosition(this.routelistCursorPosition).getRouteLocation();
                this.setRPStageTitles(location, this.routelistCursorPosition);
                this.modelBank.navRPStageFormDestinationNotEditableChoice.setValue(1);
                Navigation.fireModelEvent(40491);
                break;
            }
            case 40488: {
                commandList = new CommandList(0);
                commandList.add(new RGStopGuidanceCommand());
                commandList.add(this.routeChangedAtPosition(this.routelistCursorPosition));
                commandList.execute("AddressInputRouteListener#itemSelected.NAV_ROUTEPLAN_DEST_POS_LIST");
                this.resetPositioning();
                Navigation.fireModelEvent(40488);
                break;
            }
            case 40463: {
                this.routeDestinationOrderBackup = null;
                commandList = new CommandList(0);
                commandList.add(new RGStopGuidanceCommand());
                commandList.add(this.routeChangedAtPosition(this.routelistCursorPosition));
                commandList.execute("AddressInputRouteListener#itemSelected.NAV_R_P_STAGE_MOVE_DEST_LIST");
                this.resetPositioning();
                Navigation.fireModelEvent(40463);
                break;
            }
            default: {
                this.logChannel.log(100000, 262257, (long)n);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemFocused(int n, int n2, int n3) {
        if (n == 40482) {
            this.focusedRouteplanIndex = n2;
        }
        if (n == 40491) {
            this.focusedReachedIndex = n2;
        }
        if (n2 == this.lastSelectedIndex) {
            return;
        }
        if (n2 > -1 && (n == 40488 || n == 40463)) {
            int n4 = this.cursorPosToIndex(n, n2);
            RouteManager.getInstance().getCurrentRoute().moveDestination(this.routelistCursorPosition, n4);
            this.routelistCursorPosition = n4;
            this.fillCurrentRouteLists(true);
        }
        this.lastSelectedIndex = n2;
    }

    private void resetPositioning() {
        this.lastSelectedIndex = -1;
    }

    private int cursorPosToIndex(int n, int n2) {
        Route route = RouteManager.getInstance().getCurrentRoute();
        int n3 = (int)route.getIndexOfCurrentDestination();
        int n4 = RouteUtil.getRouteLength(route);
        if (n == 40491) {
            return n3 - 1 - n2;
        }
        return n4 - 1 - n2;
    }

    private int indexToCursorPos(int n) {
        Route route = RouteManager.getInstance().getCurrentRoute();
        int n2 = (int)route.getIndexOfCurrentDestination();
        int n3 = RouteUtil.getRouteLength(route);
        if (n < n2) {
            return n2 - n - 1;
        }
        return n3 - n - 1;
    }

    private void setRPStageTitles(Location location, int n) {
        Navigation.getLogChannel().log(10000000, 262258, (Object)LocationFormatter.formatLocationShort(location), (long)n);
        ListCell[][] listCellArray = RPStageTitle.formatRPStage(location, true);
        ListModelApp listModelApp = this.modelBank.navRPStageMainInfoList;
        listModelApp.beginTransaction();
        listModelApp.clear();
        int n2;
        for (n2 = 0; n2 < listCellArray.length; ++n2) {
            listModelApp.addRow(listCellArray[n2]);
        }
        listModelApp.endTransaction();
        n2 = RouteUtil.getRouteLength(RouteManager.getInstance().getCurrentRoute());
        this.modelBank.navRPStageSubtitleChoice.setValue(n < n2 - 1 ? 0 : 1);
        this.modelBank.navRPStageSubtitleLabel.setText(Integer.toString(n + 1));
    }
}

