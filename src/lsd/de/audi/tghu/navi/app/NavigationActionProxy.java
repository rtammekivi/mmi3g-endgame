/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.statemachine.ap.NaviActionProxy;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.NavInfoListener;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.NavigationBrowser;
import de.audi.tghu.navi.app.NavigationStartup;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.StreetListListener;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.db.DatabaseUpdateManager;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIDistanceCalculator;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.ScreenUtil;

public class NavigationActionProxy
implements NaviActionProxy {
    private static NavigationActionProxy instance;
    private LogChannel logChannel = Navigation.getLogChannel();

    private NavigationActionProxy() {
    }

    public static NavigationActionProxy getInstance() {
        if (instance == null) {
            instance = new NavigationActionProxy();
        }
        return instance;
    }

    public void startupFinished(int n) {
        this.logChannel.log(10000000, "NavigationActionProxy#startupFinished()");
        NavigationStartup.getInstance().setStartupTo(0);
    }

    public void exitRgScreenWithReturn() {
        this.logChannel.log(10000000, 262188);
        HMIListenerManager.getInstance().getGuidanceListener().hideRouteCalculationScreen(false);
        MapInterface.GetInstance().abortRouteCalculation();
        CommandList commandList = new CommandList(1);
        commandList.add(new RGStopGuidanceCommand());
        commandList.execute("exitRgScreenWithReturn");
    }

    public void enterMapScreen() {
        this.logChannel.log(10000000, 262189);
        MapInterface.GetInstance().enterMapScreen();
        NavigationStartup.getInstance().persistLastmodeMap(true);
    }

    public void exitMapScreen() {
        this.logChannel.log(10000000, 262190);
        MapInterface.GetInstance().exitMapScreen();
        NavigationStartup.getInstance().persistLastmodeMap(false);
    }

    public void abortAltRouteSelection() {
        this.logChannel.log(10000000, "NavigationActionProxy#abortAltRouteSelection()");
        MapInterface.GetInstance().abortAltRouteSelection();
    }

    public void startCalculatedRoute() {
        this.logChannel.log(10000000, "NavigationActionProxy#startCalculatedRoute()");
        MapInterface.GetInstance().startCalculatedRoute();
    }

    public void enterMapBlockInRoute() {
        this.logChannel.log(10000000, 262191);
        MapInterface.GetInstance().enterBlockInRoute();
    }

    public void exitMapBlockInRoute() {
        this.logChannel.log(10000000, 262192);
        MapInterface.GetInstance().exitBlockInRoute();
    }

    public void enterNavDestFormScreen() {
        this.logChannel.log(10000000, 262193);
        if (RouteManager.getInstance().getCurrentRouteType() == 0) {
            AddressBookHandler.getInstance().fetchTopDestListForNDF();
        }
    }

    public void navigationEntered() {
        this.logChannel.log(10000000, 262194, (Object)RouteManager.getInstance().getCurrentRouteTypeString());
        int n = RouteManager.getInstance().getCurrentRouteType();
        switch (n) {
            case 3: {
                Navigation.getInstance().getInterAppService().removeHandler();
                RouteManager.getInstance().restoreNavigationRoute();
                break;
            }
            case 2: {
                RouteManager.getInstance().restoreNavigationRoute();
                break;
            }
            case -1: {
                this.logChannel.log(100000, 262195);
                break;
            }
            default: {
                this.logChannel.log(10000000, 262196);
            }
        }
        MapInterface.GetInstance().navigationEntered();
    }

    public void navigationLeft() {
        this.logChannel.log(10000000, "NavigationActionProxy#navigationLeft() - UNUSED");
    }

    public void leaveNavRpRouteOpt() {
        this.logChannel.log(10000000, 262197);
        HMIListenerManager.getInstance().getRouteListener().leaveNavRpRouteOpt();
    }

    public void navEditHKReturn() {
        this.logChannel.log(10000000, 262198);
        AddressInputManager.getInstance().restoreState();
    }

    public void navFuelFeatureActive(int n) {
        if (n == 0) {
            HMIListenerManager.getInstance().getPetrolStationHMIListener().fuelFeatureLeft();
        } else {
            HMIListenerManager.getInstance().getPetrolStationHMIListener().fuelFeatureEntered();
        }
    }

    public void navPOIHKReturn(int n) {
        POIContextManager.getInstance().processHKReturn(n);
    }

    public void navPOIStartRRD(int n) {
        POIDistanceCalculator.getInstance().nameListEntered(n);
    }

    public void navPOIStopRRD(int n) {
        POIDistanceCalculator.getInstance().nameListLeft(n);
    }

    public void abortAddressInput() {
        this.logChannel.log(10000000, 262199);
        CommandList commandList = new CommandList(0);
        commandList.add(AddressInputManager.getInstance().abortAddressInput(true));
        int n = RouteManager.getInstance().getRouteLength(0);
        if (n <= 1) {
            if (ScreenUtil.isNDFScreenType(1)) {
                commandList.add(RouteManager.getInstance().reduceRouteToFinalDestination());
            }
            ScreenUtil.preScreenNavDestMainForm();
        } else {
            ScreenUtil.preScreenNavRouteplanDestForm();
        }
        commandList.execute("abortAddressInput");
    }

    public void navInfoEntered() {
        this.logChannel.log(10000000, 262200);
        NavInfoListener.getInstance().navInfoEntered();
    }

    public void navInfoExited() {
    }

    public void navMemoryEntered() {
        this.logChannel.log(10000000, 262201);
        if (RouteUtil.getRouteLength(RouteManager.getInstance().getCurrentRoute()) < 2) {
            Navigation.getModelBank().navMemRouteAvailableChoice.setValue(0);
        } else {
            Navigation.getModelBank().navMemRouteAvailableChoice.setValue(1);
        }
    }

    public void leaveNavRpStageMoveWithHKReturn() {
        this.logChannel.log(10000000, 262202);
        HMIListenerManager.getInstance().getAddressInputRouteListener().leaveNavRpStageMoveWithHKReturn();
    }

    public void navOffrWPRecordingLeftWithHKReturn() {
        this.logChannel.log(10000000, 262203);
        Navigation.getModelBank().navOffrWPRecordingChoice.setValue(0);
    }

    public void navPositionInMapEntered() {
        this.logChannel.log(10000000, 262204);
        Navigation.getModelBank().navRPStageFormFinishedChoice.setValue(0);
        MapInterface.GetInstance().enterEnterPositionInMap();
    }

    public void navPositionInMapConfirmTimer() {
        this.logChannel.log(10000000, 262205);
        HMIListenerManager.getInstance().getSetupListener().fetchDemoModeStartPosition();
    }

    public void navBrowser(int n) {
        this.logChannel.log(10000000, 262206, (long)n);
        NavigationBrowser.getInstance().browserVisible(n == 1);
    }

    public void navStreetList(int n) {
        this.logChannel.log(10000000, 262207, (long)n);
        StreetListListener.getInstance().streetListVisible(n == 1);
    }

    public void enterNavSetup() {
        MapInterface.GetInstance().enterNavSetup();
    }

    public void exitNavSetup() {
        this.logChannel.log(10000000, 262209);
        Framework.getStorageManager().flush();
        MapInterface.GetInstance().exitNavSetup();
    }

    public void newNavDBFound(int n) {
        this.logChannel.log(10000000, "NavigationActionProxy#newNavDBFound( %1 )", (long)n);
        DatabaseUpdateManager.getInstance().newNavDBFound(n == 1);
    }

    public void startNavDbActivation() {
        this.logChannel.log(10000000, "NavigationActionProxy#startNavDbActivation()");
        DatabaseUpdateManager.getInstance().startNavDbActivation();
    }
}

