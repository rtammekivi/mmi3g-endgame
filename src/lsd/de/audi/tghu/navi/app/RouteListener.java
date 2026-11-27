/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.TMCGateway;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.RGSetRouteOptionsCommand;
import de.audi.tghu.navi.app.command.RmMakeRoutePersistentCommand;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteDestination;
import org.dsi.ifc.navigation.RouteOptions;

public final class RouteListener
implements ChoiceListener {
    private static final int FLAG_DYNAMIC = 1;
    private static final int FLAG_AVOIDFERRIES = 2;
    private static final int FLAG_AVOIDMOTORWAYS = 4;
    private static final int FLAG_AVOIDTOLLROADS = 8;
    private static final int FLAG_AVOIDTUNNELS = 16;
    private static final int FLAG_AVOIDVIGNETTE = 32;
    private static final int FLAG_AVOIDCARTRAIN = 64;
    private static final int FLAG_AVOIDTIMERESTRICTED = 128;
    private static final int FLAG_AVOIDSEASONRESTRICTED = 256;
    private final LogChannel logChannel;
    private NaviModelBank modelBank;
    private RouteOptions configuredRouteOptions = new RouteOptions();
    private RouteOptions tmpRouteOptions = new RouteOptions();

    RouteListener() {
        this.logChannel = Navigation.getLogChannel();
        this.modelBank = Navigation.getModelBank();
    }

    public void itemSelected(int n, int n2, int n3) {
        this.logChannel.log(10000000, 262210, (long)n, (long)n2);
        FunctionCounter.getInstance().incCounter(22);
        switch (n) {
            case 40468: {
                this.setAvoidTimeRestricted(n2 == 1);
                break;
            }
            case 40469: {
                this.setDynamic(n2 == 0);
                break;
            }
            case 40470: {
                this.setAvoidFerries(n2 == 1);
                break;
            }
            case 40471: {
                this.setAvoidMotorways(n2 == 1);
                break;
            }
            case 40472: {
                this.setAvoidTollroads(n2 == 1);
                break;
            }
            case 40473: {
                this.setAvoidCarTrain(n2 == 1);
                break;
            }
            case 40474: {
                this.setAvoidTunnels(n2 == 1);
                break;
            }
            case 40475: {
                this.setAvoidVignette(n2 == 1);
                break;
            }
            case 40476: {
                this.setRouteCalculationType(n2);
                break;
            }
            case 40477: {
                this.setAvoidSeasonRestricted(n2 == 1);
                break;
            }
            case 40526: {
                this.setAlternativeRouteCalculation(n2);
                break;
            }
            default: {
                this.logChannel.log(10000, 262211, (long)n);
            }
        }
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void setAvoidMotorways(boolean bl) {
        this.modelBank.navRouteOptionHighwayChoice.setValue(bl ? 1 : 0);
    }

    public boolean isAvoidMotorways() {
        return this.modelBank.navRouteOptionHighwayChoice.getValue() == 1;
    }

    public void setAvoidTunnels(boolean bl) {
        this.modelBank.navRouteOptionTunnelChoice.setValue(bl ? 1 : 0);
    }

    public boolean isAvoidTunnels() {
        return this.modelBank.navRouteOptionTunnelChoice.getValue() == 1;
    }

    public void setAvoidTollroads(boolean bl) {
        this.modelBank.navRouteOptionTollChoice.setValue(bl ? 1 : 0);
    }

    public boolean isAvoidTollroads() {
        return this.modelBank.navRouteOptionTollChoice.getValue() == 1;
    }

    public void setAvoidVignette(boolean bl) {
        this.modelBank.navRouteOptionVignetteChoice.setValue(bl ? 1 : 0);
    }

    public boolean isAvoidVignette() {
        return this.modelBank.navRouteOptionVignetteChoice.getValue() == 1;
    }

    public void setAvoidFerries(boolean bl) {
        this.modelBank.navRouteOptionFerryChoice.setValue(bl ? 1 : 0);
    }

    public boolean isAvoidFerries() {
        return this.modelBank.navRouteOptionFerryChoice.getValue() == 1;
    }

    public void setAvoidCarTrain(boolean bl) {
        this.modelBank.navRouteOptionTrainChoice.setValue(bl ? 1 : 0);
    }

    public boolean isAvoidCarTrain() {
        return this.modelBank.navRouteOptionTrainChoice.getValue() == 1;
    }

    public void setAvoidTimeRestricted(boolean bl) {
        this.modelBank.navRouteOptionDayChoice.setValue(bl ? 1 : 0);
    }

    public boolean isAvoidTimeRestricted() {
        return this.modelBank.navRouteOptionDayChoice.getValue() == 1;
    }

    public void setAvoidSeasonRestricted(boolean bl) {
        this.modelBank.navRouteOptionYearChoice.setValue(bl ? 1 : 0);
    }

    public boolean isAvoidSeasonRestricted() {
        return this.modelBank.navRouteOptionYearChoice.getValue() == 1;
    }

    public void setDynamic(boolean bl) {
        this.modelBank.navRouteOptionDynChoice.setValue(bl ? 0 : 1);
        TMCGateway.getInstance().updateDynamicRgActive(bl);
    }

    public boolean isDynamic() {
        return this.modelBank.navRouteOptionDynChoice.getValue() == 0;
    }

    public void setRouteCalculationType(int n) {
        this.modelBank.navRouteOptionWayChoice.setValue(n);
    }

    public int getRouteCalculationType() {
        return this.modelBank.navRouteOptionWayChoice.getValue();
    }

    public void setAlternativeRouteCalculation(int n) {
        this.modelBank.navSetupAlternativeRouteCountChoice.setValue(n);
    }

    public boolean isAlternativeRouteCalculationSet() {
        return this.modelBank.navSetupAlternativeRouteCountChoice.getValue() == 0;
    }

    public void leaveNavRpRouteOpt() {
        this.logChannel.log(10000000, 262212);
        this.commitOptions();
    }

    public void commitOptions() {
        this.logChannel.log(10000000, 262213);
        this.initializeRouteOptions(this.tmpRouteOptions);
        if (this.tmpRouteOptions.getRouteOptions() != this.configuredRouteOptions.getRouteOptions() || this.tmpRouteOptions.getRouteOptions2() != this.configuredRouteOptions.getRouteOptions2()) {
            this.initializeRouteOptions(this.configuredRouteOptions);
            CommandList commandList = new CommandList(1);
            Route route = RouteManager.getInstance().getCurrentRoute();
            if (route != null && route.getRoutelist() != null) {
                RouteDestination[] routeDestinationArray = route.getRoutelist();
                for (int i = 0; i < routeDestinationArray.length; ++i) {
                    routeDestinationArray[i].setRouteOptions(this.configuredRouteOptions);
                }
                commandList.add(new RmMakeRoutePersistentCommand(RouteManager.getInstance().getCurrentRoute(), 0));
            } else {
                this.logChannel.log(100000, 262214);
            }
            commandList.add(new RGSetRouteOptionsCommand(this.configuredRouteOptions));
            commandList.execute("RouteListener.commitOptions");
        } else {
            this.logChannel.log(10000000, "RouteListener#commitOptions() - RouteOptions did not change!");
        }
        this.saveState();
    }

    public RouteOptions getConfiguredRouteOptions() {
        return this.configuredRouteOptions;
    }

    private void initializeRouteOptions(RouteOptions routeOptions) {
        if (routeOptions != null) {
            switch (this.getRouteCalculationType()) {
                case 0: {
                    routeOptions.setRouteCalcType(1);
                    break;
                }
                case 1: {
                    routeOptions.setRouteCalcType(2);
                    break;
                }
                case 2: {
                    routeOptions.setRouteCalcType(5);
                    break;
                }
                default: {
                    this.logChannel.log(100000, 262216, (long)this.getRouteCalculationType());
                }
            }
            routeOptions.setDynamic(this.isDynamic());
            routeOptions.setAvoidMotorways(this.isAvoidMotorways());
            routeOptions.setAvoidTollroads(this.isAvoidTollroads());
            routeOptions.setAvoidTunnels(this.isAvoidTunnels());
            routeOptions.setExcludeCarTrain(this.isAvoidCarTrain());
            routeOptions.setExcludeFerries(this.isAvoidFerries());
            routeOptions.setExcludeVignette(this.isAvoidVignette());
        } else {
            this.logChannel.log(10000000, 262217);
        }
    }

    void saveState() {
        StorageManager storageManager = Framework.getStorageManager();
        if (storageManager != null) {
            int n = 0;
            n |= (this.isDynamic() ? 1 : 0);
            n |= this.isAvoidFerries() ? 2 : 0;
            n |= this.isAvoidMotorways() ? 4 : 0;
            n |= this.isAvoidTollroads() ? 8 : 0;
            n |= this.isAvoidTunnels() ? 16 : 0;
            n |= this.isAvoidVignette() ? 32 : 0;
            n |= this.isAvoidCarTrain() ? 64 : 0;
            n |= this.isAvoidTimeRestricted() ? 128 : 0;
            n |= this.isAvoidSeasonRestricted() ? 256 : 0;
            storageManager.setInt(StorageNaviKeys.PATH_R_OW, n);
            storageManager.setInt(StorageNaviKeys.PATH_R_OF, this.getRouteCalculationType());
            storageManager.setInt(StorageNaviKeys.PATH_S_AR, this.modelBank.navSetupAlternativeRouteCountChoice.getValue());
            storageManager.flush();
        } else {
            this.logChannel.log(10000, 262218);
        }
    }

    public void loadState() {
        StorageManager storageManager = Framework.getStorageManager();
        if (storageManager != null) {
            this.setAlternativeRouteCalculation(storageManager.getInt(StorageNaviKeys.PATH_S_AR, 1));
            int n = !Util.isHURegion(1) ? 1 : 0;
            int n2 = storageManager.getInt(StorageNaviKeys.PATH_R_OW, n);
            this.setRouteCalculationType(storageManager.getInt(StorageNaviKeys.PATH_R_OF, 0));
            this.setDynamic((n2 & 1) != 0);
            this.setAvoidFerries((n2 & 2) != 0);
            this.setAvoidMotorways((n2 & 4) != 0);
            this.setAvoidTollroads((n2 & 8) != 0);
            this.setAvoidTunnels((n2 & 0x10) != 0);
            this.setAvoidVignette((n2 & 0x20) != 0);
            this.setAvoidCarTrain((n2 & 0x40) != 0);
            this.setAvoidTimeRestricted((n2 & 0x80) != 0);
            this.setAvoidSeasonRestricted((n2 & 0x100) != 0);
            this.initializeRouteOptions(this.configuredRouteOptions);
        } else {
            this.logChannel.log(10000, 262219);
        }
    }

    public void resetSettings() {
        this.setAlternativeRouteCalculation(1);
        this.setDynamic(!Util.isHURegion(1));
        this.setRouteCalculationType(0);
        this.setAvoidMotorways(false);
        this.setAvoidFerries(false);
        this.setAvoidTunnels(false);
        this.setAvoidTollroads(false);
        this.setAvoidVignette(false);
        this.setAvoidCarTrain(false);
        this.setAvoidTimeRestricted(false);
        this.setAvoidSeasonRestricted(false);
        this.commitOptions();
    }
}

