/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.CtxPositionMap;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;

class CtxManoeuvrezoomPositionMap
extends CtxPositionMap {
    private static ZoomDisableTimer sZoomDisableTimer = null;
    protected static boolean sZoomTemporarilyDisabled = false;
    private static boolean sZoomTimerActivateMZ = false;
    private static boolean sZoomTimerDeactivateMZ = false;
    private static int sSavedOrientationWhileManoeuver = -1;
    private static boolean sCitymodelVisible = false;

    private final class ZoomDisableTimer
    implements TimerListener {
        private final Timer mTimer = new Timer(10000L, true, this);

        ZoomDisableTimer() {
            sZoomTemporarilyDisabled = false;
        }

        private void restart() {
            CtxManoeuvrezoomPositionMap.this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#ZoomDisableTimer#restart() - timer restarted");
            sZoomTemporarilyDisabled = true;
            this.mTimer.restart();
        }

        private void cancel() {
            CtxManoeuvrezoomPositionMap.this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#ZoomDisableTimer#cancel() - timer cancelled");
            sZoomTemporarilyDisabled = false;
            CtxManoeuvrezoomPositionMap.sZoomTimerActivateMZ = false;
            CtxManoeuvrezoomPositionMap.sZoomTimerDeactivateMZ = false;
            this.mTimer.cancel();
        }

        public void fireTimer(Timer timer) {
            CtxManoeuvrezoomPositionMap.this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#ZoomDisableTimer#fireTimer() - timer fired");
            sZoomTemporarilyDisabled = false;
            if (sZoomTimerActivateMZ) {
                CtxManoeuvrezoomPositionMap.this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#ZoomDisableTimer#fireTimer() - activating manoeuvre zoom");
                CtxManoeuvrezoomPositionMap.sZoomTimerActivateMZ = false;
                CtxManoeuvrezoomPositionMap.this.activateManoeuvreZoom();
            } else if (sZoomTimerDeactivateMZ) {
                CtxManoeuvrezoomPositionMap.this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#ZoomDisableTimer#fireTimer() - deactivating manoeuvre zoom");
                CtxManoeuvrezoomPositionMap.sZoomTimerDeactivateMZ = false;
                CtxManoeuvrezoomPositionMap.this.restoreState();
                CtxManoeuvrezoomPositionMap.this.switchBackToPreviousMapIfNecessary();
            } else {
                CtxManoeuvrezoomPositionMap.this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#ZoomDisableTimer#fireTimer() - setting pending zoom level");
                CtxManoeuvrezoomPositionMap.this.setPendingZoomLevel();
            }
        }

        public void cancelTimer(Timer timer) {
        }
    }

    CtxManoeuvrezoomPositionMap() {
        if (sZoomDisableTimer == null) {
            sZoomDisableTimer = new ZoomDisableTimer();
        }
    }

    void enter() {
        super.enter();
        this.saveState();
        if (!Context.sManoeuvreZoomDisabledWithReturn && this.getZoomEngineState() == 3) {
            this.activateManoeuvreZoom();
        } else {
            this.restoreState();
            GUIInterface.GetInstance().setMagnification(this.getZoomListIndex());
            this.switchBackToPreviousMapIfNecessary();
        }
    }

    void exit() {
        super.exit();
        int n = Map.GetInstance().getActiveContextIndex();
        if (n != 13 && n != 12 && n != 8 && n != 11) {
            this.restoreState();
            this.initOrientationAndHotPoint();
        } else {
            this.restoreCityModel();
            if (n == 12) {
                this.restoreOrientation();
            }
        }
        CtxManoeuvrezoomPositionMap.sZoomDisableTimer.cancel();
    }

    void sdsChangedZoom() {
        super.sdsChangedZoom();
        CtxManoeuvrezoomPositionMap.sZoomDisableTimer.restart();
    }

    void sdsChangedMapType() {
        if (Context.sManoeuvreZoomDisabledWithReturn || this.getZoomEngineState() != 3) {
            super.sdsChangedMapType();
        }
    }

    void setSetupOrientation(int n, boolean bl) {
        super.setSetupOrientation(n, bl);
        this.saveState();
    }

    protected void activateOrientationAccordingToSetup() {
        if (Context.sManoeuvreZoomDisabledWithReturn || this.getZoomEngineState() != 3) {
            super.activateOrientationAccordingToSetup();
        }
    }

    void increment(int n, int n2) {
        super.increment(n, n2);
        if (n == 40284) {
            CtxManoeuvrezoomPositionMap.sZoomDisableTimer.restart();
        }
    }

    void keyPressed(int n) {
        if (!Context.sManoeuvreZoomDisabledWithReturn && n == 40277 && this.getZoomEngineState() == 3) {
            Context.sManoeuvreZoomDisabledWithReturn = true;
            this.restoreState();
            this.switchBackToPreviousMapIfNecessary();
        } else {
            super.keyPressed(n);
        }
    }

    protected void setPendingZoomLevel() {
        this.setZoomIndex(this.getManoeuvreZoomIndex());
    }

    private boolean setZoomIndex(int n) {
        this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#setZoomIndex() - considering %1", (long)n);
        int n2 = this.getUserZoomIndex();
        this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#setZoomIndex() - (userzoom = %1)", (long)n2);
        if (this.getSetupAutoZoom() == -1) {
            n2 = this.getRequestedZoomListIndex();
            this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#setZoomIndex() - (autozoom = %1)", (long)n2);
        }
        if (this.getSetupMapType() == 3 || this.getSetupMapType() == 0) {
            n2 = Integer.MAX_VALUE;
        }
        if (n < 0 || this.getManoeuvreZoomIndex() < 0 || n >= n2) {
            this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#setZoomIndex() - ignoring (user/auto zoom (%1) < recommended zoom (%2))", (long)n2, (long)n);
            return false;
        }
        if (this.getZoomEngineState() == 3) {
            this.getLogChannel().log(1000000, 263151);
            if (sZoomTemporarilyDisabled || Context.sManoeuvreZoomDisabledWithReturn) {
                this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#setZoomIndex() - NOT setting (user is in control)");
                return false;
            }
            this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#setZoomIndex() - setting");
            MVRequest.GetInstance().setZoomLevel(n);
            return true;
        }
        return false;
    }

    void updateZoomEngineState(final int n) {
        super.updateZoomEngineState(n);
        this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#updateZoomEngineState() - zoom engine state = %1", n);
        switch (n) {
            case 3: {
                Context.sManoeuvreZoomDisabledWithReturn = false;
                if (CtxManoeuvrezoomPositionMap.sZoomTemporarilyDisabled) {
                    CtxManoeuvrezoomPositionMap.sZoomTimerActivateMZ = true;
                    CtxManoeuvrezoomPositionMap.sZoomTimerDeactivateMZ = false;
                    break;
                }
                this.clearManoeuvreZoomIndex();
                this.activateManoeuvreZoom();
                break;
            }
            default: {
                if (CtxManoeuvrezoomPositionMap.sZoomTemporarilyDisabled) {
                    CtxManoeuvrezoomPositionMap.sZoomTimerActivateMZ = false;
                    CtxManoeuvrezoomPositionMap.sZoomTimerDeactivateMZ = true;
                    break;
                }
                if (!this.switchBackToPreviousMapIfNecessary()) {
                    this.restoreState();
                    break;
                }
                break;
            }
        }
    }

    void updateRecommendedZoom(float f) {
        super.updateRecommendedZoom(f);
        if (this.setZoomIndex(this.getManoeuvreZoomIndex()) && sCitymodelVisible) {
            MVRequest.GetInstance().setCitymodelVisible(false);
            sCitymodelVisible = false;
        }
    }

    protected void automaticOrientateMap() {
        if (Context.sManoeuvreZoomDisabledWithReturn || this.getZoomEngineState() != 3) {
            super.automaticOrientateMap();
        } else {
            boolean bl = this.calculateHardOrientation();
            this.centerHotPointAndOrientateMap(bl);
        }
    }

    private void saveState() {
        sSavedOrientationWhileManoeuver = this.getSetupOrientation();
        this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#saveState() - saving orientation = %1", (long)sSavedOrientationWhileManoeuver);
    }

    private void restoreCityModel() {
        if (this.getSetup3DBuildings()) {
            this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#restoreCityModel() - restoring city model (3D buildings) = true");
            MVRequest.GetInstance().setCitymodelVisible(true);
            sCitymodelVisible = true;
        }
    }

    private void restoreZoomLevel() {
        int zoomLevel;
        if (this.getZoomEngineState() == 2 && this.getSetupAutoZoom() == -1) {
            zoomLevel = this.getAutoZoomIndex();
        }
        else {
            zoomLevel = this.getUserZoomIndex();
        }
        this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#restoreZoomLevel() - restoring zoom index = %1", zoomLevel);
        MVRequest.GetInstance().setZoomLevel(zoomLevel);
    }

    private void restoreOrientation() {
        if (sSavedOrientationWhileManoeuver >= 0) {
            this.getLogChannel().log(1000000, "CtxManoeuvrezoomPositionMap#restoreOrientation() - restoring orientation = %1", (long)sSavedOrientationWhileManoeuver);
            this.setSetupOrientation(sSavedOrientationWhileManoeuver, false);
            this.initOrientationAndHotPoint();
        }
    }

    private void restoreState() {
        this.restoreCityModel();
        this.restoreZoomLevel();
        this.restoreOrientation();
    }

    private void activateManoeuvreZoom() {
        this.saveState();
        if (this.setZoomIndex(this.getManoeuvreZoomIndex())) {
            MVRequest.GetInstance().setCitymodelVisible(false);
            sCitymodelVisible = false;
        }
        MVRequest.GetInstance().setOrientation(0);
    }

    private boolean switchBackToPreviousMapIfNecessary() {
        boolean bl = false;
        if (this.getSwitchbackToOverviewMap()) {
            if (this.getRGActive()) {
                Map.GetInstance().switchToContext(11);
                bl = true;
            }
            this.setSwitchbackToOverviewMap(false);
        } else if (this.getSwitchbackToDestinationMap()) {
            Map.GetInstance().switchToContext(12);
            this.setSwitchbackToDestinationMap(false);
            bl = true;
        } else if (this.getSwitchbackToDetailMap()) {
            Map.GetInstance().switchToContext(8);
            this.setSwitchbackToDetailMap(false);
            bl = true;
        }
        return bl;
    }

    protected boolean getAutozoomTemporarilyDisabled() {
        return sZoomTemporarilyDisabled;
    }
}
