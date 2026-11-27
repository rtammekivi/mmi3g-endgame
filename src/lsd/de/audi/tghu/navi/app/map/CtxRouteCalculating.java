// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.map;

class CtxRouteCalculating extends CtxHidden
{
    private static Object sMutex2;
    
    void enter() {
        super.enter();
    }
    
    void switchToMap() {
        super.switchToMap();
        synchronized (CtxRouteCalculating.sMutex2) {
            if (RouteCalculationHandler.GetInstance().getMatchingRoutesFound()) {
                if (this.getAltRoutesInProgress()) {
                    this.getLogChannel().log(1000000, "CtxRouteCalculating#switchToMap - match found, switching to alt routes");
                    Map.GetInstance().switchToContext(6);
                }
                else {
                    this.getLogChannel().log(1000000, "CtxRouteCalculating#switchToMap - match found, switching to single route");
                    Map.GetInstance().switchToAShownContext();
                }
            }
            else {
                this.getLogChannel().log(1000000, "CtxRouteCalculating#switchToMap - TIMEOUT, switching to single route");
                Map.GetInstance().switchToAShownContext();
            }
        }
    }
    
    void abortRouteCalculation() {
        super.abortRouteCalculation();
        this.setSelectingAltRoutesInProgress(false);
    }
    
    void exitMapScreen() {
        super.exitMapScreen();
        this.getLogChannel().log(10000000, "CtxRouteCalculating#exitMapScreen(): Route calculation is currently active");
        Context.sRouteCalculationActive = true;
    }
    
    void enterNavSetup() {
        super.enterNavSetup();
        this.getLogChannel().log(10000000, "CtxRouteCalculating#enterNavSetup(): Route calculation is currently active");
        Context.sRouteCalculationActive = true;
    }
    
    static {
        CtxRouteCalculating.sMutex2 = new Object();
    }
}
