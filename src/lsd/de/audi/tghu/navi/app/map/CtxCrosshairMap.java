/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.map.CtxFreeMap;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapConsts;
import de.audi.tghu.navi.app.map.RouteInfo;
import org.dsi.ifc.mapviewer.CPRect;

class CtxCrosshairMap
extends CtxFreeMap
implements MapConsts {
    private static int sOrientationThreshold = -1;

    CtxCrosshairMap() {
    }

    void enter() {
        this.freezeMap();
        this.requestPreferredViewType();
        int n = Map.GetInstance().getOldActiveContextIndex();
        if (n == 11) {
            MVRequest.GetInstance().setMode(2);
        }
        GUIInterface gUIInterface = GUIInterface.GetInstance();
        int n2 = gUIInterface.getScreenWidth();
        int n3 = gUIInterface.getScreenHeight();
        if (this.getSetupMapType() == 2) {
            n3 += 135;
        }
        MVRequest.GetInstance().setZoomArea(new CPRect(0, 0, n2, n3));
        MVRequest.GetInstance().setMode(3);
        this.centerHotPointForCrossHairMap();
        super.enter();
        this.setCrosshair(n2 >> 1, n3 >> 1);
        if (sOrientationThreshold < 0) {
            sOrientationThreshold = this.retriveZoomListIndex(100000.0f);
        }
        this.enableDisableOrientation();
        GUIInterface.GetInstance().switchToRightSidebar();
        this.shutdownAdditionalInfos();
        RouteInfo.GetInstance().hide();
        GUIInterface.GetInstance().setTopBarVisible(true);
        this.showMap(true);
        this.unfreezeMap();
    }

    void exit() {
        super.exit();
        GUIInterface.GetInstance().setTopBarVisible(false);
        this.joystick(0, -1);
        CtxFreeMap.sOldLocationAfterTMCMap = this.getMapPosition();
        CtxFreeMap.sSavedZoomIndexAfterTMCMap = this.getSavedZoomListIndex();
        CtxFreeMap.sSavedRotationAfterTMCMap = this.getMapRotation();
        this.getLogChannel().log(10000000, "CtxCrosshairMap#exit(): saved position = %1, zoom = %2, rotation = %3", (Object)CtxFreeMap.sOldLocationAfterTMCMap, (long)CtxFreeMap.sSavedZoomIndexAfterTMCMap, (long)CtxFreeMap.sSavedRotationAfterTMCMap);
    }

    void updateViewFreeze(boolean[] blArray) {
        super.updateViewFreeze(blArray);
        if (!blArray[this.getCurrentViewIndex()]) {
            MVRequest.GetInstance().getNumberOfPOIs();
            MVRequest.GetInstance().getInfoForPosition();
        }
    }

    void updateNumberOfPOIs(long l) {
        super.updateNumberOfPOIs(l);
        GUIInterface.GetInstance().enablePOIInfo(l > 0L);
    }

    void keyPressed(int n) {
        switch (n) {
            case 40277: {
                Map.GetInstance().switchToAShownContext();
                break;
            }
            default: {
                super.keyPressed(n);
            }
        }
    }

    void updateZoomListIndex(int n) {
        super.updateZoomListIndex(n);
    }

    private void automaticOrientateMap() {
        boolean bl = false;
        if (this.getSetupMapType() != 2 && (this.getSetupOrientation() == 0 || this.getSetupOrientation() == 2)) {
            bl = true;
        }
        if (this.getRequestedZoomListIndex() >= sOrientationThreshold) {
            bl = true;
        }
        if (bl) {
            if (this.getMapOrientation() != 2) {
                MVRequest.GetInstance().setOrientation(2);
            }
        } else if (this.getMapOrientation() != 0) {
            MVRequest.GetInstance().setOrientation(0);
        }
    }

    void exitMapScreen() {
        super.exitMapScreen();
        this.getLogChannel().log(10000000, "CtxCrosshairMap#exitMapScreen(): forceContext to cCrosshairMap (%1)", 13L);
        Map.GetInstance().forceContext(13);
    }
}

