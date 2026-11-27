/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.sysapp.NaviProgressMap;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.MVResponse;
import de.audi.tghu.navi.app.map.Map;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.mapviewer.CPMapFlag;
import org.dsi.ifc.mapviewer.CPRect;

class CtxInit
extends Context {
    private boolean mZoomListResponded = false;
    private boolean mViewVisibleResponded = false;
    private boolean mViewFreezeResponded = false;
    private boolean mViewScreenViewPortListResponded = false;

    CtxInit() {
    }

    void enter() {
        super.enter();
        MVRequest.GetInstance().setNotification(new short[]{1}, (DSIListener)MVResponse.GetInstance());
    }

    void updateReady(boolean bl) {
        Navigation.getBenchmarkLogChannel().log(100000, 263300, bl);
        super.updateReady(bl);
        if (bl) {
            OperationManager.getInstance().taskCompleted(NaviProgressMap.TASK_MAP_READY);
            MVRequest.GetInstance().setNotification(new short[]{2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30}, (DSIListener)MVResponse.GetInstance());
        }
    }

    void updateZoomList(float[] fArray) {
        super.updateZoomList(fArray);
        MVRequest.GetInstance().selectView((short)0);
        if (fArray == null) {
            this.getLogChannel().log(1000, 263301);
        }
        this.mZoomListResponded = true;
        this.checkFinished();
    }

    void updateViewVisible(boolean[] blArray) {
        super.updateViewVisible(blArray);
        this.allocateRequestVisibility(blArray);
        this.mViewVisibleResponded = true;
        this.checkFinished();
    }

    void updateViewFreeze(boolean[] blArray) {
        super.updateViewFreeze(blArray);
        this.allocateRequestFreeze(blArray);
        this.switchDisplayContext(1);
        this.mViewFreezeResponded = true;
        this.checkFinished();
    }

    void updateViewScreenViewPort(CPRect[] cPRectArray) {
        super.updateViewScreenViewPort(cPRectArray);
        this.mViewScreenViewPortListResponded = true;
        this.checkFinished();
    }

    private void checkFinished() {
        if (this.mZoomListResponded && this.mViewVisibleResponded && this.mViewFreezeResponded && this.mViewScreenViewPortListResponded) {
            CPMapFlag[] cPMapFlagArray = new CPMapFlag[1];
            cPMapFlagArray[0] = new CPMapFlag();
            MVRequest.GetInstance().configureFlags(1, cPMapFlagArray);
            MVRequest.GetInstance().configureISZ((short)1);
            MVRequest.GetInstance().manoeuvreZoomEnable(false);
            MVRequest.GetInstance().autoZoomEnable(false);
            Map.GetInstance().switchToContext(2);
        }
    }

    void exitMapScreen() {
        this.getLogChannel().log(10000000, "CtxInit#exitMapScreen(): ignoring");
    }
}

