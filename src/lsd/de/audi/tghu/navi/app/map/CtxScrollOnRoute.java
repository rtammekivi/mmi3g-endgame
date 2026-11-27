// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.map;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import org.dsi.ifc.mapviewer.ViewPort;

class CtxScrollOnRoute extends CtxFreeMap
{
    private static InfoTimer sInfoTimer;
    
    CtxScrollOnRoute() {
        if (CtxScrollOnRoute.sInfoTimer == null) {
            CtxScrollOnRoute.sInfoTimer = new InfoTimer();
        }
    }
    
    void enter() {
        super.enter();
        this.shutdownAdditionalInfos();
        RouteInfo.GetInstance().hide();
        this.requestPreferredViewType();
        MVRequest.GetInstance().setMode(5);
        if (CtxFreeMap.sNeedToSetScrollOnRoutePosition) {
            CtxFreeMap.sNeedToSetScrollOnRoutePosition = false;
            int n = 1;
            if (this.getSetupMapType() == 0 && this.getRGActive()) {
                n = 0;
            }
            MVRequest.GetInstance().rbSetPosition(n);
        }
        final GUIInterface getInstance = GUIInterface.GetInstance();
        final int screenWidth = getInstance.getScreenWidth();
        int screenHeight = getInstance.getScreenHeight();
        if (this.getSetupMapType() == 2) {
            screenHeight += 135;
        }
        this.setCrosshair(screenWidth >> 1, screenHeight >> 1);
        this.centerHotPointForCrossHairMap();
        this.showMap(true);
        this.unfreezeMap();
        getInstance.setPressed(40296, true);
    }
    
    void exit() {
        super.exit();
        GUIInterface.GetInstance().setPressed(40296, false);
        CtxScrollOnRoute.sInfoTimer.cancel();
    }
    
    void updateViewPort(final ViewPort viewPort) {
        super.updateViewPort(viewPort);
        CtxScrollOnRoute.sInfoTimer.restart();
    }
    
    void joystick(final int n, final int n2) {
    }
    
    void keyPressed(final int n) {
        switch (n) {
            case 40296: {
                Map.GetInstance().switchToContext(13);
                break;
            }
            default: {
                super.keyPressed(n);
                break;
            }
        }
    }
    
    void keyReleased(final int n) {
        super.keyReleased(n);
        if (n == 40296) {
            Map.GetInstance().switchToContext(13);
        }
    }
    
    void increment(final int n, final int n2) {
        if (n == 40296) {
            final boolean b = n2 > 0;
            final int n3 = b ? n2 : (-n2);
            if (b) {
                for (int i = 0; i < n3; ++i) {
                    MVRequest.GetInstance().rbSelectNextSegment();
                }
            }
            else {
                for (int j = 0; j < n3; ++j) {
                    MVRequest.GetInstance().rbSelectPreviousSegment();
                }
            }
        }
        super.increment(n, n2);
    }
    
    static {
        CtxScrollOnRoute.sInfoTimer = null;
    }
    
    private final class InfoTimer implements TimerListener
    {
        private final Timer mTimer;
        
        InfoTimer() {
            this.mTimer = new Timer(250L, true, this);
        }
        
        private void restart() {
            this.mTimer.restart();
        }
        
        private void cancel() {
            this.mTimer.cancel();
        }
        
        public void fireTimer(final Timer timer) {
            MVRequest.GetInstance().getInfoForPosition();
        }
        
        public void cancelTimer(final Timer timer) {
        }
    }
}
