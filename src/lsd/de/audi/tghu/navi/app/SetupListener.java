/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.interapp.StorageNaviKeys;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.navi.app.CityHistory;
import de.audi.tghu.navi.app.HMIListenerManager;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.RouteManager;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.ETCSetDemoMode;
import de.audi.tghu.navi.app.command.RGSetPosition;
import de.audi.tghu.navi.app.command.RGSetRouteGuidanceMode;
import de.audi.tghu.navi.app.command.RGStopGuidanceCommand;
import de.audi.tghu.navi.app.map.MapInterface;
import de.audi.tghu.navi.app.util.FunctionCounter;
import de.audi.tghu.navi.app.util.RouteUtil;
import de.audi.tghu.navi.app.util.Util;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.Route;
import de.audi.tghu.navi.app.command.Command;

public final class SetupListener
implements ChoiceListener,
ButtonListener {
    private static final int DEFAULT_GAP_INDEX = 2;
    private static LogChannel logChannel;
    private Location startPosition = null;

    SetupListener() {
        logChannel = Navigation.getLogChannel();
        logChannel.log(10000000, 262240);
        Navigation.getModelBank().navSetupPosMenuGapChoice.setValue(2);
    }

    public void itemSelected(int n, int n2, int n3) {
        logChannel.log(10000000, 262241, (long)n, (long)n2);
        CommandList commandList = null;
        switch (n) {
            case 40041: {
                FunctionCounter.getInstance().incCounter(26);
                commandList = new CommandList(0);
                commandList.add(new ETCSetDemoMode(n2 == 0));
                if (n2 == 1) {
                    commandList.add(new RGStopGuidanceCommand());
                }
                commandList.execute("SetupListener.itemSelected.DEMO_MODE_CHOICE");
                break;
            }
            case 40554: 
            case 40555: {
                FunctionCounter.getInstance().incCounter(25);
                if (Util.isBasic()) {
                    Navigation.getModelBank().navSetupSpeechNotesBasicChoice.setValue(n2);
                } else {
                    Navigation.getModelBank().navSetupSpeechNotesChoice.setValue(n2);
                }
                this.saveState();
                int n4 = this.getGuidanceMode();
                commandList = new CommandList(1);
                commandList.add(new RGSetRouteGuidanceMode(n4));
                commandList.execute("SetupListener.itemSelected.NAV_SETUP_SPEECH_NOTES_CHOICE");
                break;
            }
            case 40556: {
                Navigation.getModelBank().navSetupSpeechTelChoice.setValue(n2);
                this.saveState();
                break;
            }
            case 40585: {
                Navigation.getModelBank().navSetupPosMenuGapChoice.setValue(n2);
                break;
            }
            default: {
                logChannel.log(10000, 262242, (long)n);
            }
        }
    }

    public void setGuidanceMode(int n, boolean bl) {
        Navigation.getLogChannel().log(10000000, 262243, (long)n);
        if (Util.isBasic()) {
            int n2 = Navigation.getModelBank().navSetupSpeechNotesBasicChoice.getValue();
            switch (n) {
                case 1: {
                    n2 = 0;
                    break;
                }
                case 2: {
                    n2 = 1;
                    break;
                }
                default: {
                    Navigation.getLogChannel().log(10000000, 262244, (long)n);
                }
            }
            Navigation.getModelBank().navSetupSpeechNotesBasicChoice.setValue(n2);
        } else {
            int n3 = Navigation.getModelBank().navSetupSpeechNotesChoice.getValue();
            switch (n) {
                case 1: {
                    n3 = 0;
                    break;
                }
                case 0: {
                    n3 = 1;
                    break;
                }
                case 2: {
                    n3 = 2;
                    break;
                }
                default: {
                    Navigation.getLogChannel().log(10000000, 262245, (long)n);
                }
            }
            Navigation.getModelBank().navSetupSpeechNotesChoice.setValue(n3);
        }
        if (bl) {
            this.saveState();
        }
    }

    public int getGuidanceMode() {
        int n = 1;
        if (Util.isBasic()) {
            int n2 = Navigation.getModelBank().navSetupSpeechNotesBasicChoice.getValue();
            switch (n2) {
                case 0: {
                    n = 1;
                    break;
                }
                case 1: {
                    n = 2;
                    break;
                }
                default: {
                    n = 1;
                    break;
                }
            }
        } else {
            int n3 = Navigation.getModelBank().navSetupSpeechNotesChoice.getValue();
            switch (n3) {
                case 0: {
                    n = 1;
                    break;
                }
                case 1: {
                    n = 0;
                    break;
                }
                case 2: {
                    n = 2;
                    break;
                }
                default: {
                    n = 1;
                }
            }
        }
        return n;
    }

    public boolean announcementOnCall() {
        return Navigation.getModelBank().navSetupSpeechTelChoice.getValue() == 0;
    }

    public void fetchDemoModeStartPosition() {
        this.startPosition = null;
        if (Util.isBasic()) {
            final Route route = RouteManager.getInstance().getRoute(2);
            if (RouteUtil.getRouteLength(route) > 0) {
                this.startPosition = route.getDestinationAtPosition(0).getRouteLocation();
            }
        }
        else {
            this.startPosition = MapInterface.GetInstance().getDemoModeStartPosition();
        }
        if (this.startPosition != null) {
            final CommandList list = new CommandList(1);
            list.add(new RGSetPosition(this.startPosition));
            list.execute("SetupListener#fetchDemoModeStartPosition");
        }
        else {
            Navigation.getLogChannel().log(100000, 262246);
        }
    }

    public Location getDemoModeStartPosition() {
        Navigation.getLogChannel().log(10000000, 262247);
        if (this.startPosition == null) {
            PosPosition posPosition = Util.getVehiclePosition();
            if (posPosition.longitude != 0 && posPosition.latitude != 0) {
                this.startPosition = new Location(posPosition.longitude, posPosition.latitude);
            } else {
                this.startPosition = Util.TOR9;
            }
        }
        return this.startPosition;
    }

    public void keyPressed(int n) {
        switch (n) {
            case 40528: {
                Navigation.fireModelEvent(n);
                break;
            }
            case 40527: {
                HMIListenerManager.getInstance().getStoredListener().deleteLastDestinations();
                CityHistory.getInstance().deleteLastCityHistory();
                Navigation.fireModelEvent(n);
                break;
            }
            case 40540: {
                FunctionCounter.getInstance().incCounter(26);
                CommandList commandList = new CommandList(0);
                if (DSIResponseContainer.getInstance().isEtcDemoMode()) {
                    commandList.add(new RGStopGuidanceCommand());
                }
                commandList.add(RouteManager.getInstance().switchCurrentRouteType(2));
                commandList.execute("SetupListener.keyPressed.NAV_SETUP_P_MODE_SET_POS_BUTTON");
                Navigation.fireModelEvent(n);
                break;
            }
            case 40584: {
                Navigation.fireModelEvent(n);
                break;
            }
            case 40541: {
                this.fetchDemoModeStartPosition();
                Navigation.fireModelEvent(n);
                break;
            }
            default: {
                logChannel.log(10000, 262248, (long)n);
            }
        }
    }

    public void keyTyped(int n) {
    }

    public void keyReleased(int n) {
    }

    public void updateEtcDemoModeState(boolean bl) {
        Navigation.getModelBank().demoModeChoice.setValue(bl ? 0 : 1);
    }

    public void resetSettings() {
        this.itemSelected(40041, 1, 0);
        this.setGuidanceMode(1, false);
        this.itemSelected(40556, 0, 0);
        this.saveState();
    }

    void saveState() {
        StorageManager storageManager = Framework.getStorageManager();
        if (storageManager != null) {
            storageManager.setInt(StorageNaviKeys.PATH_S_GM, this.getGuidanceMode());
            storageManager.setInt(StorageNaviKeys.PATH_S_ST, Navigation.getModelBank().navSetupSpeechTelChoice.getValue());
        } else {
            logChannel.log(10000, 262249);
        }
    }

    public void loadState() {
        StorageManager storageManager = Framework.getStorageManager();
        if (storageManager != null) {
            int n = storageManager.getInt(StorageNaviKeys.PATH_S_GM, 1);
            this.setGuidanceMode(n, false);
            Navigation.getModelBank().navSetupSpeechTelChoice.setValue(storageManager.getInt(StorageNaviKeys.PATH_S_ST, 0));
        } else {
            logChannel.log(10000, 262250);
        }
    }
}

