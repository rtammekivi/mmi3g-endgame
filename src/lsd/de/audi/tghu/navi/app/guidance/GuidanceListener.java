/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.guidance;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.NavInfoListener;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.NavigationStartup;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.RouteListener;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.StreetListListener;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DMLastDestinationsAddCommand;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.ETCSetDemoMode;
import de.audi.tghu.navi.app.command.HandleMapReadyCommand;
import de.audi.tghu.navi.app.command.RGCalculateRoute;
import de.audi.tghu.navi.app.command.RGSetPosition;
import de.audi.tghu.navi.app.command.RGStartGuidanceRoute;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.guidance.TravelGuide;
import de.audi.tghu.navi.app.li.AddressInputScreenHelper;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.Title;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;

public final class GuidanceListener
implements ButtonListener,
TimerListener {
    public static final int AREA_RADIUS = 200;
    public static final int TIME_IGNORE_GUIDANCE = 240;
    public static final long REMOVE_GLOBE_TIME_DEFAULT = 30000L;
    public static final long REMOVE_GLOBE_TIME_COMPLEX = 120000L;
    public static final int INSIDEAREA_NONE = -1;
    private static final long TIME_MASK = -32768L;
    private LogChannel logChannel;
    private NaviModelBank modelBank;
    private boolean savedRGActive = false;
    private int savedInsideArea = -1;
    private long savedTimeStamp = 0L;
    private boolean restartRG = false;
    private boolean airDistanceValid = false;
    private Timer removeGlobeTimer;

    public GuidanceListener() {
        this.logChannel = Navigation.getLogChannel();
        this.modelBank = Navigation.getModelBank();
        this.removeGlobeTimer = new Timer("RemoveGlobeTimer", 30000L, false, this);
    }

    public void keyTyped(int n) {
        this.logChannel.log(10000000, 262152, (long)n);
        CommandList commandList = null;
        switch (n) {
            case 40486: 
            case 40558: {
                Navigation.getInstance().getSdsHandler().silentAbort();
                TravelGuide.getInstance().setCurrentTrip(null);
                if (!DSIResponseContainer.getInstance().isEtcDemoMode()) {
                    commandList = this.buildStartGuidanceCommandList();
                    commandList.execute("GuidanceListener#keyTyped.NAV_START_ROUTE_BUTTON_" + n);
                }
                Navigation.fireModelEvent(n);
                break;
            }
            case 40487: 
            case 40559: {
                TravelGuide.getInstance().setCurrentTrip(null);
                commandList = new CommandList(1);
                commandList.add(new RGStopGuidanceCommand());
                commandList.execute("GuidanceListener#keyTyped.NAV_STOP_ROUTE_BUTTON_" + n);
                break;
            }
            case 40040: {
                Location location = HMIListenerManager.getInstance().getSetupListener().getDemoModeStartPosition();
                commandList = new CommandList(0);
                commandList.add(new ETCSetDemoMode(true));
                commandList.add(new RGSetPosition(location));
                commandList.add(this.buildStartGuidanceCommandList());
                commandList.execute("GuidanceListener#keyTyped.DEMO_MODE_BUTTON");
                Navigation.getInstance().getSdsHandler().silentAbort();
                Navigation.fireModelEvent(40040);
                break;
            }
            case 40566: {
                Navigation.getInstance().getSdsHandler().silentAbort();
                commandList = new CommandList(0);
                commandList.add(new ETCSetDemoMode(false));
                commandList.add(this.buildStartGuidanceCommandList());
                commandList.execute("GuidanceListener#keyTyped.NORMAL_MODE_BUTTON");
                Navigation.fireModelEvent(40566);
                break;
            }
            default: {
                this.logChannel.log(10000, 262153);
            }
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public CommandList buildStartGuidanceCommandList() {
        return this.buildStartGuidanceCommandList(true);
    }

    public CommandList buildStartGuidanceCommandList(boolean bl) {
        CommandList commandList;
        this.setRouteCalculationScreen();
        commandList = new CommandList(0);
        Route route = RouteManager.getInstance().getRoute(0);
        if (route == null) {
            this.logChannel.log(100000, 262154);
            return commandList;
        }
        commandList.add(new RGStopGuidanceCommand());
        boolean bl2 = !Util.isBasic();
        if (bl2 && bl && AddressInputScreenHelper.getInstance().isSingleDestinationMode() && HMIListenerManager.getInstance().getRouteListener().isAlternativeRouteCalculationSet()) {
            commandList.add(new RGCalculateRoute(0, 3, true));
        } else {
            commandList.add(new RGStartGuidanceRoute(0, true));
        }
        RouteDestination[] routeDestinationArray = route.getRoutelist();
        int n;
        for (int i = n = (int)route.getIndexOfCurrentDestination(); i < routeDestinationArray.length; ++i) {
            Title title = new Title(routeDestinationArray[i].getRouteLocation(), true);
            commandList.add(new DMLastDestinationsAddCommand(routeDestinationArray[i].getRouteLocation(), title.toString()));
        }
        return commandList;
    }

    public void startRemoveGlobeTimer(boolean bl) {
        boolean bl2 = false;
        if (bl) {
            RouteListener routeListener = HMIListenerManager.getInstance().getRouteListener();
            bl2 = routeListener.getRouteCalculationType() != 0;
            bl2 |= routeListener.isAvoidFerries();
            bl2 |= routeListener.isAvoidMotorways();
            bl2 |= routeListener.isAvoidTollroads();
            bl2 |= routeListener.isAvoidTunnels();
            bl2 |= routeListener.isAvoidVignette();
            bl2 |= routeListener.isAvoidCarTrain();
            bl2 |= routeListener.isAvoidTimeRestricted();
            bl2 |= routeListener.isAvoidSeasonRestricted();
        }
        this.logChannel.log(10000000, "GuidanceListener#startRemoveGlobeTimer() - complex: %1", bl2);
        long l = bl2 ? 120000L : 30000L;
        this.removeGlobeTimer.setDelay(l);
        this.removeGlobeTimer.restart();
    }

    public void setRouteCalculationScreen() {
        this.logChannel.log(1000000, 262156);
        this.modelBank.navRouteCalculationStateChoice.setValue(1);
        this.modelBank.navRouteCalculationStateChoice.setStatus(0);
    }

    public void hideRouteCalculationScreen(boolean bl) {
        this.logChannel.log(1000000, 262157, bl);
        if (this.removeGlobeTimer.isRunning()) {
            this.removeGlobeTimer.cancel();
        }
        if (bl) {
            MapInterface.GetInstance().switchToMap();
        }
        this.modelBank.navRouteCalculationStateChoice.setValue(1);
        this.modelBank.navRouteCalculationStateChoice.setStatus(1);
    }

    public void setCalculationError() {
        this.logChannel.log(1000000, 262158);
        if (this.removeGlobeTimer.isRunning()) {
            this.removeGlobeTimer.cancel();
        }
        MapInterface.GetInstance().abortRouteCalculation();
        this.modelBank.navRouteCalculationStateChoice.setValue(0);
        this.modelBank.navRouteCalculationStateChoice.setStatus(1);
    }

    public void updateRouteGuidanceState() {
        this.logChannel.log(100000000, 262159);
        boolean bl = DSIResponseContainer.getInstance().isRgActive();
        StreetListListener.getInstance().refreshStreetList();
        NavInfoListener.getInstance().refreshLayout();
        if (bl) {
            this.modelBank.routeGuidanceStateChoice.setValue(2);
            this.modelBank.navDestFormCursorPosChoice.setValue(8);
            this.modelBank.navRouteplanDestFormCursorPosChoice.setValue(1);
        } else {
            this.modelBank.routeGuidanceStateChoice.setValue(0);
            this.modelBank.navDestFormCursorPosChoice.setValue(5);
            this.modelBank.navRouteplanDestFormCursorPosChoice.setValue(0);
        }
        this.storeGuidanceStatus(false);
    }

    public void refreshRGAirDistanceToNextDestination() {
        this.logChannel.log(100000000, 262160);
        this.airDistanceValid = true;
        this.storeGuidanceStatus(false);
    }

    public void setPowerEvent(int n) {
        if (n == 3) {
            this.logChannel.log(10000000, "GuidanceListener#setPowerEvent(POWERSTATE_STANDBY) - store guidance status!");
            this.storeGuidanceStatus(true);
        }
    }

    public void loadState() {
        StorageManager storageManager = Framework.getStorageManager();
        if (storageManager != null) {
            this.savedRGActive = storageManager.getBoolean(StorageNaviKeys.PATH_GUIDANCE_STATUS, false);
            this.savedInsideArea = storageManager.getInt(StorageNaviKeys.PATH_GUIDANCE_INSIDEAREA, -1);
            this.savedTimeStamp = storageManager.getLong(StorageNaviKeys.PATH_GUIDANCE_TIME, 0L);
        }
        this.logChannel.log(1000000, 262161, this.savedRGActive, (long)this.savedInsideArea);
    }

    private void storeGuidanceStatus(boolean bl) {
        if (!OperationManager.getInstance().isFullyOperable()) {
            this.logChannel.log(10000000, "GuidanceListener#storeGuidanceStatus() - navigation not operable. Storing ignored ...");
            return;
        }
        boolean bl2 = DSIResponseContainer.getInstance().isRgActive();
        int n = this.airDistanceValid ? (int)DSIResponseContainer.getInstance().getRgAirDistanceToNextDestination() : -1;
        int n2 = (int)RouteManager.getInstance().getRoute(0).getIndexOfCurrentDestination();
        int n3 = bl2 && this.airDistanceValid && n <= 200 ? n2 : -1;
        this.logChannel.log(1000000, "GuidanceListener#storeGuidanceStatus() - rgActive: %1, airDistance: %2, insideArea: %4", bl2, (Object)Util.formatDistance(n, 1), null, (long)n3);
        try {
            StorageManager storageManager = Framework.getStorageManager();
            boolean bl3 = false;
            if (bl2 != this.savedRGActive) {
                storageManager.setBoolean(StorageNaviKeys.PATH_GUIDANCE_STATUS, bl2);
                this.savedRGActive = bl2;
                bl3 = true;
            }
            if (n3 != this.savedInsideArea) {
                storageManager.setInt(StorageNaviKeys.PATH_GUIDANCE_INSIDEAREA, n3);
                this.savedInsideArea = n3;
                bl3 = true;
            }
            if (bl3 || bl) {
                SysApp.getInstance();
                long l = SysApp.getCurrentTime() & 0xFFFFFFFFFFFF8000L;
                if (l != this.savedTimeStamp) {
                    storageManager.setLong(StorageNaviKeys.PATH_GUIDANCE_TIME, l);
                    this.savedTimeStamp = l;
                }
                this.logChannel.log(1000000, "GuidanceListener#storeGuidanceStatus() - save savedRGActive: %1, savedInsideArea: %2", this.savedRGActive, (long)this.savedInsideArea);
            }
        }
        catch (Exception exception) {
            this.logChannel.log(100000, 262164, (Throwable)exception);
        }
    }

    public boolean isSavedRGActive() {
        return this.savedRGActive;
    }

    public CommandList evaluateGuidanceStatus() {
        CommandList commandList = null;
        boolean bl = false;
        Route route = RouteManager.getInstance().getRoute(0);
        int n = RouteManager.getInstance().getRouteLength(0);
        this.logChannel.log(1000000, 262165, this.savedRGActive, (long)this.savedInsideArea);
        if (this.savedRGActive) {
            boolean bl3;
            boolean bl2;
            bl3 = SysApp.getInstance().isClockAdjusted();
            if (bl3) {
                SysApp.getInstance();
                long l = SysApp.getCurrentTime();
                long l2 = (l - this.savedTimeStamp) / 60000L;
                bl2 = 0L <= l2 && l2 < 240L;
                this.logChannel.log(1000000, 262166, (Object)Util.formatDate(this.savedTimeStamp), (Object)Util.formatDate(l), l2);
            } else {
                bl2 = true;
                this.logChannel.log(1000000, "GuidanceListener#evaluateGuidanceStatus() - clock was not adjusted; inTime flag will be ignored");
            }
            if (bl2 && n > 0) {
                int n2 = (int)route.getIndexOfCurrentDestination();
                if (this.savedInsideArea != -1) {
                    if (this.savedInsideArea == n2) {
                        if (n2 < n - 1) {
                            this.logChannel.log(1000000, 262167, (long)n2, (long)n);
                            bl = true;
                            this.restartRG = true;
                        } else {
                            this.logChannel.log(1000000, 262168);
                            this.restartRG = false;
                            bl = false;
                        }
                    } else {
                        this.logChannel.log(100000, "GuidanceListener#evaluateGuidanceStatus() - index: %1 and savedInsideArea: %2 mismatch! InsideArea ignored.", (long)n2, (long)this.savedInsideArea);
                        this.restartRG = true;
                        bl = false;
                    }
                } else {
                    this.logChannel.log(1000000, 262169, (long)n2, (long)n);
                    this.restartRG = true;
                    bl = false;
                }
            }
        }
        this.logChannel.log(1000000, 262170, this.restartRG, bl);
        if (this.restartRG) {
            long l;
            this.setRouteCalculationScreen();
            NavigationStartup.getInstance().setStartupTo(1);
            commandList = new CommandList();
            commandList.add(new RGStopGuidanceCommand());
            if (bl && (l = route.getIndexOfCurrentDestination()) + 1L < (long)n) {
                route.setIndexOfCurrentDestination(l + 1L);
                commandList.add(new RmMakeRoutePersistentCommand(route, 0));
            }
            commandList.add(new HandleMapReadyCommand());
        }
        return commandList;
    }

    public CommandList restartRouteGuidance() {
        boolean bl = DSIResponseContainer.getInstance().isEtcDemoMode();
        this.logChannel.log(1000000, "GuidanceListener#restartRouteGuidance() - restartRG: %1, demoMode: %2", this.restartRG, bl);
        CommandList commandList = null;
        if (this.restartRG && !bl) {
            Navigation.getBenchmarkLogChannel().log(100000, 262171);
            this.logChannel.log(1000000, 262172);
            commandList = this.buildStartGuidanceCommandList();
        } else {
            this.logChannel.log(1000000, 262173);
        }
        return commandList;
    }

    public synchronized void fireTimer(Timer timer) {
        if (timer == this.removeGlobeTimer) {
            this.logChannel.log(1000000, 262174);
            this.hideRouteCalculationScreen(true);
        }
    }

    public void cancelTimer(Timer timer) {
    }
}

