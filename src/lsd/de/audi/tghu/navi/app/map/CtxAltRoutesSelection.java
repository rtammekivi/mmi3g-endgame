/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.CtxShown;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.MVRequest;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.map.RouteCalculationHandler;
import de.audi.tghu.navi.app.map.RouteInfo;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.navigation.CalculatedRouteListElement;

class CtxAltRoutesSelection
extends CtxShown {
    private static RefreshETATimer sRefreshETATimer = null;
    private static boolean sIgnoreRouteUpdates = false;
    private static int sAltRouteIndex;

    private final class RefreshETATimer
    implements TimerListener {
        private final Timer mTimer = new Timer(60000L, false, this);

        RefreshETATimer() {
        }

        private void restart() {
            this.mTimer.restart();
        }

        private void cancel() {
            this.mTimer.cancel();
        }

        public void fireTimer(Timer timer) {
            CtxAltRoutesSelection.this.refreshSidebarData();
        }

        public void cancelTimer(Timer timer) {
        }
    }

    CtxAltRoutesSelection() {
        if (sRefreshETATimer == null) {
            sRefreshETATimer = new RefreshETATimer();
        }
    }

    void enter() {
        super.enter();
        sAltRouteIndex = -1;
        GUIInterface gUIInterface = GUIInterface.GetInstance();
        gUIInterface.switchToLeftSidebar();
        this.shutdownAdditionalInfos();
        RouteInfo.GetInstance().hide();
        int n = 0;
        int n2 = 0;
        int n3 = gUIInterface.getScreenWidth() - gUIInterface.getSideBarWidthAR();
        int n4 = gUIInterface.getScreenHeight() - gUIInterface.getStatusBarHeight();
        MVRequest.GetInstance().setZoomArea(new CPRect(n, n2, n3, n4));
        MVRequest.GetInstance().setViewType(0);
        MVRequest.GetInstance().setMode(6);
        MVRequest.GetInstance().setOrientation(2);
        this.displayCurrentRoute();
        this.refreshSidebarData();
        this.showMap(true);
        this.unfreezeMap();
        CtxAltRoutesSelection.sRefreshETATimer.restart();
        RouteCalculationHandler.GetInstance().restartTimerIfCalculationStateIsReady();
    }

    void exit() {
        super.exit();
        CtxAltRoutesSelection.sRefreshETATimer.cancel();
        sIgnoreRouteUpdates = false;
        this.getLogChannel().log(1000000, 263424);
    }

    void displayCurrentRoute() {
        int n = NaviInterface.GetInstance().getIndexOfCalculatedRoutes();
        if (n < 0 || sAltRouteIndex == n) {
            this.getLogChannel().log(10000, 263425, (long)n);
            return;
        }
        MVRequest.GetInstance().rbSelectAlternativeRoute(n);
        sAltRouteIndex = n;
    }

    void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray) {
        super.updateRgCalculatedRoutes(calculatedRouteListElementArray);
        if (sIgnoreRouteUpdates) {
            this.getLogChannel().log(1000000, 263426);
            return;
        }
        this.displayCurrentRoute();
        this.refreshSidebarData();
    }

    private void refreshSidebarData() {
        CalculatedRouteListElement[] calculatedRouteListElementArray = this.getCalculatedRouteListElement();
        GUIInterface.GetInstance().setAltRouteParameters(calculatedRouteListElementArray);
    }

    void updateRgRouteCalculationState(int n) {
        super.updateRgRouteCalculationState(n);
        RouteCalculationHandler.GetInstance().restartTimerIfCalculationStateIsReady();
    }

    void screenVisible() {
        super.screenVisible();
        RouteCalculationHandler.GetInstance().restartTimerIfCalculationStateIsReady();
    }

    void screenHidden() {
        super.screenHidden();
        RouteCalculationHandler.GetInstance().cancelTimer();
    }

    void startCalculatedRoute() {
        super.startCalculatedRoute();
        RouteCalculationHandler.GetInstance().cancelTimer();
        RouteCalculationHandler.GetInstance().startRG();
    }

    private int cutRouteIndex(int n) {
        DSIResponseContainer dSIResponseContainer = DSIResponseContainer.getInstance();
        int n2 = 0;
        if (dSIResponseContainer.getCalculatedRoutes() != null) {
            n2 = dSIResponseContainer.getCalculatedRoutes().length - 1;
        }
        if (n > n2) {
            n = n2;
        }
        if (n < 0) {
            n = 0;
        }
        return n;
    }

    void itemFocused(int n, int n2) {
        super.itemFocused(n, n2);
        RouteCalculationHandler.GetInstance().restartTimerIfCalculationStateIsReady();
        DSIResponseContainer dSIResponseContainer = DSIResponseContainer.getInstance();
        dSIResponseContainer.setIndexOfCalculatedRoutes(this.cutRouteIndex(n2));
        if (dSIResponseContainer.getCalculatedRoutes() == null || dSIResponseContainer.getCalculatedRoutes().length == 0) {
            return;
        }
        this.displayCurrentRoute();
    }

    void itemSelected(int n, int n2) {
        if (n == 40601) {
            DSIResponseContainer.getInstance().setIndexOfCalculatedRoutes(this.cutRouteIndex(n2));
            CommandList commandList = this.startRouteGuidance(false);
            commandList.execute("CtxAltRoutesSelection#keyPressed");
        } else {
            super.itemSelected(n, n2);
        }
    }

    void keyPressed(int n) {
        super.keyPressed(n);
        if (n == 40277) {
            RouteCalculationHandler.GetInstance().cancelTimer();
            this.setSelectingAltRoutesInProgress(false);
            Map.GetInstance().switchToContext(3);
        }
    }

    CommandList startRouteGuidance(boolean bl) {
        this.getLogChannel().log(1000000, 263427);
        sIgnoreRouteUpdates = true;
        RouteCalculationHandler.GetInstance().cancelTimer();
        this.setSelectingAltRoutesInProgress(false);
        CommandList commandList = NaviInterface.GetInstance().startGuidanceCalculatedRoute(bl);
        return commandList;
    }

    void updateRgActive(boolean bl) {
        super.updateRgActive(bl);
        if (bl) {
            Map.GetInstance().switchToAShownContext();
        }
    }

    void exitMapScreen() {
        super.exitMapScreen();
        this.getLogChannel().log(10000000, "CtxAltRoutesSelection#exitMapScreen(): Route calculation is currently active");
        Context.sRouteCalculationActive = true;
    }

    void enterNavSetup() {
        super.enterNavSetup();
        this.getLogChannel().log(10000000, "CtxAltRoutesSelection#enterNavSetup(): Route calculation is currently active");
        Context.sRouteCalculationActive = true;
    }
}
