/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SysApp;
import de.audi.tghu.navi.app.CarService;
import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.ManagementServices;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.NavigationBrowser;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.StreetListListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.ETCSetDemoModeSpeed;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import de.audi.tghu.navi.app.guidance.ClusterService;
import de.audi.tghu.navi.app.guidance.TravelGuide;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.sc.SpellerContextManager;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.PetrolStationService;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.ScreenUtil;
import org.dsi.ifc.addressbook.ADBDataSet;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.LocationDescriptor;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public class NavigationDiag
implements SwDiagnosisGateway {
    public static final String COMMAND_FUELLEVELLOW = "fuelLevelLow";
    public static final String COMMAND_BARGRAPH_LEVEL = "bargraphLevel";
    public static final String COMMAND_FILLTOPDESTLIST = "FillTopDestList";
    public static final String COMMAND_STATE_OF_OPERATION = "StateOfOperation";
    public static final String COMMAND_IGNORE_CALIBRATION = "IgnoreCalibration";
    public static final String COMMAND_LOAD_URL = "LoadURL";
    public static final String COMMAND_SET_RGI = "SetRGI";
    public static final String COMMAND_TOGGLE_UNIT = "ToggleUnit";
    public static final String COMMAND_TOGGLE_TIMEFORMAT = "ToggleTimeFormat";
    public static final String COMMAND_TOGGLE_PHONESTATE = "TogglePhoneState";
    public static final String COMMAND_FREEZE_MAP = "FreezeMap";
    public static final String COMMAND_POPUP_UPDATE_IN_MAP = "PopupUpdateInMap";
    public static final String COMMAND_DETAILMAP = "DetailMap";
    public static final String COMMAND_RESTART_RG_AFTER_SHUTDOWN = "RestartRGAfterShutdown";
    public static final String COMMAND_GENERIC = "GenericCommand";
    public static final String COMMAND_CAR_IS_MOVING = "CarIsMoving";
    public static final String COMMAND_DEMO_MODE_SPEED = "DemoModeSpeed";
    public static final String COMMAND_SENSOR_REPLAY = "SensorReplay";
    public static final String COMMAND_RESET_ROUTE = "ResetRoute";
    public static final String KEY_MODELBANK = "ModelBank";
    public static final String KEY_FUNCTIONCOUNTER = "FunctionCounter";
    public static final String KEY_LASTCITYHISTORY = "LastCityHistory";
    public static final String KEY_RGISTRING = "RGIString";
    public static final String KEY_OPERATION_STATE = "OperationState";
    public static final String KEY_ROUTES = "Routes";
    public static final String KEY_NDFSCREENDESCRIPTION = "NDFScreenDescription";
    public static final String KEY_COMMANDLISTSTATUS = "CommandListStatus";
    public static final String KEY_BROWSERSTATUS = "BrowserStatus";
    public static final String KEY_STREETLIST = "StreetList";
    public static final String KEY_POICONTEXT = "POIContext";
    public static final String KEY_SPELLERSTACK = "SpellerStack";
    public static final String KEY_SPELLERCONTEXTMANAGER = "SpellerContextManager";
    public static final String KEY_TRAVELGUIDE = "TravelGuide";
    private static final Location ERLANGEN = new Location(0, true, new LocationDescriptor[]{new LocationDescriptor(1, 1, "DEUTSCHLAND", 0, 0), new LocationDescriptor(263, 1, "D", 0, 0), new LocationDescriptor(2, 1, "ERLANGEN", 0, 0), new LocationDescriptor(3, 1, "FRAUENWEIHERSTRASSE", 0, 0), new LocationDescriptor(5, 1, "14", 0, 0)}, new LocationDescriptor[0], new LocationDescriptor[0]);
    private static String[] commands = new String[]{"fuelLevelLow", "bargraphLevel", "FillTopDestList", "StateOfOperation", "IgnoreCalibration", "LoadURL", "SetRGI", "ToggleUnit", "ToggleTimeFormat", "TogglePhoneState", "FreezeMap", "PopupUpdateInMap", "DetailMap", "RestartRGAfterShutdown", "GenericCommand", "CarIsMoving", "DemoModeSpeed", "SensorReplay", "ResetRoute"};
    private static String[] keys = new String[]{"ModelBank", "FunctionCounter", "LastCityHistory", "RGIString", "OperationState", "Routes", "NDFScreenDescription", "CommandListStatus", "BrowserStatus", "StreetList", "POIContext", "SpellerStack", "SpellerContextManager", "TravelGuide"};

    public String getName() {
        return "AppNavi";
    }

    public int getId() {
        return 4;
    }

    public String[] getCommands() {
        return commands;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int processCommand(String string, Object object) {
        int n;
            n = 0;
            try {
                if (string.equals(COMMAND_FUELLEVELLOW)) {
                    PetrolStationService.getInstance().updateFuelWarning(true);
                } else if (string.equals(COMMAND_BARGRAPH_LEVEL)) {
                    int n2 = Integer.parseInt((String)object);
                    Framework.getSysApp().getModelBank().combiNavDistanceToNextManeuverBargraphChoice.setValue(n2);
                } else if (string.equals(COMMAND_FILLTOPDESTLIST)) {
                    int n4 = Integer.parseInt((String)object);
                    ADBDataSet[] aDBDataSetArray = new ADBDataSet[n4];
                    int n3;
                    for (n3 = 0; n3 < aDBDataSetArray.length; ++n3) {
                        aDBDataSetArray[n3] = new ADBDataSet(n3, n3, 0L, "Dest_" + n3, -1, 0, 0, 0);
                    }
                    Navigation.getModelBank().navDestMainFormTopxList.beginTransaction();
                    Navigation.getModelBank().navDestMainFormTopxList.clear();
                    Navigation.getModelBank().navDestMainFormTopxList.setMaxRows(aDBDataSetArray.length + 1);
                    for (n3 = 0; n3 < aDBDataSetArray.length; ++n3) {
                        Navigation.getModelBank().navDestMainFormTopxList.addRow(new ListCell[]{new TextListCell(aDBDataSetArray[n3].generalDescription), new LongListCell(aDBDataSetArray[n3].entryID)});
                    }
                    Navigation.getModelBank().navDestMainFormTopxList.endTransaction();
                } else if (string.equals(COMMAND_STATE_OF_OPERATION)) {
                    int n5 = this.parseIntParameters(object);
                    DSIResponseContainer.getInstance().setNavstateOfOperation(n5);
                    OperationManager.getInstance().updateOperationState();
                } else if (string.equals(COMMAND_IGNORE_CALIBRATION)) {
                    boolean bl = true;
                    try {
                        int n6 = this.parseIntParameters(object);
                        bl = n6 != 0;
                    }
                    catch (NumberFormatException numberFormatException) {
                        bl = true;
                    }
                    finally {
                        OperationManager.getInstance().setIgnoreCalibration(bl);
                    }
                } else if (string.equals(COMMAND_LOAD_URL)) {
                    if (object != null && object instanceof String) {
                        String string2 = (String)object;
                        NavigationBrowser.getInstance().loadURL(string2);
                    } else {
                        n = -3;
                    }
                } else if (string.equals(COMMAND_SET_RGI)) {
                    short[] sArray;
                    short s;
                    sArray = null;
                    try {
                        s = (short)this.parseIntParameters(object);
                    }
                    catch (NumberFormatException numberFormatException) {
                        s = 0;
                    }
                    if (0 < s && s <= 5) {
                        sArray = new short[]{s};
                    } else {
                        sArray = new short[]{};
                    }
                    ClusterService.getInstance().updateRGIString(sArray);
                } else if (string.equals(COMMAND_TOGGLE_UNIT)) {
                    int n7 = Distance.getSystemUnit() == 1 ? 2 : 1;
                    Distance.setSystemUnit(n7);
                    ManagementServices.getInstance().processMessage(34);
                } else if (string.equals(COMMAND_TOGGLE_TIMEFORMAT)) {
                    int n8;
                    n8 = DateMetric.timeFormat == 10 ? 11 : 10;
                    DateMetric.timeFormat = n8;
                    SysApp.getInstance().getClock().formatChanged();
                    ManagementServices.getInstance().processMessage(34);
                } else if (string.equals(COMMAND_TOGGLE_PHONESTATE)) {
                    int n9 = SysApp.getInstance().getModelBank().phoneReady2PhoneChoice.getValue();
                    int n10 = n9 == 0 ? 1 : 0;
                    SysApp.getInstance().getModelBank().phoneReady2PhoneChoice.setValue(n10);
                    ManagementServices.getInstance().processMessage(35);
                } else if (string.equals(COMMAND_RESTART_RG_AFTER_SHUTDOWN)) {
                    boolean bl = true;
                    int n11 = -1;
                    if (object != null && object instanceof String) {
                        if (((String)object).equalsIgnoreCase("false")) {
                            bl = false;
                            n11 = -1;
                        } else {
                            bl = true;
                            n11 = this.parseIntParameters(object);
                        }
                    }
                    StorageManager storageManager;
                    if ((storageManager = Framework.getStorageManager()) != null) {
                        storageManager.setBoolean(StorageNaviKeys.PATH_GUIDANCE_STATUS, bl);
                        storageManager.setInt(StorageNaviKeys.PATH_GUIDANCE_INSIDEAREA, n11);
                        storageManager.setLong(StorageNaviKeys.PATH_GUIDANCE_TIME, SysApp.getInstance().getCurrentTime());
                        storageManager.flush();
                    }
                } else if (string.equals(COMMAND_GENERIC)) {
                    int n12 = this.parseIntParameters(object);
                    MapInterface.GetInstance().sdsSetMapType(n12);
                } else if (string.equals(COMMAND_FREEZE_MAP)) {
                    boolean bl = this.parseIntParameters(object) != 0;
                    MapInterface.GetInstance().freezeMap(bl);
                } else if (string.equals(COMMAND_POPUP_UPDATE_IN_MAP)) {
                    boolean bl = this.parseIntParameters(object) != 0;
                    System.setProperty("UPDATEVISIBLE", bl ? "true" : "false");
                } else if (string.equals(COMMAND_DETAILMAP)) {
                    MapInterface.GetInstance().sdsSetMapType(4);
                } else if (string.equals(COMMAND_CAR_IS_MOVING)) {
                    boolean bl = true;
                    if (object instanceof String) {
                        bl = !object.equals("false");
                    }
                    if (bl) {
                        CarService.getInstance().exceedsUpperThreshold();
                    } else {
                        CarService.getInstance().belowLowerThreshold();
                    }
                } else if (string.equals(COMMAND_DEMO_MODE_SPEED)) {
                    long l = this.parseIntParameters(object);
                    CommandList commandList = new CommandList(1);
                    commandList.add(new ETCSetDemoModeSpeed(l));
                    commandList.execute("NavigationDiag#processCommand.COMMAND_DEMO_MODE_SPEED");
                } else if (string.equals(COMMAND_SENSOR_REPLAY)) {
                    RouteDestination routeDestination = new RouteDestination(ERLANGEN, HMIListenerManager.getInstance().getRouteListener().getConfiguredRouteOptions());
                    Route route = new Route();
                    route.addDestinationAtPosition(routeDestination, 0);
                    NavigationDSIListener.getInstance().updateEtcSensorDataReplayRoute(route, 1);
                    NavigationDSIListener.getInstance().updateEtcSensorDataReplayGuidance(true, 1);
                } else if (string.equals(COMMAND_RESET_ROUTE)) {
                    CommandList commandList = new CommandList(1);
                    commandList.add(new RmMakeRoutePersistentCommand(new Route()));
                    commandList.add(new ReenterNDFCommand());
                    commandList.add(new LISetCurrentLDCommand(new Location()));
                    commandList.execute("NavigationDiag#processCommand.COMMAND_RESET_ROUTE");
                } else {
                    n = -10;
                }
            }
            catch (NumberFormatException numberFormatException) {
                n = -3;
            }
            catch (Exception exception) {
                n = -1;
            }
        return n;
    }

    public String[] getKeys() {
        return keys;
    }

    public Object getValue(String string) {
        if (string.equals(KEY_MODELBANK)) {
            return Navigation.getModelBank();
        }
        if (string.equals(KEY_FUNCTIONCOUNTER)) {
            return FunctionCounter.getInstance();
        }
        if (string.equals(KEY_RGISTRING)) {
            StringBuffer stringBuffer = null;
            short[] sArray = DSIResponseContainer.getInstance().getRGIString();
            if (sArray != null) {
                stringBuffer = new StringBuffer();
                for (int i = 0; i < sArray.length; ++i) {
                    if (i > 0) {
                        stringBuffer.append(" ");
                    }
                    stringBuffer.append(Integer.toHexString(sArray[i]));
                }
            }
            return stringBuffer;
        }
        if (string.equals(KEY_LASTCITYHISTORY)) {
            return CityHistory.getInstance();
        }
        if (string.equals(KEY_OPERATION_STATE)) {
            return OperationManager.getInstance().toString();
        }
        if (string.equals(KEY_ROUTES)) {
            StringBuffer stringBuffer = new StringBuffer();
            String string2 = RouteManager.getInstance().getCurrentRouteTypeString();
            String string3 = RouteManager.getInstance().getFormerRouteTypeString();
            Route route = RouteManager.getInstance().getRoute(0);
            Route route2 = RouteManager.getInstance().getRoute(1);
            Route route3 = RouteManager.getInstance().getRoute(2);
            Route route4 = RouteManager.getInstance().getRoute(3);
            stringBuffer.append("CurrentRouteType: ").append(string2).append("\n");
            stringBuffer.append("FormerRouteType: ").append(string3).append("\n");
            stringBuffer.append("\n");
            stringBuffer.append(RouteUtil.formatRoute(route, "ON_ROAD")).append("\n");
            stringBuffer.append("\n");
            stringBuffer.append(RouteUtil.formatRoute(route2, "OFF_ROAD")).append("\n");
            stringBuffer.append("\n");
            stringBuffer.append(RouteUtil.formatRoute(route3, "PMODE")).append("\n");
            stringBuffer.append("\n");
            stringBuffer.append(RouteUtil.formatRoute(route4, "ADR")).append("\n");
            stringBuffer.append("\n");
            return stringBuffer.toString();
        }
        if (string.equals(KEY_NDFSCREENDESCRIPTION)) {
            return ScreenUtil.getNDFScreenDescription();
        }
        if (string.equals(KEY_COMMANDLISTSTATUS)) {
            return NavigationDSIListener.getInstance().getQueue().printStatus();
        }
        if (string.equals(KEY_BROWSERSTATUS)) {
            return NavigationBrowser.getInstance().printBrowserStatus();
        }
        if (string.equals(KEY_STREETLIST)) {
            return StreetListListener.getInstance().toString();
        }
        if (string.equals(KEY_POICONTEXT)) {
            return POIContextManager.getInstance().getCurrentContext().printStatus();
        }
        if (string.equals(KEY_SPELLERSTACK)) {
            return AddressInputManager.getInstance().getSpellerStack();
        }
        if (string.equals(KEY_SPELLERCONTEXTMANAGER)) {
            return SpellerContextManager.printStatus();
        }
        if (string.equals(KEY_TRAVELGUIDE)) {
            return TravelGuide.getInstance().toString();
        }
        return null;
    }

    private int parseIntParameters(Object object) throws NumberFormatException {
        if (object != null && object instanceof String && ((String)object).length() > 0) {
            return Integer.parseInt((String)object);
        }
        throw new NumberFormatException("ERROR_CODE_WRONG_PARAMETER_FORMAT");
    }
}

