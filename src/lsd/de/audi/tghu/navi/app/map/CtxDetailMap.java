/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.CtxManoeuvrezoomPositionMap;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;

public class CtxDetailMap
extends CtxManoeuvrezoomPositionMap {
    private static int sSavedZoomIndex = -1;

    void enter() {
        super.enter();
        MVRequest.GetInstance().setViewType(0);
        sSavedZoomIndex = this.getSavedZoomListIndex();
        int n = this.retriveZoomListIndex(1000.0f);
        MVRequest.GetInstance().setZoomLevel(n);
        this.setUserZoomIndex(n);
    }

    void exit() {
        super.exit();
        if (sSavedZoomIndex >= 0) {
            MVRequest.GetInstance().setZoomLevel(sSavedZoomIndex);
            this.setUserZoomIndex(sSavedZoomIndex);
        }
    }

    void updateZoomEngineState(int n) {
        super.updateZoomEngineState(n);
        if (n == 3 && (this.getSetupAutoZoom() == 0 || this.getSetupAutoZoom() == -1)) {
            Context.sManoeuvreZoomDisabledWithReturn = false;
            Map.GetInstance().switchToContext(10);
            Map.GetInstance().getActiveContext().setSwitchbackToDetailMap(true);
        }
    }

    void increment(int n, int n2) {
        sSavedZoomIndex = -1;
        Map.GetInstance().switchToAShownContext();
        this.requestPreferredViewType();
        super.increment(n, n2);
    }

    void sdsChangedZoom() {
        sSavedZoomIndex = -1;
        Map.GetInstance().switchToAShownContext();
        this.requestPreferredViewType();
        super.sdsChangedZoom();
    }
}

