/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.map.CtxManoeuvrezoomPositionMap;
import de.audi.tghu.navi.app.map.MVRequest;

class CtxAutozoomPositionMap
extends CtxManoeuvrezoomPositionMap {
    CtxAutozoomPositionMap() {
    }

    void enter() {
        super.enter();
        this.setZoomIndex(this.getAutoZoomIndex());
    }

    protected void setPendingZoomLevel() {
        super.setPendingZoomLevel();
        this.setZoomIndex(this.getAutoZoomIndex());
    }

    private boolean setZoomIndex(int n) {
        this.getLogChannel().log(1000000, "CtxAutozoomPositionMap#setZoomIndex() - considering %1", (long)n);
        if (this.getSetupAutoZoom() == -1 && this.getZoomEngineState() == 2) {
            if (CtxManoeuvrezoomPositionMap.sZoomTemporarilyDisabled) {
                this.getLogChannel().log(1000000, "CtxAutozoomPositionMap#setZoomIndex() - storing (user is in control)");
                return false;
            }
            this.getLogChannel().log(1000000, "CtxAutozoomPositionMap#setZoomIndex() - setting");
            MVRequest.GetInstance().setZoomLevel(n);
            return true;
        }
        return false;
    }

    void updateRecommendedZoom(float f) {
        super.updateRecommendedZoom(f);
        this.setZoomIndex(this.getAutoZoomIndex());
    }
}

