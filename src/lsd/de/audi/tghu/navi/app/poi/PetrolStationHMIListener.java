/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.PhoneGateway;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.DSIResponseContainer;
import de.audi.tghu.navi.app.command.poi.InitPOIContextCommand;
import de.audi.tghu.navi.app.poi.POIContextManager;
import de.audi.tghu.navi.app.poi.POIWorkflowManager;
import de.audi.tghu.navi.app.poi.PetrolStationService;
import de.audi.tghu.navi.app.poi.PhoneUtil;
import de.audi.tghu.navi.app.util.FunctionCounter;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.Location;

public class PetrolStationHMIListener
implements ButtonListener,
ListListener,
TimerListener,
ATIPEventListener {
    public static final long CLOSE_DELAY = 30000L;
    private POIWorkflowManager workflowManager;
    private LogChannel logChannel = Navigation.getLogChannel();
    private NaviModelBank modelBank;
    private Timer closePopupTimer;
    private boolean ignoreFireTimer;

    public PetrolStationHMIListener() {
        this.logChannel.log(10000000, 263475);
        this.modelBank = Navigation.getModelBank();
        this.workflowManager = POIWorkflowManager.getInstance();
        this.closePopupTimer = new Timer(30000L, true, this);
        this.ignoreFireTimer = true;
        this.setListeners();
    }

    private final void setListeners() {
        this.modelBank.navFuelFeatureWarningYesButton.setButtonListener(this);
        this.modelBank.navFuelFeatureWarningNoButton.setButtonListener(this);
        this.modelBank.navMemPetrolStationFoundAlongRouteList.setListListener(this);
        this.modelBank.navMemPetrolStationFoundVicinityList.setListListener(this);
        this.modelBank.navMemPetrolStationDetailsPOIAsDestinationButton.setButtonListener(this);
        this.modelBank.navMemPetrolStationDetailsCallButton.setButtonListener(this);
        this.modelBank.navMemPetrolStationDetailsSaveInAdrButton.setButtonListener(this);
        this.modelBank.navSetupPModeFuelFeatureButton.setButtonListener(this);
    }

    public void popupFuelWarning() {
        this.ignoreFireTimer = false;
        Navigation.getInstance().showPopup(40001);
    }

    public void popupFuelWarningVisible() {
        Navigation.getLogChannel().log(10000000, 263476);
        this.closePopupTimer.restart();
    }

    public void fuelFeatureEntered() {
        Navigation.getLogChannel().log(10000000, 263477);
        POIContextManager.getInstance().contextEntered(1);
    }

    public void fuelFeatureLeft() {
        Navigation.getLogChannel().log(10000000, 263478);
        POIContextManager.getInstance().getCurrentContext().reset();
        POIContextManager.getInstance().contextLeft(1);
    }

    public void processEvent(ATIPEvent aTIPEvent) {
        this.logChannel.log(1000000, 263479, (Object)aTIPEvent);
        CommandList commandList = new CommandList();
        commandList.add(new InitPOIContextCommand(10, DSIResponseContainer.getInstance().getSoPosPositionCountryAbbreviation()));
        commandList.add(this.workflowManager.preparePetrolStationSearch());
        commandList.execute("PetrolStationHMIListener.processEvent");
        Navigation.fireModelEvent(40255);
    }

    public void cancelTimer(Timer timer) {
        this.logChannel.log(1000000, "PetrolStationHMIListener#cancelTimer() - Timer: %1", (Object)timer);
    }

    public void fireTimer(Timer timer) {
        this.logChannel.log(1000000, "PetrolStationHMIListener#fireTimer() - Timer: %1", (Object)timer);
        if (!this.ignoreFireTimer) {
            Navigation.getInstance().getSdsHandler().resumeSDS(false);
            Navigation.getInstance().removePopup(40001);
        } else {
            this.logChannel.log(1000000, 263480);
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        this.logChannel.log(1000000, 263481, (long)n);
        switch (n) {
            case 40255:
                FunctionCounter.getInstance().incCounter(39);
                this.ignoreFireTimer = true;
                Navigation.getInstance().getSdsHandler().silentAbort();
                this.modelBank.navPetrolStationSuffixChoice.setValue(0);
                this.modelBank.navEditWaitSyncChoice.setStatus(0);
                CommandList commandList = this.workflowManager.prepareNavigationReset(this);
                commandList.execute("PetrolStationHMIListener.NAV_FUEL_FEATURE_WARNING_YES_BUTTON");
                break;
            case 40254: {
                this.ignoreFireTimer = true;
                Navigation.getInstance().getSdsHandler().resumeSDS(false);
                Navigation.getInstance().removePopup(40001);
                break;
            }
            case 40354:
                Location location = PetrolStationService.getInstance().getCurrentPetrolStation();
                commandList = new CommandList();
                commandList.add(this.workflowManager.setLocationAsCurrentLD(location));
                commandList.add(new Command("PETROL_AS_DESTINATION_BUTTON"){

                    public void execute() {
                        Framework.getHMIService().fireSMEvent(0, 1005);
                        this.getCommandList().commandFinished();
                    }
                });
                commandList.execute("PetrolStationHMIListener.NAV_MEM_PETROL_STATION_DETAILS_P_O_I_AS_DESTINATION_BUTTON");
                Navigation.fireModelEvent(40354);
                break;
            case 40607:
                FunctionCounter.getInstance().incCounter(40);
                String string = this.modelBank.navMemPetrolStationDetailsPOINameLabel.getText();
                String string2 = this.modelBank.navMemPetrolStationDetailsPOITelLabel.getText();
                if (string2 != null && string2.length() > 0 && PhoneGateway.getInstance().phoneReady()) {
                    string2 = PhoneUtil.makePhonenumberDialable(string2);
                    this.logChannel.log(1000000, 263482, (Object)string, (Object)string2);
                    PhoneGateway.getInstance().dialNumber(string, string2, false);
                    Navigation.fireModelEvent(n);
                    Navigation.getInstance().removePopup(40001);
                    break;
                }
                this.logChannel.log(1000000, 263483, PhoneGateway.getInstance().phoneReady(), (Object)string2);
                break;
            case 40608:
                AddressBookHandler addressBookHandler = AddressBookHandler.getInstance();
                addressBookHandler.setSelectedPOILocation((Location)POIContextManager.getInstance().getCurrentContext().getSelectedPOILocation().clone());
                addressBookHandler.setAddressProvider(1);
                addressBookHandler.setMode(2);
                addressBookHandler.triggerStartView(0);
                Navigation.fireModelEvent(n);
                Navigation.getInstance().removePopup(40001);
                break;
            case 40539: {
                PetrolStationService.getInstance().updateFuelWarning(true);
                break;
            }
            default: {
                this.logChannel.log(100000, 263484, (long)n);
            }
        }
    }

    public void itemFocused(int n, int n2, int n3) {
        this.logChannel.log(10000000, 263485, (long)n, (long)n2);
        switch (n) {
            case 40360: {
                this.modelBank.navPetrolStationSuffixChoice.setValue(1);
                break;
            }
            case 40359: {
                this.modelBank.navPetrolStationSuffixChoice.setValue(2);
                break;
            }
            default:
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
        this.logChannel.log(10000000, 263486, (long)n, (long)n2);
        switch (n) {
            case 40359: {
                CommandList commandList;
                String string = PetrolStationService.getInstance().getAlongRouteSelectionInputFor(n2);
                LISpellerData lISpellerData = PetrolStationService.getInstance().getAlongRouteState();
                commandList = this.workflowManager.preparePetrolStationSelection(lISpellerData, string);
                commandList.execute("PetrolStationHMIListener#itemSelected(ALONG_ROUTE_LIST)");
                Navigation.fireModelEvent(40359);
                break;
            }
            case 40360: {
                CommandList commandList;
                String string = PetrolStationService.getInstance().getVicinitySelectionInputFor(n2);
                LISpellerData lISpellerData = PetrolStationService.getInstance().getVicinityState();
                commandList = this.workflowManager.preparePetrolStationSelection(lISpellerData, string);
                commandList.execute("PetrolStationHMIListener#itemSelected(VICINITY_LIST)");
                Navigation.fireModelEvent(40360);
                break;
            }
            default: {
                this.logChannel.log(100000, 263487, (long)n);
            }
        }
    }
}

