/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.MapConsts;
import org.dsi.ifc.mapviewer.CPAvailableRoute;
import org.dsi.ifc.mapviewer.CPNavSegmentID;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.SegmentID;

class RouteCalculationHandler
implements MapConsts {
    private static StartRGTimer sStartRGTimer = null;
    private static RouteCalculationHandler sInstance = null;
    private static Object sMutex1 = new Object();
    private static boolean sAvailableRoutesValid = false;
    private static boolean sCalculatedRoutesValid = false;
    private static boolean sCurrentSegmentIDListValid = false;
    private static boolean sMatchingRoutesFound = false;

    static synchronized RouteCalculationHandler GetInstance() {
        if (sInstance == null) {
            sInstance = new RouteCalculationHandler();
        }
        return sInstance;
    }

    private RouteCalculationHandler() {
        if (sStartRGTimer == null) {
            sStartRGTimer = new StartRGTimer();
        }
    }

    void restartTimerIfCalculationStateIsReady() {
        RouteCalculationHandler.sStartRGTimer.restartIfCalculationStateIsReady();
    }

    void cancelTimer() {
        RouteCalculationHandler.sStartRGTimer.cancel();
    }

    void activate() {
        Map.GetInstance().forceContext(-1);
        Map.GetInstance().switchToContext(5);
        GUIInterface.GetInstance().setAltRouteParameters(null);
        sCalculatedRoutesValid = sAvailableRoutesValid = sMatchingRoutesFound = sCurrentSegmentIDListValid = false;
    }

    void updateRgCalculatedRoutes(CalculatedRouteListElement[] calculatedRouteListElementArray) {
        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#updateRgCalculatedRoutes() - checking if any calculated route is matching any visible route");
        sCalculatedRoutesValid = calculatedRouteListElementArray != null && calculatedRouteListElementArray.length > 0 && calculatedRouteListElementArray[0].calculationState >= 2;
        this.matchCalculatedAndVisibleRoutes();
    }

    void updateCurrentSegmentIdList(SegmentID[] segmentIDArray) {
        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#updateCurrentSegmentIdList() - checking if current segment id of calculated route is matching any visible route");
        sCurrentSegmentIDListValid = segmentIDArray != null && segmentIDArray.length > 0;
        this.matchCalculatedAndVisibleRoutes();
    }

    void updateAvailableRoutes(CPAvailableRoute[] cPAvailableRouteArray) {
        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#updateAvailableRoutes() - checking if any calculated route is matching any visible route");
        sAvailableRoutesValid = cPAvailableRouteArray != null && cPAvailableRouteArray.length > 0;
        this.matchCalculatedAndVisibleRoutes();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void matchCalculatedAndVisibleRoutes() {
        synchronized (RouteCalculationHandler.sMutex1) {
            if (RouteCalculationHandler.sMatchingRoutesFound) {
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - match already found, doing nothing");
                return;
            }
            if ((RouteCalculationHandler.sCalculatedRoutesValid || RouteCalculationHandler.sCurrentSegmentIDListValid) && RouteCalculationHandler.sAvailableRoutesValid) {
                final CPAvailableRoute[] availableRoutes = Map.GetInstance().getActiveContext().getAvailableRoutes();
                final CalculatedRouteListElement[] calculatedRouteListElement = Map.GetInstance().getActiveContext().getCalculatedRouteListElement();
                final SegmentID[] currentSegmentIdList = Map.GetInstance().getActiveContext().getCurrentSegmentIdList();
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - checking if any calculated route is matching any visible route");
                for (int i = 0; i < availableRoutes.length; ++i) {
                    Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - checking visible route #" + availableRoutes[i].getNavSegmentID().getL0() + " " + availableRoutes[i].getNavSegmentID().getL1() + " " + availableRoutes[i].getNavSegmentID().getL2() + " " + availableRoutes[i].getNavSegmentID().getL3());
                    if (Map.GetInstance().getActiveContext().getAltRoutesInProgress()) {
                        for (int j = 0; j < calculatedRouteListElement.length; ++j) {
                            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - with calculated route #" + calculatedRouteListElement[j].getSegmentIDList()[0].getL0() + " " + calculatedRouteListElement[j].getSegmentIDList()[0].getL1() + " " + calculatedRouteListElement[j].getSegmentIDList()[0].getL2() + " " + calculatedRouteListElement[j].getSegmentIDList()[0].getL3());
                            if (this.matchRoutes(availableRoutes[i].getNavSegmentID(), calculatedRouteListElement[j].getSegmentIDList()[0])) {
                                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - match found (#" + availableRoutes[i].getNavSegmentID().getL0() + " " + availableRoutes[i].getNavSegmentID().getL1() + " " + availableRoutes[i].getNavSegmentID().getL2() + " " + availableRoutes[i].getNavSegmentID().getL3() + " == #" + calculatedRouteListElement[j].getSegmentIDList()[0].getL0() + " " + calculatedRouteListElement[j].getSegmentIDList()[0].getL1() + " " + calculatedRouteListElement[j].getSegmentIDList()[0].getL2() + " " + calculatedRouteListElement[j].getSegmentIDList()[0].getL3() + "), want to switch to map");
                                RouteCalculationHandler.sMatchingRoutesFound = true;
                                Map.GetInstance().getActiveContext().switchToMap();
                                return;
                            }
                        }
                    }
                    else {
                        Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - with currentSegentIDList #" + currentSegmentIdList[0].getL0() + " " + currentSegmentIdList[0].getL1() + " " + currentSegmentIdList[0].getL2() + " " + currentSegmentIdList[0].getL3());
                        if (this.matchRoutes(availableRoutes[i].getNavSegmentID(), currentSegmentIdList[0])) {
                            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - match found (#" + availableRoutes[i].getNavSegmentID().getL0() + " " + availableRoutes[i].getNavSegmentID().getL1() + " " + availableRoutes[i].getNavSegmentID().getL2() + " " + availableRoutes[i].getNavSegmentID().getL3() + " == #" + currentSegmentIdList[0].getL0() + " " + currentSegmentIdList[0].getL1() + " " + currentSegmentIdList[0].getL2() + " " + currentSegmentIdList[0].getL3() + "), want to switch to map");
                            RouteCalculationHandler.sMatchingRoutesFound = true;
                            Map.GetInstance().getActiveContext().switchToMap();
                            return;
                        }
                    }
                }
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - no match found, still waiting");
            }
            else {
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#matchCalculatedAndVisibleRoutes() - valid calculated/single segment = %1/%2, available routes = %3", RouteCalculationHandler.sCalculatedRoutesValid, RouteCalculationHandler.sCurrentSegmentIDListValid, RouteCalculationHandler.sAvailableRoutesValid);
            }
        }
    }

    boolean matchRoutes(CPNavSegmentID cPNavSegmentID, SegmentID segmentID) {
        return cPNavSegmentID.getL0() == segmentID.getL0() && cPNavSegmentID.getL1() == segmentID.getL1() && cPNavSegmentID.getL2() == segmentID.getL2() && cPNavSegmentID.getL3() == segmentID.getL3();
    }

    void abortRouteCalculation() {
        RouteCalculationHandler.sStartRGTimer.cancel();
        Map.GetInstance().forceContext(-1);
        Map.GetInstance().switchToContext(3);
    }

    boolean getMatchingRoutesFound() {
        return sMatchingRoutesFound;
    }

    void startRG() {
        Map.GetInstance().getActiveContext().setSelectingAltRoutesInProgress(false);
        CommandList commandList = Map.GetInstance().getAltRoutesSelection().startRouteGuidance(true);
        commandList.execute("RouteCalculationHandler#startRG");
    }

    private final class StartRGTimer
    implements TimerListener {
        private static final int mSeconds = 5;
        private final Timer mTimer = new Timer(1000L, false, this);
        private int mFirstDelay;

        StartRGTimer() {
        }

        private void restartIfCalculationStateIsReady() {
            this.mFirstDelay = 5;
            if (Map.GetInstance().getActiveContext().getRgRouteCalculationState() == 2) {
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#StartRGTimer#restartIfCalculationStateIsReady(): restarting timer");
                this.mTimer.restart();
            }
        }

        private void cancel() {
            Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#StartRGTimer#cancel(): timer stopped");
            this.mTimer.cancel();
        }

        public void fireTimer(Timer timer) {
            Map.GetInstance().getActiveContext().getLogChannel().log(10000000, "RouteCalculationHandler#StartRGTimer#fireTimer(): TICK: %1", (long)this.mFirstDelay);
            if (Map.GetInstance().getActiveContext().getSDSDialogActive()) {
                this.mFirstDelay = 5;
                return;
            }
            if (--this.mFirstDelay >= 0) {
                return;
            }
            if (Map.GetInstance().getActiveContext().getCarIsMoving()) {
                Map.GetInstance().getActiveContext().getLogChannel().log(1000000, "RouteCalculationHandler#StartRGTimer#fireTimer(): starting route guidance");
                this.cancel();
                RouteCalculationHandler.this.startRG();
            }
        }

        public void cancelTimer(Timer timer) {
        }
    }
}

