/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.sds;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.GCFList;
import de.audi.atip.sds.SDSCall;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.NavigationActionProxy;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.RouteListener;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.adb.AddressBookFavoritesAvailableListener;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.LISetCurrentLDCommand;
import de.audi.tghu.navi.app.command.RGSetRouteGuidanceMode;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.ReenterNDFCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.command.SDSFileInfoCommand;
import de.audi.tghu.navi.app.command.SDSPOIShortcutSetCommand;
import de.audi.tghu.navi.app.command.SDSSetDestinationCommand;
import de.audi.tghu.navi.app.command.SDSSetPOIAttributeCommand;
import de.audi.tghu.navi.app.command.SDSSetPOIModeCommand;
import de.audi.tghu.navi.app.command.sds.SDSDestinationGetCommand;
import de.audi.tghu.navi.app.command.sds.SDSScriptFileGetCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.AddressInputScreenHelper;
import de.audi.tghu.navi.app.li.aih.SDSDestinationAIH;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.sds.NaviSDSHandler;
import de.audi.tghu.navi.app.sds.NaviSDSPOIHandler;
import de.audi.tghu.navi.app.sds.PLFEntry;
import de.audi.tghu.navi.app.sds.PLFHandler;
import de.audi.tghu.navi.app.sds.PickListListener;
import de.audi.tghu.navi.app.util.RouteUtil;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;

public class NaviSDSHandlerImpl
implements NaviSDSHandler,
AddressBookFavoritesAvailableListener {
    public static final int POIMODE_NOT_ACTIVE = -1;
    private int[] commands;
    private Navigation navi;
    private LogChannel sds;
    private LogChannel dsi;
    private HMIService hmi;
    private SDSService sdsService;
    private int sdsCallID;
    private String sdsCallNumber;
    private GCFConst sdsResult;
    private PLFHandler plfHandler;
    private boolean stopoverMode;
    private boolean startGuidance;
    private int poiMode;
    private int gcfListMode;
    private boolean sdsAddressInputActive;
    private NaviSDSPOIHandler poiHandler;
    private boolean useAltRouteCalc;
    private boolean sdsActive;
    private boolean loadingDestination;

    NaviSDSHandlerImpl(SDSService sDSService) {
        this.commands = new int[]{SDSCallContainer.NAVI_ALTERNATIVEROUTECHECK.id, SDSCallContainer.NAVI_ALTERNATIVEROUTEGET.id, SDSCallContainer.NAVI_ALTERNATIVEROUTESET.id, SDSCallContainer.NAVI_DEMOMODECHECK.id, SDSCallContainer.NAVI_DESTINATIONDATATYPEGET.id, SDSCallContainer.NAVI_DESTINATIONDELETE.id, SDSCallContainer.NAVI_DESTINATIONGET.id, SDSCallContainer.NAVI_DESTINATIONSET.id, SDSCallContainer.NAVI_DESTINATIONSTATUS.id, SDSCallContainer.NAVI_FILEFROMDBIDGET.id, SDSCallContainer.NAVI_FILEGET.id, SDSCallContainer.NAVI_FILEINFO.id, SDSCallContainer.NAVI_FILESTATUS.id, SDSCallContainer.NAVI_FILEWAIT.id, SDSCallContainer.NAVI_GUIDANCESET.id, SDSCallContainer.NAVI_GUIDANCESTATUS.id, SDSCallContainer.NAVI_INFO.id, SDSCallContainer.NAVI_INPUTCOMPLETED.id, SDSCallContainer.NAVI_LISTISEMPTY.id, SDSCallContainer.NAVI_MAPOPTIONSSET.id, SDSCallContainer.NAVI_MAPSCALESET.id, SDSCallContainer.NAVI_MAPZOOM.id, SDSCallContainer.NAVI_POIMODESET.id, SDSCallContainer.NAVI_POISHORTCUTSET.id, SDSCallContainer.NAVI_POITYPESET.id, SDSCallContainer.NAVI_POIVALUESET.id, SDSCallContainer.NAVI_ROUTEMODECHECK.id, SDSCallContainer.NAVI_ROUTEOPTIONSSET.id, SDSCallContainer.NAVI_SCRIPTFILEGET.id, SDSCallContainer.NAVI_STATE.id, SDSCallContainer.NAVI_VOICEGUIDANCESET.id, SDSCallContainer.SYSTEM_LISTLINEDATAGET.id, SDSCallContainer.SYSTEM_LISTSHOW.id, SDSCallContainer.SYSTEM_LISTHIDE.id, SDSCallContainer.SYSTEM_VIDEOSET.id, SDSCallContainer.SYSTEM_APPSET.id};
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
        this.sdsCallNumber = "";
        this.sdsResult = GCFContainer.NAVI_RESULT_OK;
        this.stopoverMode = false;
        this.poiMode = -1;
        this.gcfListMode = GCFContainer.NOT_FOUND.id;
        this.sdsAddressInputActive = false;
        this.useAltRouteCalc = false;
        this.sdsActive = false;
        this.loadingDestination = false;
        this.sdsService = sDSService;
        this.navi = Navigation.getInstance();
        this.hmi = Framework.getHMIService();
        this.sds = Navigation.getSDSLogChannel();
        this.dsi = Navigation.getDSILogChannel();
        this.poiHandler = new NaviSDSPOIHandler();
        this.plfHandler = new PLFHandler(Navigation.getPLFLogChannel(), this.poiHandler);
        new PickListListener(Navigation.getPLFLogChannel(), this);
        AddressBookHandler.getInstance().registerFavoritesAvailableListener(this);
        this.sds.log(10000000, 263715);
    }

    public void cleanup() {
        this.sdsService = null;
        this.navi = null;
        this.hmi = null;
        this.sds = null;
        this.dsi = null;
    }

    public int[] getCommands() {
        return this.commands;
    }

    public boolean isPTTBlocked() {
        return false;
    }

    public String getStatus(int n) {
        this.sds.log(10000000, 263716, (long)n);
        if (n != SDSCallContainer.SYSTEM_SESSIONSTARTEXTENDED.id) {
            this.sds.log(10000000, 263717, (long)n);
            return null;
        }
        GCFConst gCFConst = this.getGCFGuidanceStatus();
        if (gCFConst == null) {
            gCFConst = GCFContainer.NAVI_GUIDANCE_STATUS_INACTIVE;
        }
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_GUIDANCE_STATUS.appendObject(stringBuffer, gCFConst);
        return stringBuffer.toString();
    }

    public NaviSDSPOIHandler getPOIHandler() {
        return this.poiHandler;
    }

    public void processCommand(int n, String string, String string2) {
        this.sdsCallID = n;
        this.sdsCallNumber = string;
        if (!OperationManager.getInstance().isFullyOperable()) {
            int n2 = OperationManager.getInstance().getErrorState();
            this.sds.log(10000000, 263718, (Object)SDSCall.getCall(n), (long)n2);
            GCFConst gCFConst = n2 == 3 ? GCFContainer.SDS_NO_DVD : GCFContainer.SDS_ERROR;
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, gCFConst.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
            return;
        }
        if (n == SDSCallContainer.NAVI_ALTERNATIVEROUTECHECK.id) {
            this.sds.log(10000000, 263719);
            this.processAlternativeRouteCheck(string2);
        } else if (n == SDSCallContainer.NAVI_ALTERNATIVEROUTEGET.id) {
            this.sds.log(10000000, 263720);
            this.processAlternativeRouteGet(string2);
        } else if (n == SDSCallContainer.NAVI_ALTERNATIVEROUTESET.id) {
            this.sds.log(10000000, 263721);
            this.processAlternativeRouteSet(string2);
        } else if (n == SDSCallContainer.NAVI_DEMOMODECHECK.id) {
            this.sds.log(10000000, 263722);
            this.processDemoModeCheck(string2);
        } else if (n == SDSCallContainer.NAVI_DESTINATIONDATATYPEGET.id) {
            this.sds.log(10000000, 263723);
            this.processDestinationDataTypeGet(string2);
        } else if (n == SDSCallContainer.NAVI_DESTINATIONDELETE.id) {
            this.sds.log(10000000, 263724);
            this.processDestinationDelete();
        } else if (n == SDSCallContainer.NAVI_DESTINATIONGET.id) {
            this.sds.log(10000000, 263725);
            this.processDestinationGet(string2);
        } else if (n == SDSCallContainer.NAVI_DESTINATIONSET.id) {
            this.sds.log(10000000, 263726);
            this.processDestinationSet(string2);
        } else if (n == SDSCallContainer.NAVI_DESTINATIONSTATUS.id) {
            this.sds.log(10000000, 263727);
            this.processDestStatus();
        } else if (n == SDSCallContainer.NAVI_FILEFROMDBIDGET.id) {
            this.sds.log(10000000, 263728);
            this.processFileFromDBIDGet(string2);
        } else if (n == SDSCallContainer.NAVI_FILEGET.id) {
            this.sds.log(10000000, 263729);
            this.processFileGet(string2);
        } else if (n == SDSCallContainer.NAVI_FILEINFO.id) {
            this.sds.log(10000000, 263730);
            this.processFileInfo(string2);
        } else if (n == SDSCallContainer.NAVI_FILESTATUS.id) {
            this.sds.log(10000000, 263731);
            this.processFileStatus();
        } else if (n == SDSCallContainer.NAVI_FILEWAIT.id) {
            this.sds.log(10000000, 263732);
            this.processFileWait();
        } else if (n == SDSCallContainer.NAVI_GUIDANCESET.id) {
            this.sds.log(10000000, 263733);
            this.processGuidanceSet(string2);
        } else if (n == SDSCallContainer.NAVI_GUIDANCESTATUS.id) {
            this.sds.log(10000000, 263734);
            this.processGuidanceStatus();
        } else if (n == SDSCallContainer.NAVI_INFO.id) {
            this.sds.log(10000000, 263735);
            this.processInfo();
        } else if (n == SDSCallContainer.NAVI_INPUTCOMPLETED.id) {
            this.sds.log(10000000, 263736);
            this.processInputCompleted();
        } else if (n == SDSCallContainer.NAVI_LISTISEMPTY.id) {
            this.sds.log(10000000, "processCommand: NAVI_LISTISEMPTY called!");
            this.processListIsEmpty(string2);
        } else if (n == SDSCallContainer.NAVI_MAPOPTIONSSET.id) {
            this.sds.log(10000000, 263737);
            this.processMapOptions(string2);
        } else if (n == SDSCallContainer.NAVI_MAPSCALESET.id) {
            this.sds.log(10000000, 263738);
            this.processMapScaleSet(string2);
        } else if (n == SDSCallContainer.NAVI_MAPZOOM.id) {
            this.sds.log(10000000, 263739);
            this.processMapZoom(string2);
        } else if (n == SDSCallContainer.NAVI_POIMODESET.id) {
            this.sds.log(10000000, 263740);
            this.processPOIModeSet(string2);
        } else if (n == SDSCallContainer.NAVI_POISHORTCUTSET.id) {
            this.sds.log(10000000, 263741);
            this.processPOIShortcutSet(string2);
        } else if (n == SDSCallContainer.NAVI_POITYPESET.id) {
            this.sds.log(10000000, 263742);
            this.processPOITypeSet(string2);
        } else if (n == SDSCallContainer.NAVI_POIVALUESET.id) {
            this.sds.log(10000000, 263743);
            this.processPOIValueSet(string2);
        } else if (n == SDSCallContainer.NAVI_ROUTEMODECHECK.id) {
            this.sds.log(10000000, 263744);
            this.processRouteModeCheck();
        } else if (n == SDSCallContainer.NAVI_ROUTEOPTIONSSET.id) {
            this.sds.log(10000000, 263745);
            this.processRouteOptionsSet(string2);
        } else if (n == SDSCallContainer.NAVI_SCRIPTFILEGET.id) {
            this.sds.log(10000000, 263746);
            this.processScriptFileGet(string2);
        } else if (n == SDSCallContainer.NAVI_STATE.id) {
            this.sds.log(10000000, 263747);
            this.processState();
        } else if (n == SDSCallContainer.NAVI_VOICEGUIDANCESET.id) {
            this.sds.log(10000000, 263748);
            this.processVoiceGuidanceSet(string2);
        } else if (n == SDSCallContainer.SYSTEM_APPSET.id) {
            this.sds.log(10000000, 263749);
            this.processAppSet(string2);
        } else if (n == SDSCallContainer.SYSTEM_LISTLINEDATAGET.id) {
            this.sds.log(10000000, 263750);
            this.processListLineDataGet(string2);
        } else if (n == SDSCallContainer.SYSTEM_LISTSHOW.id) {
            this.sds.log(10000000, 263752);
            this.processListShow(string2);
        } else if (n == SDSCallContainer.SYSTEM_LISTHIDE.id) {
            this.sds.log(10000000, 263753);
            this.processListHide();
        } else if (n == SDSCallContainer.SYSTEM_VIDEOSET.id) {
            this.sds.log(10000000, 263754);
            this.processVideoSet(string2);
        } else {
            this.sds.log(10000, 263755, (long)n);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
        }
    }

    public void sessionEnded() {
        this.sds.log(10000000, 263756);
        if (this.sdsAddressInputActive) {
            CommandList commandList = new CommandList(1);
            Route route = RouteManager.getInstance().getCurrentRoute();
            commandList.add(new RmMakeRoutePersistentCommand(route));
            Location location = null;
            try {
                location = route.getDestinationAtPosition(0).getRouteLocation();
                commandList.add(new LISetCurrentLDCommand(location));
            }
            catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
                this.sds.log(10000, 263757);
            }
            commandList.add(new ReenterNDFCommand());
            if (this.poiMode != -1) {
                commandList.add(new Command("sessionEnded.leavePOIInput"){

                    public void execute() {
                        NaviSDSHandlerImpl.this.poiHandler.leavePOIInput();
                        this.getCommandList().commandFinished();
                    }
                });
            }
            commandList.execute("NaviSDSHandler.sessionEnded");
        } else {
            int n = this.hmi.getCurrentPopup();
            if (n == 40006 || n == 40004) {
                this.sds.log(100000, 263758, (long)n);
                this.hmi.removePopup(n);
            }
        }
        this.stopoverMode = false;
        this.sdsAddressInputActive = false;
        this.sdsActive = false;
        this.poiMode = -1;
    }

    public void pttTyped() {
        this.sds.log(10000000, 263759);
        this.sdsActive = true;
    }

    private void sendResult(String string) {
        if (this.sdsCallID == SDSCallContainer.NOT_FOUND.id) {
            this.sds.log(10000, 263760);
            return;
        }
        this.sds.log(10000000, 263761, (Object)SDSCall.getCall(this.sdsCallID), (Object)string);
        try {
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, string);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 263762);
        }
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
        this.sdsCallNumber = "";
    }

    private void processAppSet(String string) {
        GCFConst gCFConst = GCFContainer.SYSTEM_RESULT_OK;
        int n = GCFContainer.SYSTEM_APPLICATION_SET.getValue((String)string).id;
        if (n == GCFContainer.SYSTEM_VIDEO_MAP.id) {
            this.sds.log(10000000, 263763);
            NavigationActionProxy.getInstance().enterMapScreen();
            Framework.getHMIService().fireSMEvent(0, 229);
        } else {
            this.sds.log(10000, 263764, (long)n);
            gCFConst = GCFContainer.SYSTEM_RESULT_NO_DEVICE;
        }
        this.sdsAppSetResult(gCFConst);
    }

    private void processListLineDataGet(String string) {
        int n = GCFContainer.LINE_NUMBER.getInteger(string);
        this.sds.log(10000000, 263765, (long)n);
        this.hmi.fireSDSEvent(SDSCallContainer.SYSTEM_LISTLINEDATAGET.id, 5, n);
    }

    void sdsListLineDataGet(int n) {
        this.sds.log(10000000, 263766, (long)n);
        GCFConst gCFConst = GCFContainer.SYSTEM_LIST_RESULT_OK;
        String string;
        int n2 = this.getNavPLFMode();
        PLFEntry pLFEntry = this.plfHandler.getPLFEntry(n);
        string = pLFEntry.getOrtho();
        if (string == null) {
            string = "";
            gCFConst = GCFContainer.SYSTEM_LIST_RESULT_INVALID;
        } else if (n2 == 1) {
            this.poiHandler.prepareScreenTransition(string);
        }
        int n3 = n + 1;
        this.sds.log(10000000, 263767, (long)n3);
        this.sdsListLineDataGetResult(gCFConst, string, n3);
    }

    private void processListShow(String string) {
        GCFConst gCFConst = GCFContainer.SYSTEM_LIST_RESULT_OK;
        String string2 = GCFContainer.LIST_COLUMN.getString(string);
        if (!"Ortho".equalsIgnoreCase(string2)) {
            this.sds.log(100000, 263769, (Object)string2);
        }
        String string3 = GCFContainer.FILE_NAME.getString(string);
        String string4 = this.unconvertWinPath(string3);
        GCFConst gCFConst2 = GCFContainer.LIST_MODE.getValue(string);
        this.sds.log(10000000, 263770, (Object)string3, (Object)string4, (Object)gCFConst2);
        this.gcfListMode = gCFConst2.id;
        int n = this.getNavPLFMode();
        this.sds.log(10000000, 263771, (long)n);
        if (!this.plfHandler.updatePickList(string4, n)) {
            this.sds.log(10000, 263772);
            gCFConst = GCFContainer.SYSTEM_LIST_RESULT_ERROR;
        }
        this.showPicklist(n);
        this.sdsListShowResult(gCFConst);
    }

    private void processListHide() {
        this.sds.log(10000000, 263773);
        if (this.gcfListMode == GCFContainer.SYSTEM_LIST_MODE_NAVI.id) {
            this.sds.log(10000000, 263774, 40006L);
            this.hmi.removePopup(40006);
            this.gcfListMode = GCFContainer.NOT_FOUND.id;
            this.sdsListHideResult(GCFContainer.SYSTEM_LIST_RESULT_OK);
        } else if (this.gcfListMode == GCFContainer.SYSTEM_LIST_MODE_POI.id) {
            this.sds.log(10000000, "processListHide: POI list mode active => NOP!");
            this.sdsListHideResult(GCFContainer.SYSTEM_LIST_RESULT_OK);
        } else {
            this.sds.log(10000000, "processListHide: Unhandled list mode %1!", (long)this.gcfListMode);
            this.sdsListHideResult(GCFContainer.SYSTEM_LIST_RESULT_ERROR);
        }
    }

    private void showPicklist(int n) {
        switch (n) {
            case 0: {
                this.sds.log(10000000, 263775);
                this.hmi.showPopup(40006);
                break;
            }
            case 1: {
                this.poiHandler.showPOIPickList();
                break;
            }
            default: {
                this.sds.log(10000, 263776, (long)n);
            }
        }
    }

    private void processVideoSet(String string) {
        GCFConst gCFConst = GCFContainer.SYSTEM_RESULT_OK;
        int n = GCFContainer.SYSTEM_VIDEO_APPLICATION.getValue((String)string).id;
        if (n != GCFContainer.SYSTEM_VIDEO_NAVI_POI_AREA.id && this.poiMode != -1) {
            this.sds.log(10000000, "processVideoSet: leave POI input! ");
            this.poiHandler.leavePOIInput();
            this.poiMode = -1;
        }
        if (n == GCFContainer.SYSTEM_VIDEO_MAP.id) {
            this.sds.log(10000000, 263777);
            NavigationActionProxy.getInstance().enterMapScreen();
        } else {
            if (n == GCFContainer.SYSTEM_VIDEO_NAVI_ADD_DEST_FORM.id) {
                this.sds.log(10000000, 263778);
                this.processVideoSetNavAddDestForm();
                return;
            }
            if (n == GCFContainer.SYSTEM_VIDEO_NAVI_DEMO_MODE.id) {
                this.sds.log(10000000, 263779);
                this.hmi.fireSMEvent(0, 1045);
            } else {
                if (n == GCFContainer.SYSTEM_VIDEO_NAVI_DEST_FORM.id) {
                    this.sds.log(10000000, 263780);
                    NavigationActionProxy.getInstance().abortAddressInput();
                    CommandList commandList = new CommandList();
                    commandList.add(new Command("processVideoSet.SYSTEM_VIDEO_NAVI_DEST_FORM"){

                        public void execute() {
                            NaviSDSHandlerImpl.this.hmi.fireSMEvent(0, 1005);
                            NaviSDSHandlerImpl.this.sdsVideoSetResult(GCFContainer.SYSTEM_RESULT_OK);
                            this.getCommandList().commandFinished();
                        }
                    });
                    commandList.execute("processVideoSet.SYSTEM_VIDEO_NAVI_DEST_FORM");
                    return;
                }
                if (n == GCFContainer.SYSTEM_VIDEO_NAVI_LAST_DESTINATION.id) {
                    if (Navigation.getModelBank().memLastDestList.getLength() == 0) {
                        this.sds.log(10000000, 263781);
                        gCFConst = GCFContainer.SYSTEM_RESULT_DISABLED;
                    } else {
                        this.sds.log(10000000, 263782);
                        this.hmi.fireSMEvent(0, 1019);
                    }
                } else if (n == GCFContainer.SYSTEM_VIDEO_NAVI_POI_AREA.id) {
                    this.sds.log(100000, 263783);
                    this.hmi.fireSMEvent(0, 1005);
                    this.poiHandler.showPOIArea(this.hmi);
                } else if (n == GCFContainer.SYSTEM_VIDEO_NAVI_ROUTE_LIST.id) {
                    if (!DSIResponseContainer.getInstance().isRgActive()) {
                        this.sds.log(10000000, 263784);
                        gCFConst = GCFContainer.SYSTEM_RESULT_DISABLED;
                    } else {
                        this.hmi.fireSMEvent(0, 1012);
                        this.sds.log(10000000, 263785);
                    }
                } else if (n == GCFContainer.SYSTEM_VIDEO_NAVI_TOP_DESTINATION.id) {
                    if (Navigation.getModelBank().navSDSTopXList.getLength() == 0) {
                        this.sds.log(10000000, 263786);
                        gCFConst = GCFContainer.SYSTEM_RESULT_DISABLED;
                    } else {
                        this.sds.log(10000000, 263787);
                        this.hmi.fireSMEvent(0, 1020);
                    }
                } else {
                    gCFConst = GCFContainer.SYSTEM_RESULT_ERROR;
                    this.sds.log(10000, 263788, (long)n);
                }
            }
        }
        this.sdsVideoSetResult(gCFConst);
    }

    private void processVideoSetNavAddDestForm() {
        this.sds.log(10000000, 263789);
        this.stopoverMode = true;
        this.sdsAddressInputActive = true;
        CommandList commandList = null;
        commandList = HMIListenerManager.getInstance().getAddressInputRouteListener().prepareAddStopoverCommandList();
        commandList.add(new Command("processVideoSetNavAddDestForm"){

            public void execute() {
                NaviSDSHandlerImpl.this.hmi.fireSMEvent(0, 1030);
                NaviSDSHandlerImpl.this.sdsVideoSetResult(GCFContainer.SYSTEM_RESULT_OK);
                this.getCommandList().commandFinished();
            }
        });
        commandList.execute("NaviSDSHandler.processVideoSetNavAddDestForm");
    }

    private void processAlternativeRouteCheck(String string) {
        this.useAltRouteCalc = false;
        this.sdsAlternativeRouteCheckResult(this.useAltRouteCalc);
    }

    private void processAlternativeRouteGet(String string) {
        this.sds.log(10000000, 263790, (Object)string);
        CommandList commandList = HMIListenerManager.getInstance().getGuidanceListener().buildStartGuidanceCommandList();
        commandList.execute("NaviSDSHandler.processAlternativeRouteGet()");
        this.hmi.fireSMEvent(0, 1028);
    }

    public void updateRgRouteCalculationState(int n) {
        this.sds.log(10000000, 263791, this.useAltRouteCalc, (long)n);
        if (this.useAltRouteCalc && n == 2) {
            if (this.sdsCallID == SDSCallContainer.NAVI_ALTERNATIVEROUTEGET.id) {
                this.sdsAlternativeRouteGetResult(GCFContainer.NAVI_RESULT_OK);
            } else if (this.sdsCallID == SDSCallContainer.NOT_FOUND.id) {
                this.sds.log(10000000, 263792);
                AddressBookHandler.getInstance().routeCalculationFinished();
            } else {
                this.sds.log(10000000, 263793, (Object)SDSCall.getCall(this.sdsCallID));
            }
        }
    }

    private void processAlternativeRouteSet(String string) {
        int n = GCFContainer.ROUTE_NUMBER.getInteger(string);
        this.sds.log(10000000, 263794, (long)n);
        DSIResponseContainer.getInstance().setIndexOfCalculatedRoutes(n - 1);
        MapInterface.GetInstance().sdsDisplayCurrentRoute();
        this.sdsAlternativeRouteSetResult(GCFContainer.NAVI_RESULT_OK);
    }

    private void processDemoModeCheck(String string) {
        boolean bl = DSIResponseContainer.getInstance().isEtcDemoMode();
        this.sdsDemoModeCheckResult(bl);
    }

    private void processDestinationDataTypeGet(String string) {
        int n = GCFContainer.DESTINATION_TYPE.getValue((String)string).id;
        if (n != GCFContainer.DESTINATION_TYPE_ZIP.id) {
            this.sds.log(10000, 263795, (long)n);
            this.sdsResult = GCFContainer.NAVI_RESULT_ERROR;
            this.sdsDestinationDataTypeGetResult(2);
        }
        try {
            this.navi.getDSINav().sdsNaviDestinationDataTypeGet();
        }
        catch (DSIFatalException dSIFatalException) {
            this.dsi.log(10000, 263796, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.dsi.log(10000, 263797, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.dsi.log(10000, 263798);
        }
    }

    private void processDestinationDelete() {
        CommandList commandList = new CommandList();
        commandList.add(new RGStopGuidanceCommand());
        commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
        commandList.add(RouteManager.getInstance().reduceRouteToFinalDestination());
        commandList.add(new ReenterNDFCommand());
        commandList.add(new Command("processDestinationDelete"){

            public void execute() {
                NaviSDSHandlerImpl.this.sdsDestinationDeleteResult(GCFContainer.NAVI_RESULT_OK);
                this.getCommandList().commandFinished();
            }
        });
        commandList.execute("NaviSDSHandler#processDestinationDelete");
    }

    private void processDestinationGet(String string) {
        int n = GCFContainer.DESTINATION_TYPE.getValue((String)string).id;
        int n2 = this.getNavDestType(n);
        this.sds.log(10000000, 263799, (long)n2);
        if (n2 == -1) {
            this.sds.log(10000, 263800);
            this.sdsDestinationGetResult(1, 2, "", "");
            return;
        }
        this.sds.log(10000000, 263801);
        CommandList commandList = new CommandList(1);
        commandList.add(new SDSDestinationGetCommand(n2));
        commandList.execute("NaviSDSHandler#processDestinationGet");
    }

    private void processDestinationSet(String string) {
        int n = GCFContainer.DESTINATION_TYPE.getValue((String)string).id;
        String string2 = GCFContainer.NAVI_DESTINATION_VALUE.getString(string);
        int n2 = GCFContainer.REFINEMENT_LEVEL.getInteger(string);
        this.sds.log(10000000, 263802, (Object)string2, (long)n2);
        String string3 = this.convertWinPath(GCFContainer.FILE_NAME.getString(string));
        int n3 = GCFContainer.COLUMNS.getValue((String)string).id;
        int n4 = this.getNavDestType(n);
        int n5 = this.getNavColumnType(n3);
        this.sds.log(10000000, 263803, (Object)string3, (long)n4, (long)n5);
        this.sds.log(10000000, 263804);
        this.sdsAddressInputActive = true;
        CommandList commandList = new CommandList(1);
        commandList.add(new SDSSetDestinationCommand(n4, string2, n2, string3, n5){

            public void sdsSetDestinationResult(final String filename, final int destinationSet, final int filesize) {
                CommandList commandList = new CommandList();
                commandList.add(new Command("processDestinationSet.DelayedSDSSetDestinationResult"){

                    public void execute() {
                        Navigation.getSDSLogChannel().log(1000000, "calling sdsSetDestinationResult at the end of the command list!");
                        super.sdsSetDestinationResult(filename, destinationSet, filesize);
                        this.getCommandList().commandFinished();
                    }
                });
                commandList.execute("processDestinationSet#SDSSetDestinationCommand");
                this.setSdsResultResponded(true);
                this.checkFinished();
            }
        });
        if (!this.stopoverMode && this.poiMode == -1) {
            commandList.add(new Command("processDestinationSet"){

                public void execute() {
                    CommandList commandList = null;
                    boolean bl = DSIResponseContainer.getInstance().getLiCurrentLD().isNavigable();
                    NaviSDSHandlerImpl.this.sds.log(1000000, "trying to stop address input. isNavigable = %1!", bl);
                    if (bl) {
                        commandList = AddressInputManager.getInstance().acceptCurrentInput(RouteManager.getInstance().createAddressInputHandler(false));
                        NaviSDSHandlerImpl.this.sdsAddressInputActive = false;
                    }
                    this.getCommandList().commandFinishedWithPostSequence(commandList);
                }
            });
        }
        commandList.execute("NaviSDSHandler#processDestinationSet");
    }

    private void processDestStatus() {
        Route route = RouteManager.getInstance().getRoute(0);
        GCFConst gCFConst = RouteUtil.isRouteNavigable(route) ? GCFContainer.DESTINATION_STATUS_NAVIGABLE : GCFContainer.DESTINATION_STATUS_NOT_NAVIGABLE;
        this.sdsDestinationStatusResult(GCFContainer.NAVI_RESULT_OK, gCFConst);
    }

    private void processGuidanceSet(String string) {
        int n = GCFContainer.NAVI_GUIDANCE.getValue((String)string).id;
        if (n == GCFContainer.NAVI_GUIDANCE_START.id) {
            this.startGuidance();
        } else if (n == GCFContainer.NAVI_GUIDANCE_STOP.id) {
            this.stopGuidance();
        } else {
            this.sds.log(100000, 263805, (long)n);
        }
    }

    public void startGuidance() {
        this.sds.log(10000000, 263806);
        CommandList commandList = new CommandList(1);
        if (this.useAltRouteCalc) {
            commandList.add(MapInterface.GetInstance().startRouteGuidance());
        } else {
            commandList.add(HMIListenerManager.getInstance().getGuidanceListener().buildStartGuidanceCommandList(false));
        }
        commandList.execute("NaviSDSHandler.startGuidance");
        if (!this.useAltRouteCalc) {
            this.hmi.fireSMEvent(0, 1028);
        }
        this.startGuidance = true;
    }

    private void stopGuidance() {
        this.sds.log(100000, 263807);
        CommandList commandList = new CommandList(1);
        commandList.add(new RGStopGuidanceCommand());
        commandList.execute("NaviSDSHandler.stopGuidance");
        this.startGuidance = false;
    }

    private void processGuidanceStatus() {
        GCFConst gCFConst = GCFContainer.NAVI_RESULT_OK;
        GCFConst gCFConst2 = this.getGCFGuidanceStatus();
        if (gCFConst2 == null) {
            gCFConst2 = GCFContainer.NAVI_GUIDANCE_STATUS_INACTIVE;
            gCFConst = GCFContainer.NAVI_RESULT_ERROR;
        }
        this.sdsGuidanceStatusResult(gCFConst, gCFConst2);
    }

    private void processInfo() {
        try {
            this.navi.getDSINav().sdsNaviInfo();
        }
        catch (DSIFatalException dSIFatalException) {
            this.dsi.log(10000, 263808, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.dsi.log(10000, 263809, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.dsi.log(10000, 263810);
        }
        this.sdsInfoResult(GCFContainer.NAVI_RESULT_OK);
    }

    private synchronized void processInputCompleted() {
        this.sds.log(10000000, "processInputCompleted() - loadingDestination: %1", this.loadingDestination);
        if (this.loadingDestination) {
            this.sds.log(10000000, "processInputCompleted() - loading destination currently active!");
            return;
        }
        boolean bl = this.poiMode != -1;
        this.sds.log(10000000, 263811, this.sdsAddressInputActive, this.stopoverMode, bl);
        CommandList commandList = new CommandList(1);
        if (this.sdsAddressInputActive) {
            commandList.add(AddressInputManager.getInstance().acceptCurrentInput(new SDSDestinationAIH(this.stopoverMode)));
            commandList.add(new ReenterNDFCommand());
            if (bl) {
                commandList.add(new Command("processInputCompleted.leavePOI"){

                    public void execute() {
                        NaviSDSHandlerImpl.this.poiHandler.leavePOIInput();
                        this.getCommandList().commandFinished();
                    }
                });
            }
        }
        commandList.add(new Command("processInputCompleted.sdsInputCompletedResult"){

            public void execute() {
                NaviSDSHandlerImpl.this.sdsInputCompletedResult(GCFContainer.NAVI_RESULT_OK);
                this.getCommandList().commandFinished();
            }
        });
        commandList.execute("NaviSDSHandler#processInputCompleted");
        this.sdsAddressInputActive = false;
        this.stopoverMode = false;
        this.poiMode = -1;
    }

    private void processListIsEmpty(String string) {
        GCFConst gCFConst = GCFContainer.DESTINATION_TYPE.getValue(string);
        this.sds.log(10000000, "processListIsEmpty: destType=%1", (Object)gCFConst);
        int n = gCFConst.id;
        NaviModelBank naviModelBank = Navigation.getModelBank();
        boolean bl = false;
        GCFConst gCFConst2 = GCFContainer.NAVI_RESULT_OK;
        if (n == GCFContainer.DESTINATION_TYPE_LAST_DEST.id) {
            bl = ((ListModelApp)((Object)naviModelBank.getModel(40047))).getLength() > 0;
        } else {
            if (n == GCFContainer.DESTINATION_TYPE_TOP_DEST.id) {
                this.sds.log(10000000, "processListIsEmpty: Favorites requested, calling requestFavoritesAvailable!");
                AddressBookHandler.getInstance().requestFavoritesAvailable();
                return;
            }
            this.sds.log(10000, "processListIsEmpty: Unhandled destType %1!", (Object)gCFConst);
            gCFConst2 = GCFContainer.NAVI_RESULT_ERROR;
        }
        this.sdsListIsEmptyResult(bl, gCFConst2);
    }

    public void favoritesAvailableResult(boolean bl) {
        this.sds.log(10000000, "favoritesAvailableResult: available=%1", bl);
        this.sdsListIsEmptyResult(bl, GCFContainer.NAVI_RESULT_OK);
    }

    private void processFileWait() {
        try {
            this.navi.getDSINav().sdsFileWait();
        }
        catch (DSIFatalException dSIFatalException) {
            this.dsi.log(10000, 263812, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.dsi.log(10000, 263813, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.dsi.log(10000, 263814);
        }
    }

    private void processFileStatus() {
        try {
            this.navi.getDSINav().sdsFileStatus();
        }
        catch (DSIFatalException dSIFatalException) {
            this.dsi.log(10000, 263812, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.dsi.log(10000, 263813, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.dsi.log(10000, 263815);
        }
    }

    private void processFileFromDBIDGet(String string) {
        int n = GCFContainer.CODING.getValue((String)string).id;
        int n2 = this.getNavCodingType(n);
        String[] stringArray = GCFContainer.DATABASE_ID.getList(string);
        String[] stringArray2 = GCFList.removeQuotes(stringArray);
        this.sds.log(10000000, 263816, (Object)stringArray2);
        String string2 = GCFContainer.LANGUAGE.getString(string);
        String string3 = this.convertWinPath(GCFContainer.FILE_NAME.getString(string));
        int n3 = GCFContainer.COLUMNS.getValue((String)string).id;
        int n4 = this.getNavColumnType(n3);
        if (n2 == -1 || n4 == -1) {
            this.sds.log(10000, 263817);
            this.sdsResult = GCFContainer.NAVI_RESULT_ERROR;
            this.sdsFileFromDBIDGetResult("", 0);
            return;
        }
        try {
            this.navi.getDSINav().sdsFileFromDBIDGet(n2, stringArray2, string2, string3, n4);
        }
        catch (DSIFatalException dSIFatalException) {
            this.dsi.log(10000, 263818, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.dsi.log(10000, 263819, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.dsi.log(10000, 263820);
        }
    }

    private void processFileGet(String string) {
        int n = GCFContainer.FILE_TYPE.getValue((String)string).id;
        int n2 = this.getNavFileType(n);
        int n3 = GCFContainer.DESTINATION_TYPE.getValue((String)string).id;
        int n4 = this.getNavDestType(n3);
        int n5 = GCFContainer.INPUT_MODE.getValue((String)string).id;
        int n6 = this.getNavInputMode(n5);
        String string2 = GCFContainer.LANGUAGE.getString(string);
        String string3 = this.convertWinPath(GCFContainer.FILE_NAME.getString(string));
        if (n2 == -1 || n4 == -1 || n6 == -1) {
            this.sds.log(10000, 263821);
            this.sdsResult = GCFContainer.NAVI_RESULT_ERROR;
            this.sdsFileGetResult();
            return;
        }
        try {
            this.navi.getDSINav().sdsFileGet(n2, n4, n6, string2, string3);
        }
        catch (DSIFatalException dSIFatalException) {
            this.dsi.log(10000, 263822, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.dsi.log(10000, 263823, (Throwable)dSINonFatalException);
        }
        catch (NullPointerException nullPointerException) {
            this.dsi.log(10000, 263824);
        }
        this.sdsFileGetResult();
    }

    private void processFileInfo(String string) {
        int n = GCFContainer.DESTINATION_TYPE.getValue((String)string).id;
        int n2 = this.getNavDestType(n);
        int n3 = GCFContainer.INPUT_MODE.getValue((String)string).id;
        int n4 = this.getNavInputMode(n3);
        if (n2 == -1 || n4 == -1) {
            this.sds.log(10000, 263825);
            this.sdsResult = GCFContainer.NAVI_RESULT_ERROR;
            this.sdsFileInfoResult(new String[0], new String[0], 0);
            return;
        }
        this.sds.log(10000000, 263826);
        this.sdsAddressInputActive = true;
        CommandList commandList = new CommandList(1);
        commandList.add(new SDSFileInfoCommand(n2, n4));
        commandList.execute("NaviSDSHandler.processFileInfo");
    }

    private void processMapOptions(String string) {
        GCFConst gCFConst = GCFContainer.NAVI_RESULT_OK;
        int n = GCFContainer.MAP_OPTIONS.getValue((String)string).id;
        MapInterface mapInterface = MapInterface.GetInstance();
        if (n == GCFContainer.MAP_OPTIONS_DESTINATION.id) {
            this.sds.log(10000000, 263827);
            mapInterface.sdsSetMapType(0);
        } else if (n == GCFContainer.MAP_OPTIONS_POSITION.id) {
            this.sds.log(10000000, 263828);
            mapInterface.sdsSetMapType(1);
        } else if (n == GCFContainer.MAP_OPTIONS_BIRDVIEW.id) {
            this.sds.log(10000000, 263829);
            mapInterface.sdsSetMapType(2);
        } else if (n == GCFContainer.MAP_OPTIONS_OVERVIEW.id) {
            this.sds.log(10000000, 263830);
            mapInterface.sdsSetMapType(3);
        } else if (n == GCFContainer.MAP_OPTIONS_DETAIL.id) {
            this.sds.log(10000000, 263831);
            mapInterface.sdsSetMapType(4);
        } else if (n == GCFContainer.MAP_OPTIONS_DAY.id) {
            this.sds.log(10000000, 263832);
            mapInterface.sdsSetMapColor(0);
        } else if (n == GCFContainer.MAP_OPTIONS_NIGHT.id) {
            this.sds.log(10000000, 263833);
            mapInterface.sdsSetMapColor(1);
        } else if (n == GCFContainer.MAP_OPTIONS_ZOOM_AUTOMATIC_ON.id) {
            this.sds.log(10000000, "processMapOptions: Setting automatic zoom (new version, like former crossing zoom)!");
            mapInterface.sdsSetSetupAutoZoom(0);
        } else if (n == GCFContainer.MAP_OPTIONS_ZOOM_OFF.id) {
            this.sds.log(10000000, 263835);
            mapInterface.sdsSetSetupAutoZoom(1);
        } else if (n == GCFContainer.MAP_OPTIONS_ZOOM_CROSSING_ON.id) {
            this.sds.log(10000000, 263836);
            mapInterface.sdsSetSetupAutoZoom(0);
        } else if (n == GCFContainer.MAP_OPTIONS_SPLIT_OFF.id) {
            this.sds.log(10000000, 263837);
            mapInterface.sdsSetSetupAdditionalInfos(3);
        } else if (n == GCFContainer.MAP_OPTIONS_SPLIT_ON.id) {
            this.sds.log(10000000, 263838);
            mapInterface.sdsSetSetupAdditionalInfos(0);
        } else if (n == GCFContainer.MAP_OPTIONS_DIRECTION_AUTOMATIC.id) {
            if (mapInterface.isOverviewMapActive()) {
                this.sds.log(10000000, "processMapOptions: Overview map active, NOT setting automatic direction!");
                gCFConst = GCFContainer.NAVI_RESULT_DISABLED;
            } else {
                this.sds.log(10000000, 263839);
                mapInterface.sdsSetSetupOrientation(2);
            }
        } else if (n == GCFContainer.MAP_OPTIONS_DIRECTION_DRIVING.id) {
            if (mapInterface.isOverviewMapActive()) {
                this.sds.log(10000000, "processMapOptions: Overview map active, NOT setting driving direction!");
                gCFConst = GCFContainer.NAVI_RESULT_DISABLED;
            } else {
                this.sds.log(10000000, 263840);
                mapInterface.sdsSetSetupOrientation(1);
            }
        } else if (n == GCFContainer.MAP_OPTIONS_DIRECTION_NORTH.id) {
            if (mapInterface.is3DMapActive() || mapInterface.isOverviewMapActive()) {
                this.sds.log(10000000, 263841);
                gCFConst = GCFContainer.NAVI_RESULT_DISABLED;
            } else {
                this.sds.log(10000000, 263842);
                mapInterface.sdsSetSetupOrientation(0);
            }
        } else {
            this.sds.log(10000, 263843, (long)n);
            gCFConst = GCFContainer.NAVI_RESULT_ERROR;
        }
        this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, gCFConst.id);
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
    }

    private void processMapZoom(String string) {
        GCFConst gCFConst = GCFContainer.NAVI_RESULT_OK;
        int n = GCFContainer.NAVI_MAP_ZOOM.getValue((String)string).id;
        MapInterface mapInterface = MapInterface.GetInstance();
        if (n == GCFContainer.NAVI_MAP_ZOOM_IN.id) {
            this.sds.log(10000000, 263844);
            mapInterface.sdsIncrementalZoom(-1);
        } else if (n == GCFContainer.NAVI_MAP_ZOOM_OUT.id) {
            this.sds.log(10000000, 263845);
            mapInterface.sdsIncrementalZoom(1);
        } else {
            this.sds.log(10000, 263846, (long)n);
            gCFConst = GCFContainer.NAVI_RESULT_ERROR;
        }
        this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, gCFConst.id);
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
    }

    private void processMapScaleSet(String string) {
        GCFConst gCFConst = GCFContainer.NAVI_RESULT_OK;
        int n = GCFContainer.NAVI_MAPSCALE.getInteger(string);
        int n2 = GCFContainer.NAVI_MAP_SCALEUNIT.getValue((String)string).id;
        MapInterface mapInterface = MapInterface.GetInstance();
        if (n2 == GCFContainer.NAVI_MAPSCALE_FEET.id) {
            this.sds.log(10000000, 263847);
            mapInterface.sdsSetZoomLevel(30.48f * (float)n);
        } else if (n2 == GCFContainer.NAVI_MAPSCALE_KM.id) {
            this.sds.log(10000000, 263848);
            mapInterface.sdsSetZoomLevel(100000.0f * (float)n);
        } else if (n2 == GCFContainer.NAVI_MAPSCALE_METER.id) {
            this.sds.log(10000000, 263849);
            mapInterface.sdsSetZoomLevel(100.0f * (float)n);
        } else if (n2 == GCFContainer.NAVI_MAPSCALE_MILE.id) {
            this.sds.log(10000000, 263850);
            mapInterface.sdsSetZoomLevel(160934.4f * (float)n);
        } else if (n2 == GCFContainer.NAVI_MAPSCALE_YARD.id) {
            this.sds.log(10000000, 263851);
            mapInterface.sdsSetZoomLevel(91.44f * (float)n);
        } else {
            this.sds.log(10000, 263852, (long)n2);
            gCFConst = GCFContainer.NAVI_RESULT_ERROR;
        }
        this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, gCFConst.id);
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
    }

    private GCFConst activateRouteOption(int n, boolean bl) {
        RouteListener routeListener = HMIListenerManager.getInstance().getRouteListener();
        if (n == GCFContainer.NAVI_ROUTE_FASTEST.id) {
            routeListener.setRouteCalculationType(0);
        } else if (n == GCFContainer.NAVI_ROUTE_MIXED.id) {
            routeListener.setRouteCalculationType(2);
        } else if (n == GCFContainer.NAVI_ROUTE_SHORTEST.id) {
            routeListener.setRouteCalculationType(1);
        } else if (n == GCFContainer.NAVI_ROUTE_TMC.id) {
            routeListener.setDynamic(bl);
        } else {
            this.sds.log(10000, 263853, (long)n);
            return GCFContainer.SDS_ERROR;
        }
        routeListener.commitOptions();
        return GCFContainer.SDS_OK;
    }

    private void processRouteModeCheck() {
        GCFConst gCFConst = !AddressInputScreenHelper.getInstance().isSingleDestinationMode() ? GCFContainer.TRUE : GCFContainer.FALSE;
        this.sdsRouteModeCheckResult(GCFContainer.NAVI_RESULT_OK, gCFConst);
    }

    private void processRouteOptionsSet(String string) {
        int n = GCFContainer.OPTION_ACTIVATED.getValue((String)string).id;
        int n2 = GCFContainer.ROUTE_OPTIONS.getValue((String)string).id;
        GCFConst gCFConst = this.activateRouteOption(n2, n == GCFContainer.TRUE.id);
        this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, gCFConst.id);
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
    }

    private void processScriptFileGet(String string) {
        int n = GCFContainer.DESTINATION_TYPE.getValue((String)string).id;
        int n2 = this.getNavDestType(n);
        String string2 = GCFContainer.FILE_NAME.getString(string);
        this.sds.log(10000000, 263854, (Object)string2, (long)n2);
        if (n2 == -1) {
            this.sds.log(10000, 263855);
            this.sdsScriptFileGetResult(1, string2);
            return;
        }
        this.sds.log(10000000, 263856);
        CommandList commandList = new CommandList(1);
        commandList.add(new SDSScriptFileGetCommand(n2, string2));
        commandList.execute("NaviSDSHandler.processScriptFileGet");
    }

    private void processState() {
        GCFConst gCFConst = GCFContainer.SDS_OK;
        if (!OperationManager.getInstance().isFullyOperable()) {
            gCFConst = GCFContainer.SDS_ERROR;
        }
        this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, gCFConst.id);
        this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
    }

    private void processPOIModeSet(String string) {
        GCFConst gCFConst = GCFContainer.POI_MODE.getValue(string);
        this.sds.log(10000000, 263857, (Object)gCFConst);
        if (gCFConst.id == GCFContainer.ON_ROUTE.id) {
            this.sds.log(100000, 263858);
            this.sdsPOIModeSetResult(GCFContainer.NAVI_RESULT_ERROR);
            return;
        }
        this.setNavPOIMode(gCFConst.id);
        int n = NaviSDSPOIHandler.poiModeToPOIInputType(this.poiMode);
        this.poiHandler.setPOIInputType(0);
        this.poiHandler.prepareScreenTransition(null);
        CommandList commandList = new CommandList(1);
        commandList.add(this.enterPOIContext(n));
        commandList.add(this.poiHandler.preparePOIModeSet(this.poiMode));
        commandList.add(new SDSSetPOIModeCommand(this.poiMode));
        commandList.execute("NaviSDSHandler.processPOIModeSet");
    }

    private void processPOIShortcutSet(String string) {
        GCFConst gCFConst = GCFContainer.POI_MODE.getValue(string);
        this.sds.log(10000000, 263859, (Object)gCFConst);
        this.setNavPOIMode(gCFConst.id);
        int n = NaviSDSPOIHandler.poiModeToPOIInputType(this.poiMode);
        if (this.poiMode != 0) {
            this.sds.log(10000, 263860, (long)this.poiMode);
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
            return;
        }
        int n2 = GCFContainer.POI_CATEGORY.getValue((String)string).id;
        int n3 = this.getNavPOICategory(n2);
        this.sds.log(10000000, 263861, (long)this.poiMode, (long)n3);
        if (n3 == -1) {
            this.sdsService.sendResult(this.sdsCallID, this.sdsCallNumber, GCFContainer.SDS_ERROR.id);
            this.sdsCallID = SDSCallContainer.NOT_FOUND.id;
            return;
        }
        this.poiHandler.setPOIInputType(1);
        this.poiHandler.updateShortcutCategory(n3);
        CommandList commandList = new CommandList(1);
        commandList.add(this.enterPOIContext(n));
        commandList.add(new SDSPOIShortcutSetCommand(this.poiMode, n3));
        commandList.execute("NaviSDSHandler.processPOIShortcutSet");
    }

    private void processPOITypeSet(String string) {
        String string2 = GCFContainer.POI_ATTRIBUTE_TYPE.getString(string);
        short s = (short)GCFContainer.INPUT_LEVEL.getInteger(string);
        int n = 4096;
        this.sds.log(10000000, 263862, (Object)string2, (long)s, 4096L);
        CommandList commandList = new CommandList(1);
        commandList.add(new SDSSetPOIAttributeCommand(4096, string2, s));
        commandList.execute("NaviSDSHandler.processPOITypeSet");
    }

    private void processPOIValueSet(String string) {
        String string2 = GCFContainer.POI_ATTRIBUTE_VALUE.getString(string);
        short s = (short)GCFContainer.INPUT_LEVEL.getInteger(string);
        int n = 4097;
        this.sds.log(10000000, 263863, (Object)string2, (long)s, 4097L);
        CommandList commandList = new CommandList(1);
        commandList.add(new SDSSetPOIAttributeCommand(4097, string2, s));
        commandList.execute("NaviSDSHandler.processPOIValueSet");
    }

    private void processVoiceGuidanceSet(String string) {
        int n = GCFContainer.NAVI_VOICEGUIDANCE.getValue((String)string).id;
        int n2 = this.getNavRouteGuidanceMode(n);
        this.sds.log(10000000, 263864, (long)n, (long)n2);
        HMIListenerManager.getInstance().getSetupListener().setGuidanceMode(n2, true);
        CommandList commandList = new CommandList(1);
        commandList.add(new RGSetRouteGuidanceMode(n2));
        commandList.execute("NaviSDSHandler.processVoiceGuidanceSet");
        this.sdsVoiceGuidanceSetResult(GCFContainer.NAVI_RESULT_OK);
    }

    private GCFConst getGCFResultType(int n) {
        switch (n) {
            case 1: {
                return GCFContainer.NAVI_RESULT_ERROR;
            }
            case 2: {
                return GCFContainer.NAVI_RESULT_NO_DVD;
            }
            case 3: {
                return GCFContainer.NAVI_RESULT_OK;
            }
            case 4: {
                return GCFContainer.NAVI_RESULT_TIMEOUT;
            }
        }
        this.sds.log(10000, 263865, (long)n);
        return null;
    }

    private GCFConst getGCFDestStatus(int n) {
        switch (n) {
            case 0: {
                return GCFContainer.DESTINATION_STATUS_AVAILABLE;
            }
            case 1: {
                return GCFContainer.DESTINATION_STATUS_NAVIGABLE;
            }
            case 2: {
                return GCFContainer.DESTINATION_STATUS_NOT_AVAILABLE;
            }
            case 4: {
                return GCFContainer.DESTINATION_STATUS_NOT_NAVIGABLE;
            }
        }
        this.sds.log(10000, 263866, (long)n);
        return GCFContainer.DESTINATION_STATUS_NOT_AVAILABLE;
    }

    private GCFConst getGCFFileType(int n) {
        switch (n) {
            case 0: {
                return GCFContainer.FILE_TYPE_SCL;
            }
            case 1: {
                return GCFContainer.FILE_TYPE_SCT;
            }
            case 2: {
                return GCFContainer.FILE_TYPE_SML;
            }
            case 3: {
                return GCFContainer.FILE_TYPE_TEF;
            }
            case 4: {
                return GCFContainer.FILE_TYPE_UNKNOWN;
            }
        }
        this.sds.log(10000, 263867, (long)n);
        return null;
    }

    private GCFConst getGCFDestDataType(int n) {
        switch (n) {
            case 0: {
                return GCFContainer.DESTINATION_DATA_TYPE_ALPHA_NUMERIC;
            }
            case 1: {
                return GCFContainer.DESTINATION_DATA_TYPE_NUMERIC;
            }
            case 2: {
                return GCFContainer.DESTINATION_DATA_TYPE_UNKNOWN;
            }
        }
        this.sds.log(10000, 263868, (long)n);
        return GCFContainer.DESTINATION_DATA_TYPE_UNKNOWN;
    }

    private GCFConst getGCFDestSet(int n) {
        switch (n) {
            case 0: {
                return GCFContainer.NAVI_DESTINATION_AMBIGUOUS;
            }
            case 2: {
                return GCFContainer.NAVI_DESTINATION_INVALID;
            }
            case 1: {
                return GCFContainer.NAVI_DESTINATION_NOT_AMBIGUOUS;
            }
        }
        this.sds.log(10000, 263869, (long)n);
        return GCFContainer.NAVI_DESTINATION_INVALID;
    }

    private GCFConst[] getGCFFileTypes(String[] stringArray) {
        if (stringArray == null) {
            this.sds.log(10000, 263870);
            return new GCFConst[0];
        }
        int n = stringArray.length;
        GCFConst[] gCFConstArray = new GCFConst[n];
        for (int i = 0; i < n; ++i) {
            String string = stringArray[i];
            if ("SCL".equals(string)) {
                gCFConstArray[i] = GCFContainer.FILE_TYPE_SCL;
                continue;
            }
            if ("SML".equals(string)) {
                gCFConstArray[i] = GCFContainer.FILE_TYPE_SML;
                continue;
            }
            if ("TEF".equals(string)) {
                gCFConstArray[i] = GCFContainer.FILE_TYPE_TEF;
                continue;
            }
            if ("SCT".equals(string)) {
                gCFConstArray[i] = GCFContainer.FILE_TYPE_SCT;
                continue;
            }
            this.sds.log(10000, 263871, (Object)string);
            gCFConstArray[i] = GCFContainer.FILE_TYPE_UNKNOWN;
        }
        return gCFConstArray;
    }

    private GCFConst getGCFFileStatusType(int n) {
        switch (n) {
            case 0: {
                return GCFContainer.FILE_STATUS_AVAILABLE;
            }
            case 1: {
                return GCFContainer.FILE_STATUS_PROVIDING_NOT_FINISHED;
            }
        }
        this.sds.log(10000, 263872, (long)n);
        return null;
    }

    private GCFConst getGCFGuidanceStatus() {
        if (DSIResponseContainer.getInstance().isRgActive()) {
            return GCFContainer.NAVI_GUIDANCE_STATUS_ACTIVE;
        }
        return GCFContainer.NAVI_GUIDANCE_STATUS_INACTIVE;
    }

    private GCFConst getGCFItemCheck(int n) {
        switch (n) {
            case 0: {
                return GCFContainer.ITEM_CHECK_AMBIGUOUS;
            }
            case 1: {
                return GCFContainer.ITEM_CHECK_HIERARCHICAL;
            }
            case 3: 
            case 4: {
                return GCFContainer.ITEM_CHECK_INVALID;
            }
            case 2: {
                return GCFContainer.ITEM_CHECK_NOT_AMBIGUOUS;
            }
        }
        this.sds.log(10000, 263873, (long)n);
        return GCFContainer.ITEM_CHECK_INVALID;
    }

    private int getNavCodingType(int n) {
        if (n == GCFContainer.CODING_BASE64.id) {
            return 0;
        }
        if (n == GCFContainer.CODING_HEX.id) {
            return 1;
        }
        this.sds.log(10000, 263874, (long)n);
        return -1;
    }

    private int getNavColumnType(int n) {
        if (n == GCFContainer.COLUMN_ORTHO.id) {
            return 0;
        }
        if (n == GCFContainer.COLUMN_ORTHO_PHONETICS.id) {
            return 1;
        }
        this.sds.log(10000, 263875, (long)n);
        return -1;
    }

    private int getNavFileType(int n) {
        if (n == GCFContainer.FILE_TYPE_SCL.id) {
            return 0;
        }
        if (n == GCFContainer.FILE_TYPE_SCT.id) {
            return 1;
        }
        if (n == GCFContainer.FILE_TYPE_SML.id) {
            return 2;
        }
        if (n == GCFContainer.FILE_TYPE_TEF.id) {
            return 3;
        }
        if (n == GCFContainer.FILE_TYPE_UNKNOWN.id) {
            return 4;
        }
        this.sds.log(10000, 263876, (long)n);
        return -1;
    }

    private int getNavInputMode(int n) {
        if (n == GCFContainer.FULL_WORD.id) {
            return 0;
        }
        if (n == GCFContainer.SPELLING.id) {
            return 1;
        }
        this.sds.log(10000, 263877, (long)n);
        return 1;
    }

    private int getNavDestType(int n) {
        if (n == GCFContainer.DESTINATION_TYPE_CENTER.id) {
            return 0;
        }
        if (n == GCFContainer.DESTINATION_TYPE_CITY.id) {
            return 1;
        }
        if (n == GCFContainer.DESTINATION_TYPE_COUNTRY.id) {
            return 2;
        }
        if (n == GCFContainer.DESTINATION_TYPE_HOUSENR.id) {
            return 3;
        }
        if (n == GCFContainer.DESTINATION_TYPE_INTERSECTION.id) {
            return 8;
        }
        if (n == GCFContainer.DESTINATION_TYPE_LAST_DEST.id) {
            return 4;
        }
        if (n == GCFContainer.DESTINATION_TYPE_POI_TYPE.id) {
            return 9;
        }
        if (n == GCFContainer.DESTINATION_TYPE_POI_VALUE.id) {
            return 10;
        }
        if (n == GCFContainer.DESTINATION_TYPE_STREET.id) {
            return 5;
        }
        if (n == GCFContainer.DESTINATION_TYPE_STREET_FOR_VICINITY.id) {
            return 11;
        }
        if (n == GCFContainer.DESTINATION_TYPE_ZIP.id) {
            return 6;
        }
        this.sds.log(10000, 263878, (long)n);
        return -1;
    }

    private void setNavPOIMode(int n) {
        if (n == GCFContainer.CURRENT_POSITION.id) {
            this.poiMode = 0;
        } else if (n == GCFContainer.NATIONWIDE.id) {
            this.poiMode = 1;
        } else if (n == GCFContainer.ON_ROUTE.id) {
            this.poiMode = 2;
        } else if (n == GCFContainer.OTHER_TOWN.id) {
            this.poiMode = 3;
        } else if (n == GCFContainer.POI_PHONE_NUMBER.id) {
            this.poiMode = 4;
        } else if (n == GCFContainer.POI_SHORTCUT.id) {
            this.poiMode = 5;
        } else if (n == GCFContainer.STOPOVER_POSITION.id) {
            this.poiMode = 6;
        } else if (n == GCFContainer.TARGET_POSITION.id) {
            this.poiMode = 7;
        } else {
            this.sds.log(10000, 263879, (long)n);
            this.poiMode = -1;
        }
    }

    private int getNavPOICategory(int n) {
        if (n == GCFContainer.AIRPORT.id) {
            return 0;
        }
        if (n == GCFContainer.AUDI_DEALER.id) {
            return 1;
        }
        if (n == GCFContainer.CAR_PARK.id) {
            return 2;
        }
        if (n == GCFContainer.GAS_STATION.id) {
            return 3;
        }
        if (n == GCFContainer.HOSPITAL.id) {
            return 4;
        }
        if (n == GCFContainer.HOTEL.id) {
            return 5;
        }
        if (n == GCFContainer.RESTAURANT.id) {
            return 6;
        }
        if (n == GCFContainer.SERVICE_AREA.id) {
            return 7;
        }
        if (n == GCFContainer.TRAIN_STATION.id) {
            return 8;
        }
        if (n == GCFContainer.ACCOMODATION_NAR.id) {
            return 9;
        }
        if (n == GCFContainer.ATM_NAR.id) {
            return 10;
        }
        if (n == GCFContainer.AUDIDEALER_NAR.id) {
            return 11;
        }
        if (n == GCFContainer.COFFEESHOP_NAR.id) {
            return 12;
        }
        if (n == GCFContainer.HOSPITAL_NAR.id) {
            return 13;
        }
        if (n == GCFContainer.PARKING_NAR.id) {
            return 14;
        }
        if (n == GCFContainer.PETROLSTATION_DIESEL_NAR.id) {
            return 15;
        }
        if (n == GCFContainer.PETROLSTATION_NAR.id) {
            return 16;
        }
        if (n == GCFContainer.POLICE_NAR.id) {
            return 17;
        }
        if (n == GCFContainer.RESTAURANT_NAR.id) {
            return 18;
        }
        this.sds.log(10000, 263880, (long)n);
        return -1;
    }

    private int getNavRouteGuidanceMode(int n) {
        if (n == GCFContainer.NAVI_VOICEGUIDANCE_COMPLETE.id) {
            return 1;
        }
        if (n == GCFContainer.NAVI_VOICEGUIDANCE_OFF.id) {
            return 2;
        }
        if (n == GCFContainer.NAVI_VOICEGUIDANCE_ON.id) {
            return 1;
        }
        if (n == GCFContainer.NAVI_VOICEGUIDANCE_REDUCED.id) {
            return 0;
        }
        this.sds.log(10000, 263881, (long)n);
        return 1;
    }

    private int getNavPLFMode() {
        this.sds.log(10000000, 263882, (long)this.gcfListMode);
        if (this.gcfListMode == GCFContainer.SYSTEM_LIST_MODE_NAVI.id) {
            return 0;
        }
        if (this.gcfListMode == GCFContainer.SYSTEM_LIST_MODE_POI.id) {
            return 1;
        }
        this.sds.log(10000, 263883, (long)this.gcfListMode);
        return 0;
    }

    public void updateSdsCallStatus(int n) {
        this.sds.log(10000000, 263884, (long)n);
        this.sdsResult = this.getGCFResultType(n);
    }

    public void updateSdsGuidanceSet(boolean bl) {
        if (this.sdsCallID != SDSCallContainer.NAVI_GUIDANCESET.id) {
            this.sds.log(10000000, 263885);
            return;
        }
        GCFConst gCFConst = GCFContainer.NAVI_RESULT_OK;
        if (bl) {
            this.sds.log(10000000, 263886);
            if (!this.startGuidance) {
                this.sds.log(10000000, 263887);
            }
        } else {
            this.sds.log(10000000, 263888);
            if (this.startGuidance) {
                this.sds.log(10000000, 263889);
            }
        }
        this.sdsGuidanceSetResult(gCFConst);
    }

    private void sdsAlternativeRouteCheckResult(boolean bl) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_MODE_CHECK_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.NAVI_ALTERNATIVE_ROUTE.appendObject(stringBuffer, new Boolean(bl));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsAlternativeRouteGetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_ROUTE_GET_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsAlternativeRouteSetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_ROUTE_SET_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsDemoModeCheckResult(boolean bl) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_MODE_CHECK_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.NAVI_DEMO_MODE.appendObject(stringBuffer, new Boolean(bl));
        this.sendResult(stringBuffer.toString());
    }

    public void sdsDestinationDataTypeGetResult(int n) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_DATA_TYPE_GET_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.DESTINATION_DATA_TYPE.appendObject(stringBuffer, this.getGCFDestDataType(n));
        this.sendResult(stringBuffer.toString());
    }

    public void sdsDestinationDeleteResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_DESTINATION_DELETE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    public void sdsDestinationGetResult(int n, int n2, String string, String string2) {
        this.sds.log(10000000, 263890, (Object)string, (Object)string2, (long)n2);
        GCFConst gCFConst = this.getGCFResultType(n);
        GCFConst gCFConst2 = this.getGCFDestStatus(n2);
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_DESTINATION_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.NAVI_DESTINATION_STATUS.appendObject(stringBuffer, gCFConst2);
        GCFContainer.NAVI_DESTINATION_VALUE.appendString(stringBuffer, GCFConst.escapeString(string));
        GCFContainer.NAVI_DESTINATION_PHONETIC.appendString(stringBuffer, GCFConst.escapeString(string2));
        this.sendResult(stringBuffer.toString());
    }

    public void sdsSetDestinationResult(String string, int n, int n2) {
        this.sds.log(10000000, 263891, (Object)string, (long)n, (long)n2);
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_DESTINATION_SET_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.NAVI_DESTINATION_SET.appendObject(stringBuffer, this.getGCFDestSet(n));
        GCFContainer.FILE_NAME.appendString(stringBuffer, this.convertWinPath(string));
        GCFContainer.FILE_SIZE.appendObject(stringBuffer, new Integer(n2));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsDestinationStatusResult(GCFConst gCFConst, GCFConst gCFConst2) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_DESTINATION_STATUS_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.NAVI_DESTINATION_STATUS.appendObject(stringBuffer, gCFConst2);
        this.sendResult(stringBuffer.toString());
    }

    public void sdsFileFromDBIDGetResult(String string, int n) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_FILE_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.FILE_NAME.appendString(stringBuffer, this.convertWinPath(string));
        GCFContainer.FILE_SIZE.appendObject(stringBuffer, new Integer(n));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsFileGetResult() {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_FILE_RESULT.appendObject(stringBuffer, this.sdsResult);
        this.sendResult(stringBuffer.toString());
    }

    public void sdsScriptFileGetResult(int n, String string) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_SCRIPT_FILE_GET_RESULT.appendObject(stringBuffer, this.getGCFResultType(n));
        GCFContainer.FILE_NAME.appendString(stringBuffer, this.convertWinPath(string));
        this.sendResult(stringBuffer.toString());
    }

    public void sdsFileInfoResult(String[] stringArray, String[] stringArray2, int n) {
        this.sds.log(10000000, 263892);
        if (stringArray2 != null && stringArray2.length > 0) {
            this.sds.log(10000000, 263893, (Object)stringArray2[0]);
        } else {
            this.sds.log(10000000, 263894);
        }
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_FILE_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.FILE_TYPE_LIST.appendObject(stringBuffer, GCFList.arrayToGCFListStr(this.getGCFFileTypes(stringArray)));
        GCFContainer.LANGUAGE_LIST.appendObject(stringBuffer, GCFList.strArrayToGCFListStr(stringArray2));
        GCFContainer.FILE_SIZE.appendObject(stringBuffer, new Integer(n));
        this.sendResult(stringBuffer.toString());
    }

    public void sdsFileStatusWaitResult(String string, int n, int n2, int n3) {
        this.poiHandler.storeSuperIconIndex(string, n3);
        if (this.sdsCallID == SDSCallContainer.NAVI_FILESTATUS.id) {
            this.sdsFileStatusResult(string, n, n2);
        } else if (this.sdsCallID == SDSCallContainer.NAVI_FILEWAIT.id) {
            this.sdsFileWaitResult(string, n2);
        } else {
            this.sds.log(10000, 263895, (Object)SDSCall.getName(this.sdsCallID));
        }
    }

    private void sdsFileStatusResult(String string, int n, int n2) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_FILE_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.FILE_NAME.appendString(stringBuffer, this.convertWinPath(string));
        GCFContainer.FILE_STATUS.appendObject(stringBuffer, this.getGCFFileStatusType(n));
        GCFContainer.FILE_TYPE.appendObject(stringBuffer, this.getGCFFileType(n2));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsFileWaitResult(String string, int n) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_FILE_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.FILE_NAME.appendString(stringBuffer, this.convertWinPath(string));
        GCFContainer.FILE_TYPE.appendObject(stringBuffer, this.getGCFFileType(n));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsGuidanceSetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_GUIDANCE_SET_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsGuidanceStatusResult(GCFConst gCFConst, GCFConst gCFConst2) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_GUIDANCE_STATUS_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.NAVI_GUIDANCE_STATUS.appendObject(stringBuffer, gCFConst2);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsInfoResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_INFO_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsInputCompletedResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_INPUT_COMPLETED_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsListIsEmptyResult(boolean bl, GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_LIST_IS_EMPTY_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.NAVI_LIST_AVAILABLE.appendObject(stringBuffer, bl ? GCFContainer.TRUE : GCFContainer.FALSE);
        this.sendResult(stringBuffer.toString());
    }

    public void sdsPOIModeSetResult() {
        this.sdsPOIModeSetResult(this.sdsResult);
    }

    private void sdsPOIModeSetResult(GCFConst gCFConst) {
        this.sds.log(10000000, 263896);
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_FILE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    public void sdsPOIShortcutSetResult(int n, int n2) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_POI_SHORTCUT_SET_RESULT.appendObject(stringBuffer, this.getGCFResultType(n));
        GCFContainer.ITEM_CHECK.appendObject(stringBuffer, this.getGCFItemCheck(n2));
        this.sendResult(stringBuffer.toString());
    }

    public void sdsPOITypeAndValueSetResult(int n) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_FILE_RESULT.appendObject(stringBuffer, this.sdsResult);
        GCFContainer.ITEM_CHECK.appendObject(stringBuffer, this.getGCFItemCheck(n));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsRouteModeCheckResult(GCFConst gCFConst, GCFConst gCFConst2) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_ROUTE_MODE_CHECK_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.ROUTE_MODE.appendObject(stringBuffer, gCFConst2);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsVoiceGuidanceSetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.NAVI_VOICEGUIDANCE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsAppSetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_APP_SET_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsListLineDataGetResult(GCFConst gCFConst, String string, int n) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_LIST_LINE_DATA_GET_RESULT.appendObject(stringBuffer, gCFConst);
        GCFContainer.LINE_TEXT.appendString(stringBuffer, GCFConst.escapeString(string));
        GCFContainer.LINE_INDEX.appendObject(stringBuffer, new Integer(n));
        this.sendResult(stringBuffer.toString());
    }

    private void sdsListShowResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_LIST_SHOW_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsListHideResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_LIST_HIDE_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private void sdsVideoSetResult(GCFConst gCFConst) {
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_VIDEO_SET_RESULT.appendObject(stringBuffer, gCFConst);
        this.sendResult(stringBuffer.toString());
    }

    private String convertWinPath(String string) {
        String string2 = string;
        this.sds.log(10000000, 263897, (Object)string2);
        if (string2 == null || string2.equals("")) {
            this.sds.log(10000000, 263898);
            return "";
        }
        if (string2.startsWith(":")) {
            string2 = "D" + string2;
        }
        StringBuffer stringBuffer = new StringBuffer();
        int n = string2.length();
        for (int i = 0; i < n - 1; ++i) {
            char c = string2.charAt(i);
            stringBuffer.append(c);
            if (!(c != '\\' || string2.charAt(i + 1) == '\\')) {
                stringBuffer.append(c);
            }
        }
        stringBuffer.append(string2.substring(n - 1));
        this.sds.log(10000000, 263899, (Object)stringBuffer.toString());
        return stringBuffer.toString();
    }

    private String unconvertWinPath(String string) {
        String string2 = string;
        if (string2 == null || string2.equals("")) {
            this.sds.log(10000, 263900);
            return "";
        }
        StringBuffer stringBuffer = new StringBuffer();
        int n = string2.length();
        for (int i = 0; i < n - 1; ++i) {
            char c = string2.charAt(i);
            if (!(c == '\\' && string2.charAt(i + 1) == '\\')) {
                stringBuffer.append(c);
            }
        }
        stringBuffer.append(string2.substring(n - 1));
        return stringBuffer.toString();
    }

    public boolean isSDSActive() {
        this.sds.log(10000000, 263901, this.sdsActive);
        return this.sdsActive;
    }

    boolean isListLineDataRequired() {
        this.sds.log(10000000, 263902, (long)this.sdsCallID);
        return this.sdsCallID == SDSCallContainer.SYSTEM_LISTLINEDATAGET.id;
    }

    public boolean triggerEntrySelected() {
        this.sds.log(10000000, 263903, this.sdsActive);
        if (this.sdsActive) {
            if (this.sdsService.getActiveCommandID() == SDSCallContainer.SYSTEM_LISTLINESET.id) {
                this.sds.log(10000000, 263904);
                return false;
            }
            this.sds.log(10000000, 263905);
            this.entrySelected();
            return true;
        }
        this.sds.log(10000000, 263906);
        return false;
    }

    public synchronized void setLoadingDestination(boolean bl) {
        this.sds.log(10000000, "setLoadingDestination: called (sdsActive: %1, loading: %2)", this.sdsActive, bl);
        this.loadingDestination = bl;
        if (this.sdsActive && !bl && this.sdsCallID == SDSCallContainer.NAVI_INPUTCOMPLETED.id) {
            this.sds.log(10000000, "setLoadingDestination: loading finished on active NAVI_INPUTCOMPLETED!");
            this.processInputCompleted();
        }
    }

    public void adbChanged() {
        this.sds.log(10000000, 263907);
        this.sdsService.sendSDSEvent(GCFContainer.ADB_CHANGED.id);
    }

    public void entrySelected() {
        this.sds.log(10000000, 263908);
        this.sdsService.sendSDSEvent(GCFContainer.SELECT.id);
    }

    public void pauseSDS() {
        this.sds.log(10000000, 263909);
        try {
            this.sdsService.sendSDSEvent(GCFContainer.PAUSE.id, GCFContainer.SYSTEM_VIDEO_NAVI.id);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 263910);
        }
    }

    public void resumeSDS(boolean bl) {
        this.sds.log(10000000, 263911, bl);
        try {
            this.sdsService.sendSDSResumeEvent(GCFContainer.SYSTEM_VIDEO_NAVI.id, bl);
        }
        catch (NullPointerException nullPointerException) {
            this.sds.log(10000, 263912);
        }
    }

    public void silentAbort() {
        this.sds.log(10000000, 263913);
        if (this.sdsService == null) {
            this.sds.log(10000, 263914);
            return;
        }
        this.sdsService.abortSDSSession(true);
    }

    private CommandList enterPOIContext(final int poiInputType) {
        this.sds.log(10000000, 263915, (long)poiInputType);
        this.sdsAddressInputActive = true;
        CommandList commandList = new CommandList(1);
        commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
        commandList.add(new Command("enterPOIContext"){

            public void execute() {
                Command.logChannel.log(10000000, "enterPOIContextCommand.execute()");
                POIContext pOIContext = POIContextManager.getInstance().contextEntered(2);
                pOIContext.reset();
                pOIContext.setPOIInputType(poiInputType, null);
                this.getCommandList().commandFinished();
            }
        });
        return commandList;
    }

    public void setAddressbookDestination(Location location) {
        this.sds.log(10000000, 263916, this.sdsAddressInputActive, (Object)location);
        this.sdsAddressInputActive = true;
        CommandList commandList = new CommandList(1);
        commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
        commandList.add(new LISetCurrentLDCommand(location));
        commandList.execute("NaviSDSHandler#setAddressbookDestination");
    }
}

