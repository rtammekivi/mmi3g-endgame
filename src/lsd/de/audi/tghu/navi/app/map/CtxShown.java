/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.base.Framework;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapConsts;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.map.RouteInfo;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.mapviewer.CPMapFlag;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.navigation.Location;

class CtxShown
extends Context
implements MapConsts {
    private static ZoomUpdateDelayTimer sZoomUpdateDelayTimer = null;
    private static String s3DLandmarkString = null;
    private static CPPosInfo s3DLandmarkPositionInfo = null;
    private static int s3DLandmarkX = -1;
    private static int s3DLandmarkY = -1;
    private static boolean sShowManoeuvreViews = false;
    private static boolean sDistanceToNextManeuverEnabled = false;
    private static int sCurrentCarPositionX = -1;
    private static int sCurrentCarPositionY = -1;
    private static CPMapFlag[] sMapPersonalDest = null;
    private static CPMapFlag[][] sMapPersonalDestRRA = null;
    private static int sMapPersonalDestIndex = -1;
    protected static int sPopupMode = 0;

    CtxShown() {
        if (sZoomUpdateDelayTimer == null) {
            sZoomUpdateDelayTimer = new ZoomUpdateDelayTimer();
        }
    }

    void enter() {
        super.enter();
        sZoomUpdateDelayTimer.mDelayedZoomIndex = this.getZoomListIndex();
        GUIInterface.GetInstance().setRotation(this.getMapRotation());
        GUIInterface.GetInstance().enableScrollInfo(this.getRGActive());
        if (!this.getRGActive()) {
            GUIInterface.GetInstance().clearDestDistance();
        }
        this.freezeMap();
        int n = Map.GetInstance().getOldActiveContextIndex();
        if (n == 3 || n == 4 || n == 5 || n == 2) {
            this.showTMC(this.getSetupTMCSymbols());
            MVRequest.GetInstance().setCitymodelVisible(this.getSetup3DBuildings());
            if (this.getPoiTypeVisibilityDirty()) {
                MVRequest.GetInstance().configureVisiblePOIs(this.getSetupPoiVisible());
                this.setPoiTypeVisibilityDirty(false);
            }
            this.switchDayNight();
            NaviInterface.GetInstance().addressbookMapActive(true);
        }
        Context.sInvisibleTimer.cancel();
    }

    void exit() {
        super.exit();
        CtxShown.sZoomUpdateDelayTimer.cancel();
        sMapPersonalDestIndex = -1;
    }

    private void setRouteCalculationActive() {
        int n = Map.GetInstance().getOldActiveContextIndex();
        if (n == 5 && this.getViewFreeze()[this.getCurrentViewIndex()]) {
            this.getLogChannel().log(10000000, "CtxShown#exitMapScreen(): Route calculation is currently active");
            Context.sRouteCalculationActive = true;
        }
    }

    void exitMapScreen() {
        super.exitMapScreen();
        this.setRouteCalculationActive();
        Map.GetInstance().switchToContext(3);
    }

    void enterNavSetup() {
        super.enterNavSetup();
        this.setRouteCalculationActive();
    }

    void initAdditionalInfos() {
        super.initAdditionalInfos();
        int n = this.getSetupAdditionalInfos();
        sShowManoeuvreViews = false;
        if ((n == 2 || n == 0) && this.getRGActive()) {
            sShowManoeuvreViews = true;
        }
        Context.sActiveView = (short)-1;
        if (sShowManoeuvreViews) {
            this.handleMapManoeuvreViewsAvailable(this.getManoeuvreViewsAvailable());
        } else {
            this.hideManoeuvreView();
            this.switchDisplayContext(1);
            Context.sRequestedManoeuvreViewDisplayContext = 1;
            RouteInfo.GetInstance().show();
        }
    }

    void shutdownAdditionalInfos() {
        sShowManoeuvreViews = false;
        if (Context.sActiveView >= 0) {
            this.hideManoeuvreView();
        }
    }

    void updateViewFreeze(boolean[] blArray) {
        super.updateViewFreeze(blArray);
        if (!blArray[this.getCurrentViewIndex()]) {
            this.getLogChannel().log(1000000, "CtxShown#updateViewFreeze(): hiding route calculation screen");
            NaviInterface.GetInstance().hideRouteCalculationScreen();
            this.switchDisplayContext(Context.sRequestedManoeuvreViewDisplayContext);
        }
    }

    void updateManoeuvreViewsAvailable(short[] sArray) {
        super.updateManoeuvreViewsAvailable(sArray);
        if (sShowManoeuvreViews) {
            this.handleMapManoeuvreViewsAvailable(sArray);
        }
    }

    private void handleMapManoeuvreViewsAvailable(short[] sArray) {
        if (!this.getRGActive()) {
            if (Context.sActiveView >= 0) {
                this.hideManoeuvreView();
                Context.sRequestedManoeuvreViewDisplayContext = 1;
            }
            return;
        }
        int n = this.getSetupAdditionalInfos();
        if (n != 2 && n != 0 || sArray == null || sArray.length < 1) {
            if (Context.sActiveView >= 0) {
                this.hideManoeuvreView();
                Context.sRequestedManoeuvreViewDisplayContext = 1;
            } else {
                RouteInfo.GetInstance().show();
            }
            return;
        }
        boolean bl = true;
        this.getLogChannel().log(1000000, "CtxShown#handleMapManoeuvreViewsAvailable() - manoeuverViewsAvailable[0] = %1", (long)sArray[0]);
        switch (sArray[0]) {
            case 1: {
                Context.sRequestedManoeuvreViewDisplayContext = 10;
                break;
            }
            case 4: {
                Context.sRequestedManoeuvreViewDisplayContext = 9;
                break;
            }
            case 2: {
                Context.sRequestedManoeuvreViewDisplayContext = 7;
                break;
            }
            case 3: {
                Context.sRequestedManoeuvreViewDisplayContext = 8;
                break;
            }
            default: {
                Context.sRequestedManoeuvreViewDisplayContext = 1;
                bl = false;
            }
        }
        this.enableDistanceToNextManeuver(bl);
        if (bl) {
            this.showManoeuvreView(sArray[0]);
        } else {
            this.hideManoeuvreView();
        }
    }

    void showActiveView() {
        super.showActiveView();
        if (Context.sActiveView >= 0) {
            MVRequest.GetInstance().selectManoeuvreView(Context.sActiveView, true);
        }
    }

    void updateManoeuvreViewActive(int n) {
        super.updateManoeuvreViewActive(n);
        this.switchDisplayContext(Context.sRequestedManoeuvreViewDisplayContext);
    }

    void increment(int n, int n2) {
        super.increment(n, n2);
        switch (n) {
            case 40284: 
            case 40535: {
                CtxShown.sZoomUpdateDelayTimer.restart(n2);
                break;
            }
            default:
        }
    }

    void keyPressed(int n) {
        super.keyPressed(n);
        switch (n) {
            case 40290: {
                if (!this.isBasic()) {
                    Map.GetInstance().switchToContext(16);
                }
                break;
            }
            case 40296: {
                if (!this.isBasic()) {
                    Map.GetInstance().switchToContext(18);
                }
                break;
            }
            case 40289: {
                this.setSetupOrientation(this.getMapOrientation() == 0 ? 0 : 1, true);
                this.activateOrientationAccordingToSetup();
                break;
            }
            case 40277: {
                GUIInterface.GetInstance().fireModelEvent(n);
                break;
            }
            default:
        }
    }

    void itemSelected(int n, int n2) {
        super.itemSelected(n, n2);
        switch (n) {
            case 40276: {
                if (n2 == 1) {
                    MVRequest.GetInstance().setCitymodelVisible(false);
                    if (!this.isBasic()) {
                        Map.GetInstance().switchToContext(13);
                        MVRequest.GetInstance().setCitymodelVisible(false);
                    }
                }
                break;
            }
            case 40286: {
                this.getLogChannel().log(10000000, "CtxShown#itemSelected(): NAV_MAP_MIXED_LIST_CONTROLLER_CHOICE, itemID = %1", (long)n2);
                this.showActiveView();
                break;
            }
            case 32: {
                this.getLogChannel().log(10000000, "CtxShown#itemSelected(): NAV_MAP_DISPLAY_CONTROLLER_CHOICE, itemID = %1", (long)n2);
                if (!(Context.sActiveView >= 0)) {
                    RouteInfo.GetInstance().show();
                }
                break;
            }
            default:
        }
    }

    void joystick(int n, int n2) {
        super.joystick(n, n2);
        if (n2 >= 0 && Map.GetInstance().getActiveContextIndex() != 13 && Map.GetInstance().getActiveContextIndex() != 15 && Map.GetInstance().getActiveContextIndex() != 14 && Map.GetInstance().getActiveContextIndex() != 20 && !this.isBasic()) {
            Map.GetInstance().switchToContext(13);
            Map.GetInstance().getActiveContext().joystick(n, n2);
        }
    }

    void updateMapRotation(short s) {
        super.updateMapRotation(s);
        GUIInterface.GetInstance().setRotation(s);
    }

    void updateZoomListIndex(int n) {
        super.updateZoomListIndex(n);
        if (this.getZoomUpdateTemporarilyDisabled()) {
            return;
        }
        sZoomUpdateDelayTimer.mDelayedZoomIndex = n;
        GUIInterface.GetInstance().setMagnification(n);
    }

    void setRequestedZoomListIndex(int n) {
        super.setRequestedZoomListIndex(n);
        sZoomUpdateDelayTimer.mDelayedZoomIndex = n;
    }

    void updateNumberOfPOIs(long l) {
        super.updateNumberOfPOIs(l);
        GUIInterface.GetInstance().enablePOIInfo(l > 0L);
    }

    void updateRgActive(boolean bl) {
        super.updateRgActive(bl);
        GUIInterface.GetInstance().enableScrollInfo(bl);
        GUIInterface.GetInstance().clearDestDistance();
        this.handleMapManoeuvreViewsAvailable(this.getManoeuvreViewsAvailable());
    }

    void showLandmark(float f) {
        super.showLandmark(f);
        if (sPopupMode == 3) {
            this.getLogChannel().log(1000000, "CtxShown#showLandmark(): aspectRatio = %1", (double)f);
            if ((double)f < 1.0) {
                sPopupMode = 4;
            }
            GUIInterface.GetInstance().showPopup(s3DLandmarkString, sPopupMode, s3DLandmarkX, s3DLandmarkY, s3DLandmarkPositionInfo != null ? s3DLandmarkPositionInfo.getDisplayPosition() : null);
            this.switchDisplayContext(13);
        }
    }

    void setExternLightActive(int n) {
        super.setExternLightActive(n);
        this.switchMapAccordingToExternLight();
    }

    protected boolean getZoomUpdateTemporarilyDisabled() {
        return sZoomUpdateDelayTimer.mZoomUpdateTemporarilyDisabled;
    }

    protected void setVisibleArea() {
        int n;
        int n2 = n = this.getMixedListOffset();
        int n3 = 0;
        int n4 = this.getScreenWidth() - this.getSideBarWidth() - n;
        int n5 = this.getScreenHeight() - this.getStatusBarHeight();
        MVRequest.GetInstance().setZoomArea(new CPRect(n2, n3, n4, n5));
        this.setHotPoint(n2 + (n4 >> 1), n3 + (n5 >> 1));
    }

    protected void centerHotPoint() {
        GUIInterface gUIInterface = GUIInterface.GetInstance();
        int n = this.getMixedListOffset();
        int n2 = n == 0 ? 0 : gUIInterface.getSideBarWidth();
        int n3 = 0;
        this.setHotPoint(n + (gUIInterface.getScreenWidth() - n - n2 >> 1), gUIInterface.getScreenHeight() - n3 >> 1);
    }

    protected void centerHotPointLowerPart() {
        GUIInterface gUIInterface = GUIInterface.GetInstance();
        int n = this.getMixedListOffset();
        int n2 = n == 0 ? 0 : gUIInterface.getSideBarWidth();
        int n3 = gUIInterface.getStatusBarHeight();
        this.setHotPoint(n + (gUIInterface.getScreenWidth() - n - n2 >> 1), 27 * (gUIInterface.getScreenHeight() - n3) >> 5);
    }

    protected void centerHotPointForCrossHairMap() {
        GUIInterface gUIInterface = GUIInterface.GetInstance();
        this.setHotPoint(gUIInterface.getScreenWidth() >> 1, gUIInterface.getScreenHeight() >> 1);
        sCurrentCarPositionX = -1;
        sCurrentCarPositionY = -1;
    }

    protected void setHotPoint(int n, int n2) {
        if (sCurrentCarPositionX == n && sCurrentCarPositionY == n2) {
            return;
        }
        CPPoint cPPoint = new CPPoint(n, n2);
        MVRequest.GetInstance().setCarPosition(cPPoint);
        sCurrentCarPositionX = n;
        sCurrentCarPositionY = n2;
    }

    protected synchronized void requestPreferredViewType() {
        super.requestPreferredViewType();
        int n = 0;
        if (this.getSetupMapType() == 2) {
            n = 2;
        }
        if (this.getRequestedViewType() != n) {
            MVRequest.GetInstance().setViewType(n);
        }
    }

    protected void showPopup(String string, int n, int n2, CPPosInfo cPPosInfo) {
        this.getLogChannel().log(10000000, 263305, (Object)string);
        if (sPopupMode == 3 || sPopupMode == 4) {
            s3DLandmarkString = string;
            s3DLandmarkPositionInfo = cPPosInfo;
            s3DLandmarkX = n;
            s3DLandmarkY = n2;
            Location location = cPPosInfo.getTLocation();
            CPPoint cPPoint = new CPPoint(location.getLongitude(), location.getLatitude());
            MVRequest.GetInstance().showLandmark(cPPoint, cPPosInfo.getObjectId());
        } else {
            GUIInterface.GetInstance().showPopup(string, sPopupMode, n, n2, cPPosInfo != null ? cPPosInfo.getDisplayPosition() : null);
        }
    }

    protected void hidePopup() {
        this.getLogChannel().log(10000000, 263306);
        if (sPopupMode == 3 || sPopupMode == 4) {
            this.switchDisplayContext(1);
            MVRequest.GetInstance().hideLandmark();
            sPopupMode = 0;
        }
        GUIInterface.GetInstance().hidePopup();
    }

    void setTopDestination(ADBEntry[] aDBEntryArray) {
        super.setTopDestination(aDBEntryArray);
        if (this.getZoomListIndex() <= 13) {
            this.setAllTopDestinations();
        } else {
            this.clearAllTopDestinations();
        }
    }

    private void clearAllTopDestinations() {
        sMapPersonalDest = null;
        CPMapFlag[] cPMapFlagArray = new CPMapFlag[1];
        cPMapFlagArray[0] = new CPMapFlag();
        MVRequest.GetInstance().configureFlags(1, cPMapFlagArray);
    }

    private synchronized void setAllTopDestinations() {
        if (sMapPersonalDestIndex != -1) {
            this.getLogChannel().log(10000, 263307, (long)sMapPersonalDestIndex);
            return;
        }
        sMapPersonalDestRRA = new CPMapFlag[3][];
        CtxShown.sMapPersonalDestRRA[0] = this.diffTopDestinationsForRemoval(sMapPersonalDest, this.getTopDestMapFlags());
        CtxShown.sMapPersonalDestRRA[1] = this.diffTopDestinationsForReplacement(sMapPersonalDest, this.getTopDestMapFlags());
        CtxShown.sMapPersonalDestRRA[2] = this.diffTopDestinationsForAdding(sMapPersonalDest, this.getTopDestMapFlags());
        sMapPersonalDest = this.getTopDestMapFlags();
        this.callConfigureFlags();
    }

    private void callConfigureFlags() {
        ++sMapPersonalDestIndex;
        while (sMapPersonalDestIndex < 3) {
            if (sMapPersonalDestRRA[sMapPersonalDestIndex].length != 0) {
                int[] nArray = new int[]{2, 3, 0};
                MVRequest.GetInstance().configureFlags(nArray[sMapPersonalDestIndex], sMapPersonalDestRRA[sMapPersonalDestIndex]);
                return;
            }
            ++sMapPersonalDestIndex;
        }
        sMapPersonalDestIndex = -1;
    }

    void configureFlags(long[] lArray) {
        super.configureFlags(lArray);
        switch (sMapPersonalDestIndex) {
            case 0: 
            case 1: {
                this.callConfigureFlags();
                break;
            }
            case 2: {
                this.setHandlesInTopDest(sMapPersonalDestRRA[sMapPersonalDestIndex], lArray);
                sMapPersonalDestIndex = -1;
                break;
            }
            default: {
                this.getLogChannel().log(1000000, "CtxShown#configureFlags(): no setTopDestination() active (status = %1)", (long)sMapPersonalDestIndex);
            }
        }
    }

    boolean maneuvreViewActive() {
        return Context.sActiveView >= 0;
    }

    void sdsSetZoomLevel(int n) {
        super.sdsSetZoomLevel(n);
        MVRequest.GetInstance().setZoomLevel(n);
    }

    private void enableDistanceToNextManeuver(boolean bl) {
        this.getLogChannel().log(100000000, 263308, bl);
        sDistanceToNextManeuverEnabled = bl;
        if (!sDistanceToNextManeuverEnabled) {
            this.clearDistanceToNextManeuver();
        }
    }

    private void refreshDistanceToNextManeuver() {
        final int distanceToNextManeuver = this.getDistanceToNextManeuver();
        if (CtxShown.sDistanceToNextManeuverEnabled) {
            StringBuffer sb;
            if (distanceToNextManeuver > 30) {
                sb = new StringBuffer(Framework.getHMIService().getText(47005) + " " + Util.formatDistance(distanceToNextManeuver, 5));
            }
            else {
                sb = new StringBuffer("");
            }
            MVRequest.GetInstance().setDistanceString(sb.toString());
        }
    }

    void updateDistanceToNextManeuver(int n) {
        super.updateDistanceToNextManeuver(n);
        this.refreshDistanceToNextManeuver();
    }

    private final class ZoomUpdateDelayTimer
    implements TimerListener {
        private final Timer mTimer = new Timer(150L, true, this);
        private int mDelayedZoomIndex;
        private boolean mZoomUpdateTemporarilyDisabled = false;

        ZoomUpdateDelayTimer() {
        }

        private void restart(int n) {
            this.mDelayedZoomIndex += n;
            if (this.mDelayedZoomIndex < 0) {
                this.mDelayedZoomIndex = 0;
            }
            if (this.mDelayedZoomIndex >= CtxShown.this.getZoomList().length) {
                this.mDelayedZoomIndex = CtxShown.this.getZoomList().length - 1;
            }
            CtxShown.this.getLogChannel().log(10000000, 263303, (long)this.mDelayedZoomIndex);
            GUIInterface.GetInstance().setMagnification(this.mDelayedZoomIndex);
            this.mZoomUpdateTemporarilyDisabled = true;
            this.mTimer.restart();
        }

        private void cancel() {
            CtxShown.this.getLogChannel().log(10000000, 263304, this.mZoomUpdateTemporarilyDisabled);
            if (this.mZoomUpdateTemporarilyDisabled) {
                CtxShown.this.getLogChannel().log(10000000, "CtxShown#ZoomUpdateDelayTimer#cancel(): mDelayedZoomIndex = %1, getRequestedZoomListIndex() = %2", (long)this.mDelayedZoomIndex, (long)CtxShown.this.getRequestedZoomListIndex());
                this.mZoomUpdateTemporarilyDisabled = false;
                if (this.mDelayedZoomIndex != CtxShown.this.getRequestedZoomListIndex()) {
                    MVRequest.GetInstance().setZoomLevel(this.mDelayedZoomIndex);
                }
            }
            this.mTimer.cancel();
        }

        public void fireTimer(Timer timer) {
            CtxShown.this.getLogChannel().log(10000000, "CtxShown#ZoomUpdateDelayTimer#fireTimer(): mDelayedZoomIndex = %1, getRequestedZoomListIndex() = %2", (long)this.mDelayedZoomIndex, (long)CtxShown.this.getRequestedZoomListIndex());
            this.mZoomUpdateTemporarilyDisabled = false;
            if (this.mDelayedZoomIndex != CtxShown.this.getRequestedZoomListIndex()) {
                MVRequest.GetInstance().setZoomLevel(this.mDelayedZoomIndex);
                Map.GetInstance().getActiveContext().setUserZoomIndex(this.mDelayedZoomIndex);
            }
        }

        public void cancelTimer(Timer timer) {
        }
    }
}

