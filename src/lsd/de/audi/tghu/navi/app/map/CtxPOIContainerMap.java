/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.map.CtxPOIMap;
import de.audi.tghu.navi.app.map.MVRequest;

class CtxPOIContainerMap
extends CtxPOIMap {
    CtxPOIContainerMap() {
    }

    void enter() {
        super.enter();
        long l = this.getPOIContainerId();
        if (l != -1L) {
            MVRequest.GetInstance().unpackPOIContainer(l);
        }
    }

    void exit() {
        super.exit();
        MVRequest.GetInstance().packPOIContainer();
        this.packPOIContainer();
    }
}

