// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.map;

import org.dsi.ifc.mapviewer.PoiTypeVisibility;

public class CtxSpeedAndFlowMap extends CtxFreeMap
{
    private static boolean sCrosshairMode;
    
    void enter() {
        super.enter();
        this.shutdownAdditionalInfos();
        RouteInfo.GetInstance().hide();
        MVRequest.GetInstance().setViewType(0);
        int mode = 2;
        if (CtxSpeedAndFlowMap.sCrosshairMode) {
            mode = 3;
        }
        MVRequest.GetInstance().setMode(mode);
        MVRequest.GetInstance().setRotation((short)0);
        MVRequest.GetInstance().showSpeedAndFlow(true);
        this.showTMC(true);
        final PoiTypeVisibility[] poiVisible = this.getPoiVisible();
        if (poiVisible != null) {
            for (int i = 0; i < poiVisible.length; ++i) {
                poiVisible[i].visible = false;
            }
            MVRequest.GetInstance().configureVisiblePOIs(poiVisible);
        }
        final int retriveZoomListIndex = this.retriveZoomListIndex(10000.0f);
        MVRequest.GetInstance().setZoomLevel(retriveZoomListIndex);
        GUIInterface.GetInstance().setMagnification(retriveZoomListIndex);
        this.showMap(true);
        this.unfreezeMap();
    }
    
    void exit() {
        super.exit();
        MVRequest.GetInstance().showSpeedAndFlow(false);
    }
    
    void joystick(final int n, final int n2) {
        super.joystick(n, n2);
        if (n2 != -1 && !CtxSpeedAndFlowMap.sCrosshairMode) {
            CtxSpeedAndFlowMap.sCrosshairMode = true;
            MVRequest.GetInstance().setMode(3);
        }
    }
    
    void keyPressed(final int n) {
        switch (n) {
            case 40276: {
                if (!CtxSpeedAndFlowMap.sCrosshairMode) {
                    CtxSpeedAndFlowMap.sCrosshairMode = true;
                    MVRequest.GetInstance().setMode(3);
                    break;
                }
                break;
            }
            case 40046: {
                if (CtxSpeedAndFlowMap.sCrosshairMode) {
                    CtxSpeedAndFlowMap.sCrosshairMode = false;
                    MVRequest.GetInstance().setMode(2);
                    break;
                }
                GUIInterface.GetInstance().fireModelEvent(n);
                break;
            }
            default: {
                super.keyPressed(n);
                break;
            }
        }
    }
    
    static {
        CtxSpeedAndFlowMap.sCrosshairMode = false;
    }
}
