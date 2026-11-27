/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.interapp.maptmc.MapService;
import de.audi.atip.interapp.maptmc.MapTmcMessage;
import de.audi.tghu.navi.app.map.CtxFreeMap;
import de.audi.tghu.navi.app.map.CtxShown;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.RouteInfo;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.CPRect;

class CtxTMCMap
extends CtxFreeMap
implements MapService {
    private static String sMessage = null;
    private static CPPosInfo sPositionInfo = null;
    private static long sMessageId = -1L;

    CtxTMCMap() {
    }

    void enter() {
        super.enter();
        sMessage = null;
        sMessageId = -1L;
        this.shutdownAdditionalInfos();
        RouteInfo.GetInstance().hide();
        MVRequest.GetInstance().setViewType(0);
        MVRequest.GetInstance().setMode(2);
        MVRequest.GetInstance().setRotation((short)0);
        this.showTMC(true);
        GUIInterface gUIInterface = GUIInterface.GetInstance();
        int n = gUIInterface.getScreenWidth();
        int n2 = gUIInterface.getScreenHeight();
        MVRequest.GetInstance().setZoomArea(new CPRect(0, 0, n, n2));
    }

    void exit() {
        super.exit();
        this.freezeMap();
        this.getLogChannel().log(10000000, "CtxTMCMap#exit(): restore position = %1, zoom = %2, rotation = %3", (Object)CtxFreeMap.sOldLocationAfterTMCMap, (long)CtxFreeMap.sSavedZoomIndexAfterTMCMap, (long)CtxFreeMap.sSavedRotationAfterTMCMap);
        if (CtxFreeMap.sOldLocationAfterTMCMap != null) {
            MVRequest.GetInstance().setMapPosition(CtxFreeMap.sOldLocationAfterTMCMap);
        }
        if (CtxFreeMap.sSavedZoomIndexAfterTMCMap >= 0) {
            MVRequest.GetInstance().setZoomLevel(CtxFreeMap.sSavedZoomIndexAfterTMCMap);
            this.setUserZoomIndex(CtxFreeMap.sSavedZoomIndexAfterTMCMap);
        }
        MVRequest.GetInstance().setRotation(CtxFreeMap.sSavedRotationAfterTMCMap);
    }

    void updateViewFreeze(boolean[] blArray) {
        super.updateViewFreeze(blArray);
        if (!blArray[this.getCurrentViewIndex()] && sMessage != null) {
            this.showPopupAfterTimeout(sMessage, this.getCrosshairX(), this.getCrosshairY(), sPositionInfo);
        }
    }

    public void mapEntered(int n) {
        this.getLogChannel().log(1000000, 263157, (long)n);
        int n2 = Map.GetInstance().getActiveContextIndex();
        if (n2 == 1 || n2 == 2) {
            this.getLogChannel().log(10000, 263158);
            return;
        }
        switch (n) {
            case 0: {
                Map.GetInstance().switchToContext(19);
                break;
            }
            case 1: {
                Map.GetInstance().switchToContext(20);
                break;
            }
            default:
        }
    }

    public void mapLeft() {
        this.getLogChannel().log(1000000, 263159);
        Map.GetInstance().switchToContext(3);
    }

    public void showTmcMessage(int n, MapTmcMessage mapTmcMessage) {
        this.getLogChannel().log(1000000, 263160, (Object)mapTmcMessage.getEventText()[0], (long)n);
        if (sMessageId != mapTmcMessage.getMessageID()) {
            this.freezeMap();
            int n2 = this.retriveZoomListIndex(3000.0f);
            MVRequest.GetInstance().setZoomLevel(n2);
            GUIInterface.GetInstance().setMagnification(n2);
            MVRequest.GetInstance().setMapPosition(new CPNavLocationWgs84((int)mapTmcMessage.getGeoPosLongitude(), (int)mapTmcMessage.getGeoPosLatitude()));
            this.showMap(true);
            this.unfreezeMap();
            sMessageId = mapTmcMessage.getMessageID();
            sMessage = null;
        }
        if (sMessage == null || !sMessage.equals(mapTmcMessage.getEventText()[0])) {
            this.hidePopup();
            CtxShown.sPopupMode = 0;
            sMessage = mapTmcMessage.getEventText()[0];
            sPositionInfo = new CPPosInfo(4, 0L, null, null, "");
        }
    }

    void increment(int n, int n2) {
        super.increment(n, n2);
        if (sMessage != null) {
            this.showPopup(sMessage, this.getCrosshairX(), this.getCrosshairY(), sPositionInfo);
        }
    }

    void itemSelected(int n, int n2) {
        if (n != 40276) {
            super.itemSelected(n, n2);
        }
    }

    public void enableAutomaticRouteDiversion(boolean bl) {
        this.getLogChannel().log(1000000, 263161, bl);
        super.enableAutomaticRouteDiversion(bl);
    }

    void updateZoomListIndex(int n) {
    }

    void updateMapOrientation(int n) {
    }

    void updateMapPosition(CPNavLocationWgs84 cPNavLocationWgs84) {
    }

    void updateInfoForPosition(CPPosInfo[] cPPosInfoArray) {
    }

    void setUserZoomIndex(int n) {
    }
}

