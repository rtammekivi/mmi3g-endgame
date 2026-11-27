/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.map.CtxShown;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapUtils;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.map.RouteInfo;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;

class CtxPOIMap
extends CtxShown {
    private static HidePopupTimer sHidePopupTimer = null;
    private CPPosInfo mSelectedPoi;

    CtxPOIMap() {
        if (sHidePopupTimer == null) {
            sHidePopupTimer = new HidePopupTimer();
        }
    }

    void enter() {
        super.enter();
        GUIInterface gUIInterface = GUIInterface.GetInstance();
        int n = 0;
        int n2 = 0;
        int n3 = gUIInterface.getScreenWidth() - gUIInterface.getSideBarWidth();
        int n4 = gUIInterface.getScreenHeight() - gUIInterface.getStatusBarHeight();
        MVRequest.GetInstance().setZoomArea(new CPRect(n, n2, n3, n4));
        this.shutdownAdditionalInfos();
        RouteInfo.GetInstance().hide();
        this.requestPreferredViewType();
        MVRequest.GetInstance().setMode(4);
        this.showMap(true);
        this.unfreezeMap();
        gUIInterface.setCursorForPOIMap(1);
        gUIInterface.setPressed(40290, true);
    }

    void exit() {
        super.exit();
        CtxPOIMap.sHidePopupTimer.cancel();
        this.hidePopup();
        GUIInterface.GetInstance().setCursorForPOIMap(0);
        GUIInterface.GetInstance().setPressed(40290, false);
        this.mSelectedPoi = null;
    }

    void keyPressed(int n) {
        super.keyPressed(n);
        if (n == 40288) {
            if (this.mSelectedPoi != null && this.mSelectedPoi.getTLocation() != null) {
                CommandList commandList = NaviInterface.GetInstance().resolveMapLocation(this.mSelectedPoi.getTLocation());
                commandList.execute("CtxPOIMap#keyPressed(NAV_MAP_OPT_MENU_BUTTON)");
                GUIInterface.GetInstance().fireModelEvent(n);
            } else {
                this.getLogChannel().log(100000, 263090, (Object)this.mSelectedPoi);
            }
        }
    }

    void keyReleased(int n) {
        super.keyReleased(n);
        if (n == 40290) {
            Map.GetInstance().switchToContext(13);
        }
    }

    void increment(int n, int n2) {
        super.increment(n, n2);
        if (n == 40290) {
            CtxPOIMap.sHidePopupTimer.cancel();
            this.hidePopup();
            if (n2 > 0) {
                MVRequest.GetInstance().selectNextPOI();
            } else {
                MVRequest.GetInstance().selectPrevPOI();
            }
        }
    }

    void updateSelectedPoi(CPPosInfo cPPosInfo) {
        String string = MapUtils.ExtractPOIfromLocation(cPPosInfo.getTLocation());
        if (string != null) {
            CPRect cPRect = cPPosInfo.getDisplayPosition();
            CtxShown.sPopupMode = 1;
            this.showPopup(string, cPRect.getKordX(), cPRect.getKordY(), cPPosInfo);
            CtxPOIMap.sHidePopupTimer.restart();
            this.mSelectedPoi = cPPosInfo;
        } else {
            this.getLogChannel().log(10000, 263091);
            cPPosInfo = null;
        }
    }

    private final class HidePopupTimer
    implements TimerListener {
        private final Timer mTimer = new Timer(10000L, true, this);

        HidePopupTimer() {
        }

        private void restart() {
            this.mTimer.restart();
        }

        private void cancel() {
            this.mTimer.cancel();
        }

        public void fireTimer(Timer timer) {
            CtxPOIMap.this.hidePopup();
        }

        public void cancelTimer(Timer timer) {
        }
    }
}

