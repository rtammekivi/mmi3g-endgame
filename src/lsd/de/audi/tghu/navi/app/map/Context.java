/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapConsts;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.map.RouteCalculationHandler;
import de.audi.tghu.navi.app.map.RouteInfo;
import de.audi.tghu.navi.app.map.TopDest;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.Util;
import java.util.ArrayList;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.mapviewer.CPAvailableRoute;
import org.dsi.ifc.mapviewer.CPMapFlag;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.mapviewer.RouteBrowserInfo;
import org.dsi.ifc.mapviewer.ViewPort;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.RgRouteCostChangeInformation;
import org.dsi.ifc.navigation.SegmentID;
import org.dsi.ifc.tmc.TmcMessageExt;

public class Context
implements MapConsts {
    private static boolean sReady = false;
    private static short sCurrentViewIndex = 0;
    private static int sCurrentViewType = -1;
    private static boolean sDayNightView = false;
    private static short[] sViewConfiguredList = null;
    private static CPRect[] sViewScreenViewPort = null;
    private static boolean[] sViewVisible = null;
    private static boolean[] sViewFreeze = null;
    private static float[] sZoomList = null;
    private static int sZoomListIndex = -1;
    private static short sMapRotation = 0;
    private static CPNavLocationWgs84 sMapPosition = null;
    private static int sMapOrientation = -1;
    private static CPPoint sCarPosition = null;
    private static boolean sTmcVisible = false;
    private static PoiTypeVisibility[] sPoiVisible = null;
    private static CPPosInfo sSelectedPoi = null;
    private static boolean sAutoZoom = false;
    private static boolean sManoeuvreZoom = false;
    private static int sZoomEngineState = -1;
    private static float sRecommendedZoom = -1.0f;
    private static short[] sManoeuvreViewsAvailable = null;
    private static int sManoeuvreViewActive = -1;
    private static int sType3D = -1;
    private static long sNumberOfPOIs = -1L;
    private static Location sLocDescription = null;
    private static CPPosInfo[] sInfoList = null;
    private static RouteBrowserInfo sRBInfoOfSelectedSegments = null;
    private static boolean sPOIContainerUnpacked = false;
    private static long[] sFlags = null;
    private static float sAspectRatio = 0.0f;
    private static int sMapMode = -1;
    private static boolean sSpeedAndFlowVisible = false;
    private static CPAvailableRoute[] sAvailableRoutes = null;
    private static ViewPort sViewPort = null;
    private static int sRgRouteCalculationState = 0;
    private static int sDistanceToNextManeuver = 0;
    private static int sSetupDayNightView = 2;
    private static int sSetupOrientation = 2;
    private static int sSetupMapType;
    private static int sSetupAutoZoom;
    private static int sSetupAdditionalInfos;
    private static boolean sSetupTMCSymbols;
    private static boolean sSetup3DLandmarks;
    private static boolean sSetup3DBuildings;
    private static boolean sSetupTopBusiness;
    private static boolean sSetupTopPrivate;
    private static PoiTypeVisibility[] sSetupPoiVisible;
    private static boolean sPoiTypeVisibilityDirty;
    private static boolean sRCCIEnabled;
    private static int sSavedZoomListIndex;
    private static TmcMessageExt sTmcMessage;
    private static int sJoystickDir;
    private static int sActiveInfoListIndex;
    private static TopDest[] sTopDest;
    private static boolean sSwitchbackToOverviewMap;
    private static boolean sSwitchbackToDetailMap;
    private static boolean sSwitchbackToDestinationMap;
    private static boolean sCarIsMoving;
    private static int sExternLightActive;
    private static PosPosition sPosition;
    private static RgRouteCostChangeInformation sRgRouteCostChangeInformation;
    private static TmcMessageExt[] sTMCMessageAhead;
    private static boolean sRGActive;
    private static boolean[] sRequestedVisibility;
    private static boolean[] sRequestedFreeze;
    private static int sRequestedZoomListIndex;
    private static int sRequestedViewType;
    private static long sPOIConatinerId;
    private static ADBEntry[] sADBEntry;
    private static LogChannel sLogChannel;
    private static boolean sBasic;
    private static boolean sSDSDialogActive;
    private static Location sEnterInMapLocation;
    private static Location sTransformedCrosshairLocation;
    private static Location sStartPositionForDemoMode;
    private static int sNumberOfDestinations;
    private static int sAutoZoomIndex;
    private static int sManoeuvreZoomIndex;
    private static int sUserZoomIndex;
    private static CalculatedRouteListElement[] sCalculatedRouteListElement;
    private static SegmentID[] sCurrentSegmentIdList;
    private static boolean sAltRoutesInProgress;
    private static int sFrozenLevel;
    private static int[] sSDSZoomLevelIndexes;
    protected static short sActiveView;
    protected static boolean sShowTMC;
    protected static InvisibleTimer sInvisibleTimer;
    protected static int sRequestedManoeuvreViewDisplayContext;
    protected static boolean sRouteCalculationActive;
    protected static boolean sManoeuvreZoomDisabledWithReturn;

    Context() {
        if (Context.sLogChannel == null) {
            Context.sLogChannel = Framework.getLogChannel("App.Map.Main");
        }
        if (Context.sInvisibleTimer == null) {
            Context.sInvisibleTimer = new InvisibleTimer();
        }
        Context.sBasic = Util.isBasic();
        Context.sSetupMapType = (Context.sBasic ? 1 : 2);
        Context.sSetupAdditionalInfos = (Context.sBasic ? 3 : 0);
    }

    void enter() {
    }

    void exit() {
    }

    void navigationEntered() {
        if (sRouteCalculationActive) {
            sLogChannel.log((int)10000000, (String)"Context#navigationEntered(): Route calculation was active");
            if (RouteCalculationHandler.GetInstance().getMatchingRoutesFound()) {
                sLogChannel.log((int)10000000, (String)"Context#navigationEntered(): ...and match already found");
                Context context = Map.GetInstance().getActiveContext();
                if (context.getAltRoutesInProgress()) {
                    sLogChannel.log((int)10000000, (String)"Context#navigationEntered(): ...and alt. routes active; switching to cAltRoutesSelection");
                    NaviInterface.GetInstance().hideRouteCalculationScreen();
                    Map.GetInstance().switchToContext((int)6);
                } else {
                    sLogChannel.log((int)10000000, (String)"Context#navigationEntered(): ...no alt. routes active, switching to normal map");
                    NaviInterface.GetInstance().hideRouteCalculationScreen();
                    Map.GetInstance().switchToAShownContext();
                }
            } else {
                sLogChannel.log((int)10000000, (String)"Context#navigationEntered(): ...and no match found");
                Map.GetInstance().switchToContext((int)5);
            }
            sRouteCalculationActive = false;
        }
    }

    void abortAltRouteSelection() {
        RouteCalculationHandler.GetInstance().cancelTimer();
        sAltRoutesInProgress = false;
    }

    void enterNavSetup() {
        Map.GetInstance().switchToContext((int)4);
    }

    void exitNavSetup() {
        Map.GetInstance().switchToContext((int)3);
    }

    void enterMapScreen() {
    }

    void exitMapScreen() {
        sRouteCalculationActive = false;
    }

    void startCalculatedRoute() {
    }

    boolean getMapReady() {
        return sReady;
    }

    short getCurrentViewIndex() {
        return sCurrentViewIndex;
    }

    int getCurrentViewType() {
        return sCurrentViewType;
    }

    boolean getDayNightView() {
        return sDayNightView;
    }

    short[] getViewConfiguredList() {
        return sViewConfiguredList;
    }

    CPRect[] getViewScreenViewPort() {
        return sViewScreenViewPort;
    }

    boolean[] getViewVisible() {
        return sViewVisible;
    }

    boolean[] getViewFreeze() {
        return sViewFreeze;
    }

    float[] getZoomList() {
        return sZoomList;
    }

    int getZoomListIndex() {
        return sZoomListIndex;
    }

    short getMapRotation() {
        return sMapRotation;
    }

    CPNavLocationWgs84 getMapPosition() {
        return sMapPosition;
    }

    int getMapOrientation() {
        return sMapOrientation;
    }

    CPPoint getCarPosition() {
        return sCarPosition;
    }

    boolean getTmcVisible() {
        return sTmcVisible;
    }

    PoiTypeVisibility[] getPoiVisible() {
        return sPoiVisible;
    }

    CPPosInfo getSelectedPoi() {
        return sSelectedPoi;
    }

    boolean getAutoZoom() {
        return sAutoZoom;
    }

    boolean getManoeuvreZoom() {
        return sManoeuvreZoom;
    }

    int getZoomEngineState() {
        return sZoomEngineState;
    }

    float getRecommendedZoom() {
        return sRecommendedZoom;
    }

    int getAutoZoomIndex() {
        return sAutoZoomIndex;
    }

    int getManoeuvreZoomIndex() {
        return sManoeuvreZoomIndex;
    }

    int getUserZoomIndex() {
        return sUserZoomIndex;
    }

    void setUserZoomIndex(int n) {
        sUserZoomIndex = n;
    }

    short[] getManoeuvreViewsAvailable() {
        return sManoeuvreViewsAvailable;
    }

    int getManoeuvreViewActive() {
        return sManoeuvreViewActive;
    }

    int getType3D() {
        return sType3D;
    }

    long getNumberOfPOIs() {
        return sNumberOfPOIs;
    }

    Location getLocDescription() {
        return sLocDescription;
    }

    CPPosInfo[] getInfoList() {
        return sInfoList;
    }

    RouteBrowserInfo getRBInfoOfSelectedSegments() {
        return sRBInfoOfSelectedSegments;
    }

    boolean getPOIContainerUnpacked() {
        return sPOIContainerUnpacked;
    }

    float getAspectRatio() {
        return sAspectRatio;
    }

    int getMapMode() {
        return sMapMode;
    }

    long[] getConfiguredFlags() {
        return sFlags;
    }

    TmcMessageExt getTmcMessage() {
        return sTmcMessage;
    }

    boolean getSpeedAndFlowVisible() {
        return sSpeedAndFlowVisible;
    }

    CPAvailableRoute[] getAvailableRoutes() {
        return sAvailableRoutes;
    }

    ViewPort getViewPort() {
        return sViewPort;
    }

    boolean getAutomaticRouteDiversion() {
        return sRCCIEnabled;
    }

    CalculatedRouteListElement[] getCalculatedRouteListElement() {
        return sCalculatedRouteListElement;
    }

    SegmentID[] getCurrentSegmentIdList() {
        return sCurrentSegmentIdList;
    }

    boolean getAltRoutesInProgress() {
        return sAltRoutesInProgress;
    }

    int getRgRouteCalculationState() {
        return sRgRouteCalculationState;
    }

    void updateReady(boolean bl) {
        sReady = bl;
    }

    void updateCurrentViewIndex(short s) {
        sCurrentViewIndex = s;
    }

    void updateCurrentViewType(int n) {
        sCurrentViewType = n;
    }

    void updateDayNightView(boolean bl) {
        sDayNightView = bl;
    }

    void updateViewConfiguredList(short[] sArray) {
        sViewConfiguredList = sArray;
    }

    void updateViewScreenViewPort(CPRect[] cPRectArray) {
        sViewScreenViewPort = cPRectArray;
    }

    void updateViewVisible(boolean[] blArray) {
        sViewVisible = blArray;
    }

    void updateViewFreeze(boolean[] blArray) {
        sViewFreeze = blArray;
        if (!sViewFreeze[this.getCurrentViewIndex()]) {
            NaviInterface.GetInstance().updateMapFreeze((boolean)false);
        }
    }

    void updateZoomList(float[] fArray) {
        sZoomList = fArray;
        sSDSZoomLevelIndexes = null;
        GUIInterface.GetInstance().setMagnificationLimits((int)0, (int)(sZoomList.length - 1));
        int n = this.getZoomListIndex();
        if (n < 0) {
            n = 0;
        }
        if (n >= sZoomList.length) {
            n = sZoomList.length - 1;
        }
        GUIInterface.GetInstance().setMagnification((int)n);
    }

    void updateZoomListIndex(int n) {
        sZoomListIndex = n;
    }

    void updateMapRotation(short s) {
        sMapRotation = s;
    }

    void updateMapPosition(CPNavLocationWgs84 cPNavLocationWgs84) {
        sMapPosition = cPNavLocationWgs84;
    }

    void updateMapOrientation(int n) {
        sMapOrientation = n;
    }

    void updateCarPosition(CPPoint cPPoint) {
        sCarPosition = cPPoint;
    }

    void updateTmcVisible(boolean bl) {
        sTmcVisible = bl;
    }

    void updatePoiVisible(PoiTypeVisibility[] poiTypeVisibilityArray) {
        sPoiVisible = poiTypeVisibilityArray;
    }

    void updateSelectedPoi(CPPosInfo cPPosInfo) {
        sSelectedPoi = cPPosInfo;
    }

    void updateAutoZoomEnabled(boolean bl) {
        sAutoZoom = bl;
    }

    void updateManoeuvreZoomEnabled(boolean bl) {
        sManoeuvreZoom = bl;
    }

    void updateZoomEngineState(int n) {
        sZoomEngineState = n;
    }

    void updateRecommendedZoom(float f) {
        this.getLogChannel().log((int)1000000, (String)"Context#updateRecommendedZoom() - recommended zoom = %1 m", (long)((long)((int)((double)f + 0.5))));
        sRecommendedZoom = f;
        if (sZoomEngineState == 2) {
            this.getLogChannel().log((int)1000000, (int)263114);
            sAutoZoomIndex = this.retriveZoomListIndex((float)f);
        }
        else {
            if (sZoomEngineState == 3) {
                this.getLogChannel().log((int)1000000, (int)263115);
                sManoeuvreZoomIndex = this.retriveZoomListIndex((float)f);
            }
        }
    }

    void clearManoeuvreZoomIndex() {
        sManoeuvreZoomIndex = -1;
    }

    void updateManoeuvreViewsAvailable(short[] sArray) {
        sManoeuvreViewsAvailable = sArray;
    }

    void updateManoeuvreViewActive(int n) {
        sManoeuvreViewActive = n;
    }

    void updateType3D(int n) {
        sType3D = n;
    }

    void updateNumberOfPOIs(long l) {
        sNumberOfPOIs = l;
    }

    void updateLocationDescription(Location location) {
        sLocDescription = location;
    }

    void updateInfoForPosition(CPPosInfo[] cPPosInfoArray) {
        sInfoList = cPPosInfoArray;
    }

    void updateRBInfoOfSelectedSegments(RouteBrowserInfo routeBrowserInfo) {
        sRBInfoOfSelectedSegments = routeBrowserInfo;
    }

    void unpackPOIContainerResult(boolean bl) {
        sPOIContainerUnpacked = bl;
    }

    void configureFlags(long[] lArray) {
        sFlags = lArray;
    }

    void showLandmark(float f) {
        sAspectRatio = f;
    }

    void updateRgRouteCostChangeInformation(RgRouteCostChangeInformation rgRouteCostChangeInformation) {
    }

    void updateTmcMessagesAhead(TmcMessageExt[] tmcMessageExtArray) {
        sTMCMessageAhead = tmcMessageExtArray;
    }

    void updateRgActive(boolean bl) {
        sRGActive = bl;
        if (bl) {
            sNumberOfDestinations = NaviInterface.GetInstance().getRouteListLength();
        }
        MVRequest.GetInstance().manoeuvreZoomEnable((boolean)bl);
    }

    void updateMapMode(int n) {
        sMapMode = n;
    }

    void joystick(int n, int n2) {
        sJoystickDir = n2;
    }

    void itemReleased(int n, int n2) {
    }

    void itemFocused(int n, int n2) {
    }

    void itemSelected(int n, int n2) {
        boolean bl = false;
        switch (n) {
            case 40531: {
                this.setSetupDayNightView((int)n2, (boolean)true);
                bl = true;
                break;
            }
            case 40534: {
                this.setSetupOrientation((int)n2, (boolean)true);
                bl = true;
                break;
            }
            case 40538: {
                int n3 = n2;
                if (n3 > 1) {
                    ++n3;
                }
                this.setSetupMapType((int)n3, (boolean)true);
                bl = true;
                break;
            }
            case 40537: {
                this.setSetupMapType((int)n2, (boolean)true);
                bl = true;
                break;
            }
            case 40557: {
                this.setSetupAutoZoom((int)n2, (boolean)true);
                bl = true;
                break;
            }
            case 40529: {
                this.setSetupAdditionalInfos((int)n2, (boolean)true);
                bl = true;
                break;
            }
            case 32: {
                this.getLogChannel().log((int)10000000, (String)"Context#itemSelected(): NAV_MAP_DISPLAY_CONTROLLER_CHOICE, itemID = %1", (long)((long)n2));
                if (!(sActiveView >= 0)) {
                    MVRequest.GetInstance().hideManoeuvreView();
                }
                break;
            }
            default:
        }
        if (bl) {
            GUIInterface.GetInstance().updateChoiceValue((int)n, (int)n2);
            FunctionCounter.getInstance().incCounter((int)25);
        }
    }

    void keyPressed(int n) {
    }

    void keyReleased(int n) {
    }

    void keyTyped(int n) {
    }

    void increment(int n, int n2) {
    }

    int getSetupDayNightView() {
        return sSetupDayNightView;
    }

    void setSetupDayNightView(int n, boolean bl) {
        sSetupDayNightView = n;
        NaviInterface.GetInstance().getNaviModelBank().navSetupMapColorChoice.setValue((int)sSetupDayNightView);
        if (bl) {
            Map.GetInstance().saveInt((int)sSetupDayNightView, StorageNaviKeys.PATH_S_MC);
            this.getLogChannel().log((int)1000000, (int)263116, (long)((long)sSetupDayNightView));
        }
    }

    int getSetupOrientation() {
        return sSetupOrientation;
    }

    void setSetupOrientation(int n, boolean bl) {
        sSetupOrientation = n;
        NaviInterface.GetInstance().getNaviModelBank().navSetupMapOrientationChoice.setValue((int)sSetupOrientation);
        if (bl) {
            Map.GetInstance().saveInt((int)sSetupOrientation, StorageNaviKeys.PATH_S_OR);
            this.getLogChannel().log((int)1000000, (int)263117, (long)((long)sSetupOrientation));
        }
    }

    protected boolean enableDisableOrientation() {
        boolean bl = true;
        if (this.getSetupMapType() == 2) {
            bl = false;
        }
        GUIInterface.GetInstance().enableOrientation((boolean)bl);
        return bl;
    }

    protected void activateOrientationAccordingToSetup() {
        boolean bl = this.enableDisableOrientation();
        if (bl) {
            switch (this.getSetupOrientation()) {
                case 1: {
                    MVRequest.GetInstance().setOrientation(0);
                    break;
                }
                case 0: {
                    MVRequest.GetInstance().setOrientation(2);
                    break;
                }
                default:
            }
        }
    }

    int getSetupMapType() {
        return sSetupMapType;
    }

    void setSetupMapType(int n, boolean bl) {
        sSetupMapType = n;
        NaviInterface.GetInstance().getNaviModelBank().navSetupMapTypeChoice.setValue((int)sSetupMapType);
        if (sSetupMapType > 1) {
            NaviInterface.GetInstance().getNaviModelBank().navSetupMapTypeBasicChoice.setValue((int)(sSetupMapType - 1));
        } else {
            NaviInterface.GetInstance().getNaviModelBank().navSetupMapTypeBasicChoice.setValue((int)sSetupMapType);
        }
        if (sSetupMapType == 2 || sSetupMapType == 0 || sSetupMapType == 3) {
            NaviInterface.GetInstance().getNaviModelBank().navSetupMapOrientationChoice.setStatus((int)0);
        } else {
            NaviInterface.GetInstance().getNaviModelBank().navSetupMapOrientationChoice.setStatus((int)1);
        }
        if (bl) {
            Map.GetInstance().saveInt((int)sSetupMapType, StorageNaviKeys.PATH_S_MM);
            this.getLogChannel().log((int)1000000, (int)263118, (long)((long)sSetupMapType));
        }
    }

    int getSetupAutoZoom() {
        return sSetupAutoZoom;
    }

    void setSetupAutoZoom(int n, boolean bl) {
        sSetupAutoZoom = n;
        NaviInterface.GetInstance().getNaviModelBank().navSetupZoomChoice.setValue((int)sSetupAutoZoom);
        if (bl) {
            Map.GetInstance().saveInt((int)sSetupAutoZoom, StorageNaviKeys.PATH_S_AZ);
            this.getLogChannel().log((int)1000000, (int)263119, (long)((long)sSetupAutoZoom));
        }
    }

    int getSetupAdditionalInfos() {
        return sSetupAdditionalInfos;
    }

    void setSetupAdditionalInfos(int n, boolean bl) {
        sSetupAdditionalInfos = n;
        NaviInterface.GetInstance().getNaviModelBank().navSetupMainAddInfosChoice.setValue((int)sSetupAdditionalInfos);
        if (bl) {
            Map.GetInstance().saveInt((int)sSetupAdditionalInfos, StorageNaviKeys.PATH_S_AI);
            this.getLogChannel().log((int)1000000, (int)263120, (long)((long)sSetupAdditionalInfos));
        }
        boolean bl2 = n == 1 || n == 0;
        NaviInterface.GetInstance().enablePOIOnRoute((boolean)bl2);
    }

    boolean getSetupTMCSymbols() {
        return sSetupTMCSymbols;
    }

    void setSetupTMCSymbols(boolean bl, boolean bl2) {
        sSetupTMCSymbols = bl;
        if (bl2) {
            Map.GetInstance().saveBoolean((boolean)sSetupTMCSymbols, StorageNaviKeys.PATH_S_TMC);
            this.getLogChannel().log((int)1000000, (int)263121, (boolean)sSetupTMCSymbols);
        }
    }

    boolean getSetup3DLandmarks() {
        return sSetup3DLandmarks;
    }

    void setSetup3DLandmarks(boolean bl, boolean bl2) {
        sSetup3DLandmarks = bl;
        if (bl2) {
            Map.GetInstance().saveBoolean((boolean)sSetup3DLandmarks, StorageNaviKeys.PATH_S_3DI);
            this.getLogChannel().log((int)1000000, (int)263122, (boolean)sSetup3DLandmarks);
        }
    }

    boolean getSetup3DBuildings() {
        return sSetup3DBuildings;
    }

    void setSetup3DBuildings(boolean bl, boolean bl2) {
        sSetup3DBuildings = bl;
        if (bl2) {
            Map.GetInstance().saveBoolean((boolean)sSetup3DBuildings, StorageNaviKeys.PATH_S_3DB);
            this.getLogChannel().log((int)1000000, (int)263123, (boolean)sSetup3DBuildings);
        }
    }

    boolean getSetupTopBusiness() {
        return sSetupTopBusiness;
    }

    void setSetupTopBusiness(boolean bl, boolean bl2) {
        sSetupTopBusiness = bl;
        if (bl2) {
            Map.GetInstance().saveBoolean((boolean)sSetupTopBusiness, StorageNaviKeys.PATH_S_TOPB);
            this.getLogChannel().log((int)1000000, (int)263124, (boolean)sSetupTopBusiness);
        }
    }

    boolean getSetupTopPrivate() {
        return sSetupTopPrivate;
    }

    void setSetupTopPrivate(boolean bl, boolean bl2) {
        sSetupTopPrivate = bl;
        if (bl2) {
            Map.GetInstance().saveBoolean((boolean)sSetupTopPrivate, StorageNaviKeys.PATH_S_TOPP);
            this.getLogChannel().log((int)1000000, (int)263125, (boolean)sSetupTopPrivate);
        }
    }

    boolean getPoiTypeVisibilityDirty() {
        return sPoiTypeVisibilityDirty;
    }

    void setPoiTypeVisibilityDirty(boolean bl) {
        sPoiTypeVisibilityDirty = bl;
    }

    PoiTypeVisibility[] getSetupPoiVisible() {
        return sSetupPoiVisible;
    }

    void setSetupPoiVisible(PoiTypeVisibility[] poiTypeVisibilityArray, boolean bl) {
        sSetupPoiVisible = poiTypeVisibilityArray;
        if (bl) {
            Map.GetInstance().savePoiTypeVisibilityArray(sSetupPoiVisible, StorageNaviKeys.PATH_S_POI, StorageNaviKeys.PATH_S_POI2);
        }
    }

    void allocateRequestVisibility(boolean[] blArray) {
        if (sRequestedVisibility == null) {
            sRequestedVisibility = new boolean[blArray.length];
            int n = 0;
            while (n < blArray.length) {
                Context.sRequestedVisibility[n] = blArray[n];
                ++n;
            }
        }
    }

    void setRequestedVisibility(short s, boolean bl) {
        Context.sRequestedVisibility[s] = bl;
    }

    boolean getRequestedVisibility(short s) {
        return sRequestedVisibility[s];
    }

    void allocateRequestFreeze(boolean[] blArray) {
        if (sRequestedFreeze == null) {
            sRequestedFreeze = new boolean[blArray.length];
            int n = 0;
            while (n < blArray.length) {
                Context.sRequestedFreeze[n] = blArray[n];
                ++n;
            }
        }
    }

    void setRequestedFreeze(short s, boolean bl) {
        Context.sRequestedFreeze[s] = bl;
        if (bl == true) {
            NaviInterface.GetInstance().updateMapFreeze((boolean)true);
        }
    }

    boolean getRequestedFreeze(short s) {
        return sRequestedFreeze[s];
    }

    void setRequestedZoomListIndex(int n) {
        sRequestedZoomListIndex = n;
    }

    int getRequestedZoomListIndex() {
        return sRequestedZoomListIndex;
    }

    void setRequestedViewType(int n) {
        sRequestedViewType = n;
    }

    int getRequestedViewType() {
        return sRequestedViewType;
    }

    int getSavedZoomListIndex() {
        return sSavedZoomListIndex;
    }

    void setSavedZoomListIndex(int n, boolean bl) {
        sSavedZoomListIndex = n;
        if (bl) {
            Map.GetInstance().saveInt((int)sSavedZoomListIndex, StorageNaviKeys.PATH_MAP_ZOOM);
            this.getLogChannel().log((int)1000000, (int)263126, (long)((long)sSavedZoomListIndex));
        }
    }

    void abortRouteCalculation() {
    }

    void setSelectingAltRoutesInProgress(boolean bl) {
        sAltRoutesInProgress = bl;
    }

    void setBlockInRouteInProgress(boolean bl) {
        Map.GetInstance().forceContext((int)(bl ? 22 : -1));
    }

    void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray) {
        sCalculatedRouteListElement = calculatedRouteListElementArray;
        RouteCalculationHandler.GetInstance().updateRgCalculatedRoutes(calculatedRouteListElementArray);
    }

    void updateRgRouteCalculationState(int n) {
        sRgRouteCalculationState = n;
    }

    public void updateCurrentSegmentIdList(SegmentID[] segmentIDArray) {
        sCurrentSegmentIdList = segmentIDArray;
        RouteCalculationHandler.GetInstance().updateCurrentSegmentIdList(segmentIDArray);
    }

    void updateTmcMessage(TmcMessageExt tmcMessageExt) {
        sTmcMessage = tmcMessageExt;
    }

    void updateSpeedAndFlowVisible(boolean bl) {
        sSpeedAndFlowVisible = bl;
    }

    void updateAvailableRoutes(CPAvailableRoute[] cPAvailableRouteArray) {
        sAvailableRoutes = cPAvailableRouteArray;
        RouteCalculationHandler.GetInstance().updateAvailableRoutes(cPAvailableRouteArray);
    }

    void updateViewPort(ViewPort viewPort) {
        sViewPort = viewPort;
    }

    int getJoyickDir() {
        return sJoystickDir;
    }

    void setActiveInfoListIndex(int n) {
        sActiveInfoListIndex = n;
    }

    int getActiveInfoListIndex() {
        return sActiveInfoListIndex;
    }

    void initAdditionalInfos() {
    }

    void stopoverHasBeenPassed() {
    }

    int getNumberOfDestinations() {
        return sNumberOfDestinations;
    }

    LogChannel getLogChannel() {
        return sLogChannel;
    }

    boolean isBasic() {
        return sBasic;
    }

    int retriveZoomListIndex(final float n) {
        final float n2 = 100.0f * n;
        final int length = this.getZoomList().length;
        int i = 0;
        while (i < length) {
            if (this.getZoomList()[i] >= n2) {
                if (i > 0 && n2 - this.getZoomList()[i - 1] < this.getZoomList()[i] - n2) {
                    return i - 1;
                }
                return i;
            }
            else {
                ++i;
            }
        }
        return length - 1;
    }

    CPMapFlag[] getTopDestMapFlags() {
        if (sTopDest == null) {
            return new CPMapFlag[0];
        }
        CPMapFlag[] cPMapFlagArray = new CPMapFlag[sTopDest.length];
        int n = 0;
        while (n < sTopDest.length) {
            cPMapFlagArray[n] = Context.sTopDest[n].mMapFlag;
            ++n;
        }
        return cPMapFlagArray;
    }

    TopDest[] getTopDest() {
        return sTopDest;
    }

    ADBEntry getADBEntry(int n) {
        return sADBEntry[n];
    }

    void setTopDestination(ADBEntry[] aDBEntryArray) {
        sADBEntry = aDBEntryArray;
        sTopDest = this.convertADBEntryListToTopDest(sADBEntry);
    }

    protected CPMapFlag[] diffTopDestinationsForRemoval(CPMapFlag[] cPMapFlagArray, CPMapFlag[] cPMapFlagArray2) {
        CPMapFlag[] cPMapFlagArray3;
        if (cPMapFlagArray == null || cPMapFlagArray.length == 0) {
            this.getLogChannel().log((int)10000000, (int)263127);
            return new CPMapFlag[0];
        }
        if (cPMapFlagArray2 == null || cPMapFlagArray2.length == 0) {
            this.getLogChannel().log((int)10000000, (int)263128);
            return cPMapFlagArray;
        }
        int n2 = cPMapFlagArray.length;
        int n;
        for (n = 0; n < cPMapFlagArray.length; ++n) {
            if (this.findEqualEntry((CPMapFlag)cPMapFlagArray[n], cPMapFlagArray2, (boolean)true) != null) {
                --n2;
            }
        }
        cPMapFlagArray3 = new CPMapFlag[n2];
        int n3;
        for (n = n3 = 0; n < cPMapFlagArray.length; ++n) {
            CPMapFlag cPMapFlag = this.findEqualEntry((CPMapFlag)cPMapFlagArray[n], cPMapFlagArray2, (boolean)true);
            if (cPMapFlag != null) {
                continue;
            }
            this.getLogChannel().log((int)10000000, (int)263129, (long)((long)n3));
            cPMapFlagArray3[n3++] = cPMapFlagArray[n];
        }
        return cPMapFlagArray3;
    }

    protected CPMapFlag[] diffTopDestinationsForReplacement(CPMapFlag[] cPMapFlagArray, CPMapFlag[] cPMapFlagArray2) {
        CPMapFlag[] cPMapFlagArray3;
        if (cPMapFlagArray == null || cPMapFlagArray.length == 0 || cPMapFlagArray2 == null || cPMapFlagArray2.length == 0) {
            this.getLogChannel().log((int)10000000, (int)263130);
            return new CPMapFlag[0];
        }
        int n2 = 0;
        int n;
        for (n = 0; n < cPMapFlagArray.length; ++n) {
            CPMapFlag cPMapFlag = this.findEqualEntry((CPMapFlag)cPMapFlagArray[n], cPMapFlagArray2, (boolean)false);
            if (!(cPMapFlag == null || cPMapFlagArray[n].getStyleIndex() == cPMapFlag.getStyleIndex())) {
                ++n2;
            }
        }
        cPMapFlagArray3 = new CPMapFlag[n2];
        int n3;
        n = n3 = 0;
        while (n < cPMapFlagArray.length) {
            CPMapFlag cPMapFlag = this.findEqualEntry((CPMapFlag)cPMapFlagArray[n], cPMapFlagArray2, (boolean)false);
            if (cPMapFlag != null && cPMapFlagArray[n].getStyleIndex() != cPMapFlag.getStyleIndex()) {
                this.getLogChannel().log((int)10000000, (int)263131, (long)((long)n3));
                cPMapFlagArray3[n3++] = cPMapFlagArray[n];
            }
            ++n;
        }
        return cPMapFlagArray3;
    }

    protected CPMapFlag[] diffTopDestinationsForAdding(CPMapFlag[] cPMapFlagArray, CPMapFlag[] cPMapFlagArray2) {
        CPMapFlag[] cPMapFlagArray3;
        if (cPMapFlagArray2 == null || cPMapFlagArray2.length == 0) {
            this.getLogChannel().log((int)10000000, (int)263132);
            return new CPMapFlag[0];
        }
        if (cPMapFlagArray == null || cPMapFlagArray.length == 0) {
            this.getLogChannel().log((int)10000000, (int)263133);
            return cPMapFlagArray2;
        }
        int n2 = cPMapFlagArray2.length;
        int n;
        for (n = 0; n < cPMapFlagArray2.length; ++n) {
            if (this.findEqualEntry((CPMapFlag)cPMapFlagArray2[n], cPMapFlagArray, (boolean)false) != null) {
                --n2;
            }
        }
        cPMapFlagArray3 = new CPMapFlag[n2];
        int n3;
        n = n3 = 0;
        while (n < cPMapFlagArray2.length) {
            CPMapFlag cPMapFlag = this.findEqualEntry((CPMapFlag)cPMapFlagArray2[n], cPMapFlagArray, (boolean)false);
            if (cPMapFlag == null) {
                this.getLogChannel().log((int)10000000, (int)263134, (long)((long)n));
                cPMapFlagArray3[n3++] = cPMapFlagArray2[n];
            }
            ++n;
        }
        return cPMapFlagArray3;
    }

    private CPMapFlag findEqualEntry(CPMapFlag cPMapFlag, CPMapFlag[] cPMapFlagArray, boolean bl) {
        int n = 0;
        while (n < cPMapFlagArray.length) {
            if (this.isEqual((CPMapFlag)cPMapFlag, (CPMapFlag)cPMapFlagArray[n], (boolean)bl)) {
                return cPMapFlagArray[n];
            }
            ++n;
        }
        return null;
    }

    private boolean isEqual(final CPMapFlag cpMapFlag, final CPMapFlag cpMapFlag2, final boolean b) {
        if (cpMapFlag.getGeoX() == cpMapFlag2.getGeoX() && cpMapFlag.getGeoY() == cpMapFlag2.getGeoY() && (b || cpMapFlag.getStyleIndex() == cpMapFlag2.getStyleIndex())) {
            return true;
        }
        return false;
    }

    private TopDest[] convertADBEntryListToTopDest(ADBEntry[] aDBEntryArray) {
        int n;
        TopDest[] topDestArray;
        int n3;
        n = this.calcNoOfNavDatainADBEntryList(aDBEntryArray);
        topDestArray = new TopDest[n];
        int n2;
        n3 = n2 = 0;
        while (n3 < aDBEntryArray.length) {
            CPMapFlag cPMapFlag = this.convertADBEntryToTopDestB((ADBEntry)aDBEntryArray[n3]);
            if (cPMapFlag != null && this.getSetupTopBusiness()) {
                this.getLogChannel().log((int)10000000, (String)"Context#convertADBEntryListToMapPersonalDestList() - converting ADBEntry[%1] to TopDest[%2] (business)", (long)((long)n3), (long)((long)n2));
                topDestArray[n2++] = this.storeInTopDest((CPMapFlag)cPMapFlag, (int)n3);
            }
            if ((cPMapFlag = this.convertADBEntryToTopDestP((ADBEntry)aDBEntryArray[n3])) != null && this.getSetupTopPrivate()) {
                this.getLogChannel().log((int)10000000, (String)"Context#convertADBEntryListToMapPersonalDestList() - converting ADBEntry[%1] to TopDest[%2] (private)", (long)((long)n3), (long)((long)n2));
                topDestArray[n2++] = this.storeInTopDest((CPMapFlag)cPMapFlag, (int)n3);
            }
            ++n3;
        }
        return topDestArray;
    }

    private TopDest storeInTopDest(CPMapFlag cPMapFlag, int n) {
        TopDest topDest = null;
        topDest = new TopDest();
        topDest.mADBIndex = n;
        long l = -1L;
        if (sTopDest != null) {
            for (int i = 0; i < sTopDest.length; ++i) {
                if (!(Context.sTopDest[i].mMapFlag.getGeoX() != cPMapFlag.getGeoX() || Context.sTopDest[i].mMapFlag.getGeoY() != cPMapFlag.getGeoY() || Context.sTopDest[i].mMapFlag.getStyleIndex() != cPMapFlag.getStyleIndex())) {
                    l = Context.sTopDest[i].mMapFlag.handle;
                    break;
                }
            }
        }
        topDest.mMapFlag = cPMapFlag;
        topDest.mMapFlag.handle = l;
        return topDest;
    }

    private int calcNoOfNavDatainADBEntryList(final ADBEntry[] array) {
        int n = 0;
        for (int i = 0; i < array.length; ++i) {
            if (array[i].getNavigationData()[0] != null && array[i].getNavigationData()[0].isTopDestination() && this.getSetupTopBusiness()) {
                ++n;
            }
            if (array[i].getNavigationData()[1] != null && array[i].getNavigationData()[1].isTopDestination() && this.getSetupTopPrivate()) {
                ++n;
            }
        }
        this.getLogChannel().log(10000000, "Context#calcNoOfNavDatainADBEntryList() - converting %1 ADBEntries to %2 CPMapFlags", array.length, n);
        return n;
    }

    private CPMapFlag convertADBEntryToTopDestP(final ADBEntry adbEntry) {
        CPMapFlag cpMapFlag = null;
        final ADBNavigationData[] navigationData = adbEntry.getNavigationData();
        if (navigationData.length > 1 && navigationData[1].isTopDestination()) {
            final Location naviLocation = navigationData[1].getNaviLocation();
            cpMapFlag = new CPMapFlag(naviLocation.getLongitude(), naviLocation.getLatitude(), 0, -1L);
        }
        return cpMapFlag;
    }

    private CPMapFlag convertADBEntryToTopDestB(final ADBEntry adbEntry) {
        CPMapFlag cpMapFlag = null;
        final ADBNavigationData[] navigationData = adbEntry.getNavigationData();
        if (navigationData.length > 0 && navigationData[0].isTopDestination()) {
            final Location naviLocation = navigationData[0].getNaviLocation();
            cpMapFlag = new CPMapFlag(naviLocation.getLongitude(), naviLocation.getLatitude(), 1, -1L);
        }
        return cpMapFlag;
    }

    protected void setHandlesInTopDest(CPMapFlag[] cPMapFlagArray, long[] lArray) {
        if (cPMapFlagArray != null) {
            if (cPMapFlagArray.length == lArray.length) {
                int n = 0;
                while (n < cPMapFlagArray.length) {
                    for (int i = 0; i < sTopDest.length; ++i) {
                        if (!(Context.sTopDest[i].mMapFlag.getGeoX() != cPMapFlagArray[n].getGeoX() || Context.sTopDest[i].mMapFlag.getGeoY() != cPMapFlagArray[n].getGeoY() || Context.sTopDest[i].mMapFlag.getStyleIndex() != cPMapFlagArray[n].getStyleIndex())) {
                            if (lArray[n] == -1L) {
                                this.getLogChannel().log((int)10000, (int)263135);
                                break;
                            }
                            Context.sTopDest[i].mMapFlag.handle = (long)((int)lArray[n]);
                            break;
                        }
                    }
                    ++n;
                }
            }
        }
    }

    void requestPreferredViewType() {
    }

    boolean getSwitchbackToOverviewMap() {
        return sSwitchbackToOverviewMap;
    }

    void setSwitchbackToOverviewMap(boolean bl) {
        sSwitchbackToOverviewMap = bl;
    }

    boolean getSwitchbackToDetailMap() {
        return sSwitchbackToDetailMap;
    }

    void setSwitchbackToDetailMap(boolean bl) {
        sSwitchbackToDetailMap = bl;
    }

    boolean getSwitchbackToDestinationMap() {
        return sSwitchbackToDestinationMap;
    }

    void setSwitchbackToDestinationMap(boolean bl) {
        sSwitchbackToDestinationMap = bl;
    }

    boolean getCarIsMoving() {
        return sCarIsMoving;
    }

    void setCarIsMoving(boolean bl) {
        sCarIsMoving = bl;
    }

    int getExternLightActive() {
        return sExternLightActive;
    }

    void setExternLightActive(int n) {
        sExternLightActive = n;
    }

    PosPosition getPosition() {
        return sPosition;
    }

    void setPosition(PosPosition posPosition) {
        sPosition = posPosition;
    }

    RgRouteCostChangeInformation getRgRouteCostChangeInformation() {
        return sRgRouteCostChangeInformation;
    }

    TmcMessageExt[] getTMCMessageAhead() {
        return sTMCMessageAhead;
    }

    boolean getRGActive() {
        return sRGActive;
    }

    void screenVisible() {
    }

    void screenHidden() {
    }

    CommandList startRouteGuidance(boolean bl) {
        return null;
    }

    protected int getMixedListOffset() {
        final int setupAdditionalInfos = this.getSetupAdditionalInfos();
        if ((setupAdditionalInfos == 1 || setupAdditionalInfos == 0) && this.getRGActive() && !this.isBasic()) {
            return GUIInterface.GetInstance().getMixedListOffset();
        }
        return 0;
    }

    protected int getStatusBarHeight() {
        return GUIInterface.GetInstance().getStatusBarHeight();
    }

    protected int getSideBarWidth() {
        return GUIInterface.GetInstance().getSideBarWidth();
    }

    protected int getScreenWidth() {
        CPRect cPRect = this.getViewScreenViewPort()[this.getCurrentViewIndex()];
        return cPRect.getDiffX();
    }

    protected int getScreenHeight() {
        CPRect cPRect = this.getViewScreenViewPort()[this.getCurrentViewIndex()];
        return cPRect.getDiffY();
    }

    protected void packPOIContainer() {
        sPOIConatinerId = -1L;
    }

    protected void unpackPOIContainer(long l) {
        sPOIConatinerId = l;
    }

    protected long getPOIContainerId() {
        return sPOIConatinerId;
    }

    void setSDSDialogActive(boolean bl) {
        sSDSDialogActive = bl;
    }

    boolean getSDSDialogActive() {
        return sSDSDialogActive;
    }

    void sdsSetZoomLevel(int n) {
        this.setUserZoomIndex((int)n);
        this.sdsChangedZoom();
    }

    void sdsChangedZoom() {
    }

    void sdsChangedMapType() {
    }

    void displayCurrentRoute() {
    }

    void setEnterInMapLocation(Location location) {
        sEnterInMapLocation = location;
    }

    Location getEnterInMapLocation() {
        return sEnterInMapLocation;
    }

    void setTransformedCrosshairLocation(Location location) {
        sTransformedCrosshairLocation = location;
    }

    Location getTransformedCrosshairLocation() {
        return sTransformedCrosshairLocation;
    }

    void setStartPositionForDemoMode(Location location) {
        sStartPositionForDemoMode = location;
    }

    Location getStartPositionForDemoMode() {
        return sStartPositionForDemoMode;
    }

    void enableAutomaticRouteDiversion(boolean bl) {
        sRCCIEnabled = bl;
    }

    synchronized void showMap(boolean bl) {
        short s = this.getCurrentViewIndex();
        if (this.getRequestedVisibility((short)s) != bl) {
            MVRequest.GetInstance().viewSetVisible((short)s, (boolean)bl);
        }
    }

    private synchronized void freezeMap(boolean bl) {
        short s = this.getCurrentViewIndex();
        if (this.getRequestedFreeze((short)s) != bl) {
            MVRequest.GetInstance().viewFreeze((short)s, (boolean)bl);
        }
    }

    void freezeMap() {
        this.freezeMap((boolean)true);
    }

    void unfreezeMap() {
        if (!(sFrozenLevel > 0)) {
            this.freezeMap((boolean)false);
        }
    }

    void freezeMapLevel1() {
        this.freezeMap((boolean)true);
        sFrozenLevel = 1;
    }

    void unfreezeMapLevel1() {
        sFrozenLevel = 0;
        this.freezeMap((boolean)false);
    }

    void showTMC(boolean bl) {
        if (sShowTMC != bl) {
            MVRequest.GetInstance().showTMCMessages((boolean)bl);
            sShowTMC = bl;
        }
    }

    protected void switchDayNight() {
        switch (this.getSetupDayNightView()) {
            case 0: {
                MVRequest.GetInstance().setDayView();
                break;
            }
            case 1: {
                MVRequest.GetInstance().setNightView();
                break;
            }
            case 2: {
                this.switchMapAccordingToExternLight();
                break;
            }
            default:
        }
    }

    protected void switchMapAccordingToExternLight() {
        if (this.getSetupDayNightView() == 2) {
            switch (this.getExternLightActive()) {
                case 1: {
                    MVRequest.GetInstance().setNightView();
                    break;
                }
                case 0: {
                    MVRequest.GetInstance().setDayView();
                    break;
                }
                default:
            }
        }
    }

    boolean maneuvreViewActive() {
        return false;
    }

    void showManoeuvreView(short s) {
        sActiveView = s;
        if (RouteInfo.GetInstance().isMixedListShown()) {
            RouteInfo.GetInstance().hide();
        }
        else {
            this.showActiveView();
        }
    }

    void hideManoeuvreView() {
        this.switchDisplayContext((int)1);
        if (sActiveView < 0) {
            RouteInfo.GetInstance().show();
        }
        sRequestedManoeuvreViewDisplayContext = 1;
        sActiveView = (short)-1;
    }

    void showActiveView() {
    }

    protected void switchDisplayContext(final int value) {
        final int[] array = { 0, 1, 2, 7, 8, 9, 10 };
        final String[] array2 = { "HMI", "HMI/MAP", "MAP", "HMI/MAP/INTERSECTION", "HMI/MAP/INTERSECTION3D", "HMI/MAP/JUNCTION", "HMI/MAP/RG" };
        if (this.getRequestedFreeze(this.getCurrentViewIndex())) {
            this.getLogChannel().log(1000000, "Context#switchDisplayContext() - map is still frozen, NOT switching Display context");
            return;
        }
        for (int i = 0; i < array.length; ++i) {
            if (value == array[i]) {
                this.getLogChannel().log(1000000, "Context#switchDisplayContext() - switching to %1 Display context", array2[i]);
                break;
            }
        }
        final ChoiceModelApp navMapDisplayControllerChoice = SysApp.getInstance().getModelBank().navMapDisplayControllerChoice;
        final int value2 = navMapDisplayControllerChoice.getValue();
        navMapDisplayControllerChoice.setValue(value);
        if (value2 == value) {
            if (value == 1) {
                RouteInfo.GetInstance().show();
                MVRequest.GetInstance().hideManoeuvreView();
            }
            else {
                RouteInfo.GetInstance().hide();
            }
        }
    }

    void switchToMap() {
    }

    protected boolean getAutozoomTemporarilyDisabled() {
        return false;
    }

    void updateDistanceToNextManeuver(int n) {
        sDistanceToNextManeuver = n;
    }

    void clearDistanceToNextManeuver() {
        sDistanceToNextManeuver = 0;
    }

    int getDistanceToNextManeuver() {
        return sDistanceToNextManeuver;
    }

    boolean getManoeuvreZoomDisabledWithReturn() {
        return sManoeuvreZoomDisabledWithReturn;
    }

    public String getStartupState() {
        final StringBuffer sb = new StringBuffer();
        sb.append("Active map context: ").append(Map.GetInstance().getActiveContextIndex()).append("\n");
        sb.append("Map ready: ").append(Context.sReady).append("\n");
        sb.append("Map zoom list length: ").append((Context.sZoomList != null) ? String.valueOf(Context.sZoomList.length) : "NULL").append("\n");
        sb.append("Map view visible[0]: ").append((Context.sViewVisible != null) ? String.valueOf(Context.sViewVisible[0]) : "NULL").append("\n");
        sb.append("Map view freeze[0]: ").append((Context.sViewFreeze != null) ? String.valueOf(Context.sViewFreeze[0]) : "NULL").append("\n");
        sb.append("Map view screen view port[0]: ").append((Context.sViewScreenViewPort != null) ? String.valueOf(Context.sViewScreenViewPort[0]) : "NULL").append("\n");
        if (Context.sReady && Context.sZoomList != null && Context.sViewVisible != null && Context.sViewFreeze != null && Context.sViewScreenViewPort != null) {
            sb.append("Conclusion: Map is ready");
        }
        else {
            sb.append("Conclusion: Map is NOT READY");
        }
        return sb.toString();
    }

    int[] getSDSZoomLevelIndexes() {
        int[] nArray = null;
        if (sSDSZoomLevelIndexes == null) {
            float[] fArray = new float[]{1000.0f, 2000.0f, 5000.0f, 10000.0f, 20000.0f, 50000.0f, 100000.0f, 200000.0f, 500000.0f, 1000000.0f, 2000000.0f, 5000000.0f, 1.0E7f, 2.0E7f, 5.0E7f};
            float[] fArray2 = new float[]{914.0f, 1830.0f, 4570.0f, 9140.0f, 18200.0f, 80500.0f, 161000.0f, 322000.0f, 805000.0f, 1610000.0f, 3220000.0f, 8050000.0f, 1.61E7f, 3.22E7f};
            float[] fArray3 = Util.getCurrentMetricsSystem() == 2 ? fArray : fArray2;
            float[] fArray4 = Map.GetInstance().getActiveContext().getZoomList();
            ArrayList arrayList = new ArrayList();
            int n2 = -1;
            Integer n3;
            for (int n = 0; n < fArray3.length; ++n) {
                n2 = this.getClosestZoomLevelIndex((float)fArray3[n], fArray4, (int)(n2 < 0 ? 0 : n2));
                if (n2 > -1) {
                    n3 = new Integer((int)n2);
                    if (!arrayList.contains((Object)n3)) {
                        arrayList.add((Object)n3);
                    }
                }
            }
            nArray = new int[arrayList.size()];
            for (int n = 0; n < nArray.length; ++n) {
                nArray[n] = ((Integer)arrayList.get((int)n)).intValue();
            }
            sSDSZoomLevelIndexes = nArray;
        }
        return sSDSZoomLevelIndexes;
    }

    private int getClosestZoomLevelIndex(float f, float[] fArray, int n) {
        int n2 = -1;
        int n3 = n;
        while (n3 < fArray.length) {
            if (Math.abs((float)(fArray[n3] - f)) < 500.0f) {
                return n3;
            }
            if (fArray[n3] > f) {
                return n3 - 1;
            }
            ++n3;
        }
        return n2;
    }

    static {
        sSetupAutoZoom = 1;
        sSetupTMCSymbols = true;
        sSetup3DLandmarks = true;
        sSetup3DBuildings = true;
        sSetupTopBusiness = false;
        sSetupTopPrivate = false;
        sSetupPoiVisible = null;
        sPoiTypeVisibilityDirty = true;
        sRCCIEnabled = false;
        sSavedZoomListIndex = -1;
        sTmcMessage = null;
        sJoystickDir = -1;
        sActiveInfoListIndex = -1;
        sTopDest = null;
        sSwitchbackToOverviewMap = false;
        sSwitchbackToDetailMap = false;
        sSwitchbackToDestinationMap = false;
        sCarIsMoving = false;
        sExternLightActive = -1;
        sPosition = null;
        sRgRouteCostChangeInformation = null;
        sTMCMessageAhead = null;
        sRGActive = false;
        sRequestedVisibility = null;
        sRequestedFreeze = null;
        sRequestedZoomListIndex = 0;
        sRequestedViewType = -1;
        sPOIConatinerId = -1L;
        sADBEntry = null;
        sLogChannel = null;
        sBasic = false;
        sSDSDialogActive = false;
        sEnterInMapLocation = null;
        sTransformedCrosshairLocation = null;
        sStartPositionForDemoMode = null;
        sNumberOfDestinations = 0;
        sAutoZoomIndex = -1;
        sManoeuvreZoomIndex = -1;
        sUserZoomIndex = -1;
        sCalculatedRouteListElement = null;
        sCurrentSegmentIdList = null;
        sAltRoutesInProgress = false;
        sFrozenLevel = 0;
        sSDSZoomLevelIndexes = null;
        sActiveView = (short)-1;
        sInvisibleTimer = null;
        sRequestedManoeuvreViewDisplayContext = 1;
        sRouteCalculationActive = false;
        sManoeuvreZoomDisabledWithReturn = false;
    }

    protected final class InvisibleTimer
    implements TimerListener {
        private final Timer mTimer = new Timer((long)5000L, (boolean)true, (TimerListener)this);

        InvisibleTimer() {
        }

        protected void restart() {
            this.mTimer.restart();
        }

        protected void cancel() {
            this.mTimer.cancel();
        }

        public void fireTimer(Timer timer) {
            int n = Map.GetInstance().getActiveContextIndex();
            if (n == 3) {
                Context.this.showMap((boolean)false);
                Context.this.freezeMap();
            }
        }

        public void cancelTimer(Timer timer) {
        }
    }
}

