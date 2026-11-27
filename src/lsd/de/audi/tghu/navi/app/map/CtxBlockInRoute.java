// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.mapviewer.RouteBrowserInfo;

class CtxBlockInRoute extends CtxShown
{
    private static boolean sStartPoint;
    
    void enter() {
        super.enter();
        if (this.getMapMode() != 8) {
            this.shutdownAdditionalInfos();
            RouteInfo.GetInstance().hide();
            MVRequest.GetInstance().setViewType(0);
            MVRequest.GetInstance().setMode(8);
            GUIInterface.GetInstance().setSidebarBlockChoice(1);
            CtxBlockInRoute.sStartPoint = false;
            MVRequest.GetInstance().rbStartOfSelection();
            MVRequest.GetInstance().rbSelectNextSegment();
            this.setVisibleArea();
        }
        this.showMap(true);
        this.unfreezeMap();
    }
    
    void updateRBInfoOfSelectedSegments(final RouteBrowserInfo routeBrowserInfo) {
        super.updateRBInfoOfSelectedSegments(routeBrowserInfo);
        final long lengthOfSelectedSegments = this.getRBInfoOfSelectedSegments().getLengthOfSelectedSegments();
        final String name = this.getRBInfoOfSelectedSegments().getName();
        GUIInterface.GetInstance().setBlockInRouteData(name, lengthOfSelectedSegments);
        this.getLogChannel().log(1000000, 263302, name, Util.formatDistance((int)lengthOfSelectedSegments, 1));
    }
    
    void updateRgActive(final boolean b) {
        super.updateRgActive(b);
        if (!b) {
            GUIInterface.GetInstance().leaveBlockInRouteScreen(false);
            MVRequest.GetInstance().rbUnblockAllSegments();
            Map.GetInstance().getActiveContext().setBlockInRouteInProgress(false);
            Map.GetInstance().switchToContext(3);
        }
    }
    
    void keyPressed(final int n) {
        switch (n) {
            case 40449: {
                GUIInterface.GetInstance().leaveBlockInRouteScreen(false);
                MVRequest.GetInstance().rbUnblockAllSegments();
                Map.GetInstance().getActiveContext().setBlockInRouteInProgress(false);
                Map.GetInstance().switchToContext(3);
                break;
            }
            case 40496: {
                MVRequest.GetInstance().rbBlockSegments();
                GUIInterface.GetInstance().leaveBlockInRouteScreen(true);
                Map.GetInstance().getActiveContext().setBlockInRouteInProgress(false);
                Map.GetInstance().switchToContext(3);
                break;
            }
            default:
        }
    }
    
    void increment(final int n, final int n2) {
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
}
