/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.metrics.GeoMetric;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.map.CtxShown;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapUtils;
import de.audi.tghu.navi.app.map.NaviInterface;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.tmc.TmcMessageExt;

class CtxFreeMap
extends CtxShown {
    private static CrosshairTimer sCrosshairTimer = null;
    private static boolean sJoystickIdle = false;
    private static GeoMetric sGeoMetric = new GeoMetric(0, 0);
    private static int mOptMenuModelIDPending = -1;
    private static int sCrosshairX;
    private static int sCrosshairY;
    protected static boolean sNeedToSetScrollOnRoutePosition;
    protected static CPNavLocationWgs84 sOldLocationAfterTMCMap;
    protected static int sSavedZoomIndexAfterTMCMap;
    protected static short sSavedRotationAfterTMCMap;

    CtxFreeMap() {
        if (sCrosshairTimer == null) {
            sCrosshairTimer = new CrosshairTimer();
        }
    }

    void enter() {
        super.enter();
        Map.GetInstance().cancelOverviewMapTimer();
        this.setCrosshair(this.getScreenWidth() >> 1, this.getScreenHeight() >> 1);
        this.setCrosshairTimerDelay(500L);
        this.joystick(0, -1);
        this.setActiveInfoListIndex(-1);
        this.updateTopBar();
        int n = Map.GetInstance().getOldActiveContextIndex();
        if (n != 13 && n != 18) {
            sNeedToSetScrollOnRoutePosition = true;
        }
    }

    void exit() {
        super.exit();
        CtxFreeMap.sCrosshairTimer.cancelAndHidePopup();
        this.joystick(0, -1);
        if (Map.GetInstance().getActiveContextIndex() != 18 && Map.GetInstance().getOldActiveContextIndex() != 18) {
            GUIInterface.GetInstance().closeSidebar();
        }
    }

    void setCrosshair(int n, int n2) {
        sCrosshairX = n;
        sCrosshairY = n2;
    }

    int getCrosshairX() {
        return sCrosshairX;
    }

    int getCrosshairY() {
        return sCrosshairY;
    }

    void updateMapPosition(CPNavLocationWgs84 cPNavLocationWgs84) {
        super.updateMapPosition(cPNavLocationWgs84);
        this.updateTopBar();
    }

    void updateInfoForPosition(final CPPosInfo[] array) {
        super.updateInfoForPosition(array);
        this.getLogChannel().log(1000000, 263110, array.length);
        if (CtxFreeMap.sJoystickIdle) {
            int n = -1;
            int activeInfoListIndex = -1;
            int activeInfoListIndex2 = -1;
            int activeInfoListIndex3 = -1;
            int activeInfoListIndex4 = -1;
            int activeInfoListIndex5 = -1;
            int activeInfoListIndex6 = -1;
            for (int i = 0; i < array.length; ++i) {
                this.getLogChannel().log(1000000, 263111, i, array[i].getEInfoType());
                switch (array[i].getEInfoType()) {
                    case 0: {
                        if (n < 0) {
                            n = i;
                            break;
                        }
                        break;
                    }
                    case 1: {
                        if (activeInfoListIndex < 0) {
                            activeInfoListIndex = i;
                            break;
                        }
                        break;
                    }
                    case 2: {
                        if (this.getSetup3DLandmarks() && activeInfoListIndex2 < 0) {
                            activeInfoListIndex2 = i;
                            break;
                        }
                        break;
                    }
                    case 3: {
                        if (activeInfoListIndex3 < 0) {
                            activeInfoListIndex3 = i;
                            break;
                        }
                        break;
                    }
                    case 4: {
                        if (activeInfoListIndex4 < 0) {
                            activeInfoListIndex4 = i;
                            break;
                        }
                        break;
                    }
                    case 5: {
                        if (activeInfoListIndex5 < 0) {
                            activeInfoListIndex5 = i;
                            break;
                        }
                        break;
                    }
                    case 7: {
                        if (activeInfoListIndex6 < 0) {
                            activeInfoListIndex6 = i;
                            break;
                        }
                        break;
                    }
                    default: {
                        this.getLogChannel().log(10000, 263112, array[i].getEInfoType());
                        break;
                    }
                }
            }
            CtxShown.sPopupMode = 0;
            String s = null;
            this.setActiveInfoListIndex(-1);
            if (activeInfoListIndex5 >= 0 && this.getTopDest() != null) {
                s = MapUtils.ExtractTOP(array[activeInfoListIndex5], this.getTopDest());
                this.setActiveInfoListIndex(activeInfoListIndex5);
            }
            if (s == null && activeInfoListIndex4 >= 0) {
                this.setActiveInfoListIndex(activeInfoListIndex4);
                NaviInterface.GetInstance().requestTmcMessage((int)array[activeInfoListIndex4].getObjectId());
                return;
            }
            if (s == null && activeInfoListIndex3 >= 0) {
                s = MapUtils.ExtractPOI(array, activeInfoListIndex3);
                this.setActiveInfoListIndex(activeInfoListIndex3);
            }
            if (s == null && activeInfoListIndex2 >= 0) {
                s = MapUtils.ExtractPOI3D(array, activeInfoListIndex2);
                this.setActiveInfoListIndex(activeInfoListIndex2);
                CtxShown.sPopupMode = 3;
            }
            if (s == null && activeInfoListIndex >= 0) {
                s = MapUtils.ExtractPOI(array, activeInfoListIndex);
                this.setActiveInfoListIndex(activeInfoListIndex);
            }
            if (s == null && activeInfoListIndex6 >= 0) {
                s = array[activeInfoListIndex6].getInfoTxt();
                if (n >= 0) {
                    this.setActiveInfoListIndex(n);
                }
                else {
                    this.setActiveInfoListIndex(activeInfoListIndex6);
                }
            }
            if (s == null && n >= 0) {
                s = MapUtils.ExtractLocation(array[n]);
                this.setActiveInfoListIndex(n);
            }
            if (s != null) {
                this.showPopupAfterTimeout(s, this.getCrosshairX(), this.getCrosshairY(), null);
            }
            else {
                this.getLogChannel().log(10000, 263113);
            }
            if (this.getActiveInfoListIndex() >= 0 && CtxFreeMap.mOptMenuModelIDPending >= 0) {
                this.switchToFollowUpScreen(CtxFreeMap.mOptMenuModelIDPending);
                CtxFreeMap.mOptMenuModelIDPending = -1;
            }
        }
    }

    void updateTmcMessage(TmcMessageExt tmcMessageExt) {
        super.updateTmcMessage(tmcMessageExt);
        CPPosInfo[] cPPosInfoArray = this.getInfoList();
        int n = this.getActiveInfoListIndex();
        if (cPPosInfoArray != null && n >= 0) {
            this.showPopupAfterTimeout(tmcMessageExt.getEventText()[0], this.getCrosshairX(), this.getCrosshairY(), null);
            this.getLogChannel().log(1000000, 263106, (Object)tmcMessageExt.getEventText()[0]);
            if (this.getActiveInfoListIndex() >= 0 && mOptMenuModelIDPending >= 0) {
                this.switchToFollowUpScreen(mOptMenuModelIDPending);
                mOptMenuModelIDPending = -1;
            }
        }
    }

    void showPopupAfterTimeout(String string, int n, int n2, CPPosInfo cPPosInfo) {
        CtxFreeMap.sCrosshairTimer.restart(string, n, n2, cPPosInfo);
    }

    void updateZoomListIndex(int n) {
        super.updateZoomListIndex(n);
        this.setSavedZoomListIndex(n, true);
        if (sJoystickIdle) {
            MVRequest.GetInstance().getNumberOfPOIs();
            MVRequest.GetInstance().getInfoForPosition();
        }
    }

    void updateMapOrientation(int n) {
        super.updateMapOrientation(n);
        if (sJoystickIdle) {
            MVRequest.GetInstance().getNumberOfPOIs();
            MVRequest.GetInstance().getInfoForPosition();
        }
    }

    void joystick(int n, int n2) {
        super.joystick(n, n2);
        if (n2 >= 0) {
            MVRequest.GetInstance().startScrollToDirection(n2);
            CtxFreeMap.sCrosshairTimer.cancelAndHidePopup();
            this.setActiveInfoListIndex(-1);
            sJoystickIdle = false;
        } else {
            if (!sJoystickIdle) {
                MVRequest.GetInstance().stopScrollToDirection();
            }
            sJoystickIdle = true;
            MVRequest.GetInstance().getNumberOfPOIs();
            MVRequest.GetInstance().getInfoForPosition();
        }
    }

    void screenHidden() {
        super.screenHidden();
        this.joystick(0, -1);
    }

    void screenVisible() {
        super.screenVisible();
        if (this.getSetup3DBuildings()) {
            this.getLogChannel().log(1000000, "CtxFreeMap#screenVisible(): restoring city model (3D buildings) = true");
            MVRequest.GetInstance().setCitymodelVisible(true);
        }
    }

    void itemSelected(int n, int n2) {
        super.itemSelected(n, n2);
        if (n == 40276 && n2 == 0) {
            MVRequest.GetInstance().setCitymodelVisible(this.getSetup3DBuildings());
            Map.GetInstance().switchToAShownContext();
        }
    }

    void keyPressed(int n) {
        super.keyPressed(n);
        switch (n) {
            case 40289: {
                CtxFreeMap.sCrosshairTimer.cancelAndHidePopup();
                this.setActiveInfoListIndex(-1);
                break;
            }
            case 40288: {
                if (this.getActiveInfoListIndex() >= 0) {
                    this.switchToFollowUpScreen(n);
                    break;
                }
                mOptMenuModelIDPending = n;
                break;
            }
            default:
        }
    }

    private void switchToFollowUpScreen(int n) {
        Location location = this.getInfoList()[this.getActiveInfoListIndex()].getTLocation();
        int n2 = this.getInfoList()[this.getActiveInfoListIndex()].getEInfoType();
        switch (n2) {
            case 3: {
                this.unpackPOIContainer(this.getInfoList()[this.getActiveInfoListIndex()].getObjectId());
                Map.GetInstance().switchToContext(17);
                break;
            }
            default: {
                CommandList commandList = NaviInterface.GetInstance().resolveMapLocation(location);
                commandList.execute("CTXFreeMap#keyPressed(NAV_MAP_OPT_MENU_BUTTON)");
                GUIInterface.GetInstance().fireModelEvent(n);
            }
        }
    }

    void increment(int n, int n2) {
        super.increment(n, n2);
        CtxFreeMap.sCrosshairTimer.cancelAndHidePopup();
        this.setActiveInfoListIndex(-1);
    }

    protected void setCrosshairTimerDelay(long l) {
        CtxFreeMap.sCrosshairTimer.setDelay(l);
    }

    private void updateTopBar() {
        CPNavLocationWgs84 cPNavLocationWgs84 = this.getMapPosition();
        if (cPNavLocationWgs84 != null) {
            sGeoMetric.setGeoValues(cPNavLocationWgs84.getLatitude(), cPNavLocationWgs84.getLongitude());
            String string = sGeoMetric.formatLatitude();
            String string2 = sGeoMetric.formatLongitude();
            GUIInterface.GetInstance().setCrosshairCoordinates(string, string2);
        }
    }

    static {
        sNeedToSetScrollOnRoutePosition = true;
        sOldLocationAfterTMCMap = null;
        sSavedZoomIndexAfterTMCMap = -1;
        sSavedRotationAfterTMCMap = 0;
    }

    private final class CrosshairTimer
    implements TimerListener {
        private final Timer mTimer = new Timer(1000L, true, this);
        private String mMessage;
        private int mX;
        private int mY;
        private CPPosInfo mPositionInfo;
        private boolean mCancelled;

        CrosshairTimer() {
        }

        private void restart(String string, int n, int n2, CPPosInfo cPPosInfo) {
            this.mMessage = string;
            this.mX = n;
            this.mY = n2;
            this.mPositionInfo = cPPosInfo;
            this.mCancelled = false;
            this.mTimer.restart();
        }

        private void setDelay(long l) {
            this.mTimer.setDelay(l);
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        private void cancelAndHidePopup() {
            synchronized (this.mTimer) {
                this.mCancelled = true;
                this.mTimer.cancel();
                CtxFreeMap.this.hidePopup();
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void fireTimer(Timer timer) {
            synchronized (this.mTimer) {
                if (CtxFreeMap.this.getJoyickDir() < 0 && !this.mCancelled) {
                    CtxFreeMap.this.showPopup(this.mMessage, this.mX, this.mY, this.mPositionInfo);
                }
            }
        }

        public void cancelTimer(Timer timer) {
        }
    }
}

