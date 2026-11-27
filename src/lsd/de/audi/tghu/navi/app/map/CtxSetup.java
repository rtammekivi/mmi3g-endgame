/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.CtxHidden;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapContentList;
import de.audi.tghu.navi.app.poi.POICategoryManager;

class CtxSetup
extends CtxHidden {
    private static MapContentList sMapContentList;

    CtxSetup() {
        sMapContentList = new MapContentList();
        POICategoryManager.getInstance().registerObserver(sMapContentList);
    }

    void enter() {
        super.enter();
        Context.sInvisibleTimer.cancel();
        this.showMap(true);
        this.unfreezeMap();
    }

    void setSetupDayNightView(int n, boolean bl) {
        super.setSetupDayNightView(n, bl);
        this.switchDayNight();
    }

    void setSetupMapType(int n, boolean bl) {
        super.setSetupMapType(n, bl);
        switch (this.getSetupMapType()) {
            case 0: {
                Map.GetInstance().getDestinationMap().enter();
                break;
            }
            case 1: 
            case 2: {
                Map.GetInstance().getPositionMap().enter();
                this.requestPreferredViewType();
                break;
            }
            case 3: {
                Map.GetInstance().getOverviewMap().enter();
                break;
            }
            default:
        }
    }
}

