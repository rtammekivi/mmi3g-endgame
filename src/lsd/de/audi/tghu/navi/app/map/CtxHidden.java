/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.map;

import de.audi.tghu.navi.app.NavigationBrowser;
import de.audi.tghu.navi.app.command.CheckMapFreezeStatusCommand;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.map.Context;
import de.audi.tghu.navi.app.map.GUIInterface;
import de.audi.tghu.navi.app.map.Map;
import de.audi.tghu.navi.app.map.NaviInterface;
import de.audi.tghu.navi.app.map.PhoneInterface;
import de.audi.tghu.navi.app.map.RouteCalculationHandler;
import de.audi.tghu.navi.app.map.RouteInfo;
import de.audi.tghu.navi.app.poi.POICategoryManager;
import de.audi.tghu.navi.app.util.FunctionCounter;

class CtxHidden
extends Context {
    CtxHidden() {
    }

    void enter() {
        super.enter();
        int n = Map.GetInstance().getOldActiveContextIndex();
        if (n == 6 || n == 5) {
            this.showMap(false);
            this.freezeMap();
        } else {
            Context.sInvisibleTimer.restart();
        }
        NaviInterface.GetInstance().addressbookMapActive(false);
        RouteInfo.GetInstance().hide();
    }

    void exit() {
        super.exit();
        Context.sInvisibleTimer.restart();
    }

    void enterMapScreen() {
        super.enterMapScreen();
        Map.GetInstance().switchToAShownContext();
    }

    void updateRgActive(boolean bl) {
        super.updateRgActive(bl);
        if (bl) {
            Context.sInvisibleTimer.cancel();
        }
    }

    void updateRgRouteCalculationState(int n) {
        super.updateRgRouteCalculationState(n);
        RouteCalculationHandler.GetInstance().restartTimerIfCalculationStateIsReady();
    }

    void abortRouteCalculation() {
        super.abortRouteCalculation();
        RouteCalculationHandler.GetInstance().abortRouteCalculation();
    }

    void keyPressed(int n) {
        switch (n) {
            case 40298:
                boolean bl = NaviInterface.GetInstance().isRouteNavigable();
                GUIInterface.GetInstance().setMapFollowUpRouteNavigable(bl);
                if (!bl) {
                    NaviInterface.GetInstance().setLocationInDestForm(this.getTransformedCrosshairLocation(), true);
                }
                GUIInterface.GetInstance().fireModelEvent(n);
                break;
            case 40311:
                NaviInterface.GetInstance().setLocationInDestForm(this.getTransformedCrosshairLocation(), true);
                GUIInterface.GetInstance().fireModelEvent(n);
                break;
            case 40310:
                NaviInterface.GetInstance().setLocationInDestForm(this.getTransformedCrosshairLocation(), false);
                GUIInterface.GetInstance().fireModelEvent(n);
                break;
            case 40299:
                PhoneInterface.GetInstance().call(n);
                break;
            case 40300:
                String string = this.getTransformedCrosshairLocation().getURLAddress();
                boolean bl2 = NavigationBrowser.getInstance().loadURL(string);
                if (bl2) {
                    GUIInterface.GetInstance().fireModelEvent(n);
                    break;
                }
                this.getLogChannel().log(10000, "CtxHidden#keyTyped(NAV_MAP_SEL_FOLLOWUP_INFORMATION_BUTTON): failed to load url: '%1'", (Object)string);
                break;
            case 40530:
                FunctionCounter.getInstance().incCounter(26);
                CommandList commandList = POICategoryManager.getInstance().fetchPOICategories();
                commandList.execute("CtxHidden#keyPressed.NAV_SETUP_MAIN_MAP_CONTENT_BUTTON");
                GUIInterface.GetInstance().fireModelEvent(n);
                break;
            case 40548:
                Map.GetInstance().switchToContext(15);
                CommandList commandList2 = new CommandList(0);
                commandList2.add(new CheckMapFreezeStatusCommand());
                commandList2.execute("CtxHidden#keyPressed.NAV_SETUP_POS_MENU_PLACE_IN_MAP_BUTTON");
                GUIInterface.GetInstance().fireModelEvent(n);
                break;
            default:
                super.keyPressed(n);
        }
    }
}

