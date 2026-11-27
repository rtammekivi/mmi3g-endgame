/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.map.CtxShown;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;

class CtxPositionMap
extends CtxShown {
    private static int sAutoOrientationThreshold = -1;
    private static int sOrientationThreshold = -1;

    CtxPositionMap() {
    }

    void enter() {
        super.enter();
        GUIInterface.GetInstance().switchToRightSidebar();
        this.requestPreferredViewType();
        MVRequest.GetInstance().setMode(1);
        if (Map.GetInstance().getActiveContextIndex() != 9 && Map.GetInstance().getActiveContextIndex() != 10 && Map.GetInstance().getOldActiveContextIndex() != 11) {
            int n = this.getUserZoomIndex();
            MVRequest.GetInstance().setZoomLevel(n);
            if (n >= 0) {
                GUIInterface.GetInstance().setMagnification(this.getRequestedZoomListIndex());
            }
        }
        this.initOrientationThresholds();
        this.initAdditionalInfos();
        this.showMap(true);
        this.unfreezeMap();
    }

    private void initOrientationThresholds() {
        if (sAutoOrientationThreshold < 0) {
            this.reinitOrientationThresholds();
        }
    }

    private void reinitOrientationThresholds() {
        sAutoOrientationThreshold = this.retriveZoomListIndex(2500.0f);
        sOrientationThreshold = this.retriveZoomListIndex(100000.0f);
    }

    void clearOrientationThresholds() {
        sAutoOrientationThreshold = -1;
    }

    void initAdditionalInfos() {
        super.initAdditionalInfos();
        this.initOrientationAndHotPoint();
    }

    void setSetupOrientation(int n, boolean bl) {
        super.setSetupOrientation(n, bl);
        this.initOrientationAndHotPoint();
    }

    void initOrientationAndHotPoint() {
        this.enableDisableOrientation();
        this.automaticOrientateMap();
    }

    void updateMapOrientation(int n) {
        super.updateMapOrientation(n);
        if (n != 2) {
            this.centerHotPointLowerPart();
        }
    }

    void updateRgActive(boolean bl) {
        super.updateRgActive(bl);
        if (bl && this.getSetupMapType() == 3) {
            Map.GetInstance().switchToContext(11);
            return;
        }
        this.initOrientationAndHotPoint();
    }

    void updateZoomListIndex(int n) {
        super.updateZoomListIndex(n);
        if (this.getZoomEngineState() != 3 && this.getZoomEngineState() != 2) {
            this.setSavedZoomListIndex(n, true);
        }
        this.automaticOrientateMap();
    }

    protected boolean calculateAutomaticOrientation() {
        boolean bl = false;
        if (this.getSetupMapType() != 2) {
            if (this.getSetupOrientation() == 0) {
                bl = true;
            }
            if (this.getSetupOrientation() == 2 && this.getRequestedZoomListIndex() >= sAutoOrientationThreshold) {
                bl = true;
            }
        }
        return bl;
    }

    protected boolean calculateHardOrientation() {
        if (this.getRequestedZoomListIndex() >= sOrientationThreshold) {
            return true;
        }
        return false;
    }

    protected void centerHotPointAndOrientateMap(boolean bl) {
        if (bl) {
            this.centerHotPoint();
            if (this.getMapOrientation() != 2) {
                MVRequest.GetInstance().setOrientation(2);
            }
        } else {
            this.centerHotPointLowerPart();
            if (this.getMapOrientation() != 0) {
                MVRequest.GetInstance().setOrientation(0);
            }
        }
    }

    protected void automaticOrientateMap() {
        boolean bl = this.calculateAutomaticOrientation() || this.calculateHardOrientation();
        this.centerHotPointAndOrientateMap(bl);
    }

    void sdsChangedZoom() {
        super.sdsChangedZoom();
        Map.GetInstance().restartOverviewMapTimer();
    }

    void sdsChangedMapType() {
        super.sdsChangedMapType();
        MVRequest.GetInstance().setZoomLevel(this.getUserZoomIndex());
    }

    void increment(int n, int n2) {
        super.increment(n, n2);
        Map.GetInstance().restartOverviewMapTimer();
    }

    void keyTyped(int n) {
        super.keyTyped(n);
        Map.GetInstance().restartOverviewMapTimer();
    }
}

