/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.CtxShown;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;

class CtxOverviewMap
extends CtxShown {
    private static SwitchBackTimer sSwitchBackTimer = null;

    CtxOverviewMap() {
        if (sSwitchBackTimer == null) {
            sSwitchBackTimer = new SwitchBackTimer();
        }
    }

    void enter() {
        super.enter();
        GUIInterface.GetInstance().switchToRightSidebar();
        GUIInterface.GetInstance().enableOrientation(false);
        GUIInterface.GetInstance().setMagnification(this.getZoomListIndex());
        MVRequest.GetInstance().setViewType(0);
        MVRequest.GetInstance().setMode(0);
        MVRequest.GetInstance().setOrientation(2);
        this.initAdditionalInfos();
        if (!(Context.sManoeuvreZoomDisabledWithReturn || Map.GetInstance().getActiveContextIndex() == 4 || this.getZoomEngineState() != 3 || this.getSetupAutoZoom() != 0 && this.getSetupAutoZoom() != -1)) {
            Map.GetInstance().getActiveContext().setSwitchbackToOverviewMap(true);
            Map.GetInstance().switchToContext(10);
        }
        this.showMap(true);
        this.unfreezeMap();
    }

    void updateRgActive(boolean bl) {
        super.updateRgActive(bl);
        if (!bl) {
            Map.GetInstance().switchToContext(7);
        }
    }

    void initAdditionalInfos() {
        super.initAdditionalInfos();
        this.setVisibleArea();
    }

    void updateZoomEngineState(int n) {
        super.updateZoomEngineState(n);
        if (n == 3 && (this.getSetupAutoZoom() == 0 || this.getSetupAutoZoom() == -1)) {
            Context.sManoeuvreZoomDisabledWithReturn = false;
            Map.GetInstance().switchToContext(10);
            Map.GetInstance().getActiveContext().setSwitchbackToOverviewMap(true);
        }
    }

    void sdsSetZoomLevel(int n) {
        this.freezeMapLevel1();
        Map.GetInstance().switchToContext(7);
        CtxOverviewMap.sSwitchBackTimer.restart();
        super.sdsSetZoomLevel(n);
        this.unfreezeMapLevel1();
    }

    void increment(int n, int n2) {
        if (n == 40284) {
            Map.GetInstance().switchToContext(7);
            CtxOverviewMap.sSwitchBackTimer.restart();
        }
        super.increment(n, n2);
    }

    void restartTimer() {
        if (sSwitchBackTimer.mActive) {
            CtxOverviewMap.sSwitchBackTimer.restart();
        }
    }

    void cancelTimer() {
        if (sSwitchBackTimer.mActive) {
            CtxOverviewMap.sSwitchBackTimer.cancel();
        }
    }

    private final class SwitchBackTimer
    implements TimerListener {
        private final Timer mTimer = new Timer(15000L, true, this);
        private boolean mActive = false;

        SwitchBackTimer() {
        }

        private void restart() {
            this.mTimer.restart();
            this.mActive = true;
        }

        public void fireTimer(Timer timer) {
            this.mActive = false;
            if (CtxOverviewMap.this.getSetupMapType() == 3 && CtxOverviewMap.this.getRGActive()) {
                Map.GetInstance().switchToContext(11);
            }
        }

        private void cancel() {
            this.mTimer.cancel();
        }

        public void cancelTimer(Timer timer) {
            this.mActive = false;
        }
    }
}

