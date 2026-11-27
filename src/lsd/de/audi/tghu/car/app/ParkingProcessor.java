/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIServicePopin;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.power.PowerManager;
import de.audi.tghu.car.app.CarMenus;
import de.audi.tghu.car.app.RangeModelWatcherTimer;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystemListener;
import org.dsi.ifc.carparkingsystem.DistanceValuesFront;
import org.dsi.ifc.carparkingsystem.DistanceValuesRear;
import org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities;
import org.dsi.ifc.carparkingsystem.RVCInfo;

public class ParkingProcessor
implements ChoiceListener,
RangeListener,
DSICarParkingSystemListener,
ButtonListener {
    static boolean SIMULATION = true;
    private static final int PARKING_SYSTEM_RVC_ONLY = 1;
    private static final int PARKING_SYSTEM_APS_RVC = 2;
    private static final int PARKING_SYSTEM_APS_OPS = 3;
    private static final int PARKING_SYSTEM_APS_OPS_RVC = 4;
    private static final int OPS_RVC_SCREEN_SELECTOR_OPS = 0;
    private static final int OPS_RVC_SCREEN_SELECTOR_RVC = 1;
    private CarMenus carMenus;
    private short[] attributes = new short[]{2, 3, 4, 10, 5, 6, 8, 9, 1, 11, 13, 12, 14, 7, 15};
    private static int[] availableConstants = new int[]{0, 1, 2};
    boolean parkingPopupActive;
    private int parkingPopupId;
    private boolean rearViewAvailable;
    private int parkingSystemType;
    private boolean popupRequestedAtHMIService;
    private boolean inSettings;
    private boolean trailerHitched;
    private boolean trunkOpen;
    private boolean speedToHigh;
    private PowerManager powerManager;
    private int carOPSRearOuterFRChoiceValue;
    private int carOPSRearInnerFRChoiceValue;
    private int carOPSRearInnerFLChoiceValue;
    private int carOPSRearOuterFLChoiceValue;
    private RangeModelWatcherTimer rangeModelWatcherTimer = new RangeModelWatcherTimer();
    private boolean sideviewPopupRequestedAtHMIService;
    private int sideviewPopupId;
    boolean sideviewPopupActive;
    private boolean powerStateParkingActive;
    private boolean powerStateSideviewActive;
    private boolean startupManagerStateParkingActive;
    private boolean startupManagerStateSideviewActive;
    static CarMenus carMenusInstance;
    private static final int POPUP_ACTION_SHOW = 1;
    private static final int POPUP_ACTION_CANCEL = 2;
    private static final int POPUP_ACTION_QUEUE = 3;
    private static final int POPUP_ACTION_CANCELLED_BY_HMI = 4;
    private static final int POPUP_ACTION_SHOW_SETTINGS = 5;
    private static final int POPUP_ACTION_QUEUE_SETTINGS = 6;
    private static final int POPUP_ACTION_SHOW_GENERAL = 7;
    private ParkingSystemCapabilities lastParkingSystemCapabilities = new ParkingSystemCapabilities(1, 1, 1, 1, 1, 1, 1);
    boolean hmiReadySent;
    boolean popupRequested;

    public ParkingProcessor(CarMenus carMenus) {
        this.carMenus = carMenus;
        this.createParkingListener();
        this.powerManager = Framework.getPowerManager();
        carMenus.modelBank.carSystemApsMainDisplayAPSChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemApsFreqFRange.setLimits(1, 9, 1);
        carMenus.modelBank.carSystemApsFreqFRange.setRangeListener(this);
        carMenus.modelBank.carSystemApsFreqFRange.setValue(1);
        carMenus.modelBank.carSystemApsFreqRRange.setLimits(1, 9, 1);
        carMenus.modelBank.carSystemApsFreqRRange.setRangeListener(this);
        carMenus.modelBank.carSystemApsFreqRRange.setValue(1);
        carMenus.modelBank.carSystemApsVolFRange.setLimits(1, 9, 1);
        carMenus.modelBank.carSystemApsVolFRange.setRangeListener(this);
        carMenus.modelBank.carSystemApsVolFRange.setValue(1);
        carMenus.modelBank.carSystemApsVolRRange.setLimits(1, 9, 1);
        carMenus.modelBank.carSystemApsVolRRange.setRangeListener(this);
        carMenus.modelBank.carSystemApsVolRRange.setValue(1);
        carMenus.modelBank.carSystemApsVolRange.setRangeListener(this);
        carMenus.modelBank.carSystemApsEntertainmentRange.setRangeListener(this);
        carMenus.modelBank.carMuteAPSButton.setButtonListener(this);
        carMenus.modelBank.carChangeParkingModeButton.setButtonListener(this);
        carMenus.modelBank.carOpsSelectGraphicButton.setButtonListener(this);
        carMenus.modelBank.carOpsSelectRearviewButton.setButtonListener(this);
        carMenus.modelBank.carOpsSettingsBackButton.setButtonListener(this);
        carMenus.modelBank.carOpsSettingsRvcButton.setButtonListener(this);
        carMenus.modelBank.carOpsSettingsOpsRvcButton.setButtonListener(this);
        carMenus.modelBank.carOpsSettingsOpsButton.setButtonListener(this);
        carMenus.modelBank.carOPSFront1Label.setText("   1");
        carMenus.modelBank.carOPSFront2Label.setText("   2");
        carMenus.modelBank.carOPSFront3Label.setText("   3");
        carMenus.modelBank.carOPSFront4Label.setText("   4");
        carMenus.modelBank.carOPSBack1Label.setText("1   ");
        carMenus.modelBank.carOPSBack2Label.setText("2   ");
        carMenus.modelBank.carOPSBack3Label.setText("3   ");
        carMenus.modelBank.carOPSBack4Label.setText("4   ");
        carMenus.modelBank.displayContextChoice.setValue(0);
        carMenus.modelBank.carOpsTrailerTypeChoice.setValue(0);
        carMenus.modelBank.carOpsShowRearViewSoftkeyChoice.setValue(1);
        block0 : switch (carMenus.carCodingOptionVehicleModelLine) {
            case 0: {
                carMenus.modelBank.carModelTypeChoice.setValue(0);
                break;
            }
            case 1: {
                switch (carMenus.carCodingOptionVehicleDerivat) {
                    case 0: {
                        carMenus.modelBank.carModelTypeChoice.setValue(1);
                        break block0;
                    }
                    case 1: {
                        carMenus.modelBank.carModelTypeChoice.setValue(2);
                        break block0;
                    }
                    case 5: {
                        carMenus.modelBank.carModelTypeChoice.setValue(2);
                        break block0;
                    }
                }
                carMenus.modelBank.carModelTypeChoice.setValue(1);
                break;
            }
            case 2: {
                carMenus.modelBank.carModelTypeChoice.setValue(3);
                break;
            }
            case 4: {
                carMenus.modelBank.carModelTypeChoice.setValue(8);
                break;
            }
            case 3: {
                switch (carMenus.carCodingOptionVehicleDerivat) {
                    case 0: {
                        carMenus.modelBank.carModelTypeChoice.setValue(7);
                        break block0;
                    }
                    case 1: {
                        carMenus.modelBank.carModelTypeChoice.setValue(5);
                        break block0;
                    }
                    case 3: {
                        carMenus.modelBank.carModelTypeChoice.setValue(4);
                        break block0;
                    }
                    case 2: {
                        carMenus.modelBank.carModelTypeChoice.setValue(6);
                        break block0;
                    }
                }
                carMenus.modelBank.carModelTypeChoice.setValue(7);
                break;
            }
            default: {
                carMenus.modelBank.carModelTypeChoice.setValue(1);
            }
        }
        this.showOPSinRVCImage(false);
    }

    public void setDSIValue(int n) {
        ParkingProcessor.parkingTest(n);
    }

    public static void parkingTest(int n) {
        ParkingProcessor.carMenusInstance.parkingProcessor.requestPopup(1);
        System.out.println("parkingProcessor.requestPopup 1");
    }

    void createParkingListener() {
        if (this.carMenus.dsiCarParkingSystem != null) {
            try {
                this.carMenus.lcDSIParking.log(1000000, 393608, (Object)this.attributes);
                this.carMenus.dsiCarParkingSystem.setNotification(this.attributes, (DSIListener)this);
                this.carMenus.dsiCarParkingSystem.setHMIStateIsReady(true);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log(10000000, 393218);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log(10000000, 393219);
                dSIFatalException.printStackTrace();
            }
        }
    }

    private void setCapabilityState(ChoiceModelApp choiceModelApp, int n) {
        switch (n) {
            case 2: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(1);
                break;
            }
            case 0: {
                choiceModelApp.setValue(0);
                choiceModelApp.setStatus(0);
                break;
            }
            case 1: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(0);
                break;
            }
            default:
        }
    }

    private void setPowerStateInactive() {
        if (!this.powerStateParkingActive && !this.powerStateSideviewActive) {
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.setPowerStateInactive(): set EXTENDED_POWERSTATE_REARVIEW_INACTIVE");
            this.powerManager.setExtendedPowerState(101);
        }
    }

    private void setStartupManagerStateInactive() {
        if (!this.startupManagerStateParkingActive && !this.startupManagerStateSideviewActive) {
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.setStartupManagerStateInactive(): setRVCActive -> false");
            Framework.getStartupManager().setRVCActive(false);
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        if (this.carMenus.dsiCarParkingSystem == null) {
            this.carMenus.logChannel.log(10000, 393609, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393610, (long)n, (long)n2);
        try {
            switch (n) {
                case 60166: {
                    switch (n2) {
                        case 0: {
                            this.carMenus.lcDSIParking.log(1000000, 393611);
                            this.carMenus.dsiCarParkingSystem.setAPSDefaultParkingMode(0);
                            break;
                        }
                        case 1: {
                            if (this.rearViewAvailable) {
                                this.carMenus.lcDSIParking.log(1000000, 393612);
                                this.carMenus.dsiCarParkingSystem.setAPSDefaultParkingMode(2);
                                break;
                            }
                            this.carMenus.lcDSIParking.log(1000000, 393613);
                            this.carMenus.dsiCarParkingSystem.setAPSDefaultParkingMode(1);
                            break;
                        }
                        default:
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsMainDisplayAPSChoice.setValue(n2);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393614, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393615, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393615, (Throwable)dSINonFatalException);
        }
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
        switch (n) {
            case 60163: {
                this.carMenus.modelBank.carSystemApsFreqFRange.fireEvent(0);
                break;
            }
            case 60164: {
                this.carMenus.modelBank.carSystemApsFreqRRange.fireEvent(0);
                break;
            }
            case 60170: {
                this.carMenus.modelBank.carSystemApsVolFRange.fireEvent(0);
                break;
            }
            case 60171: {
                this.carMenus.modelBank.carSystemApsVolRRange.fireEvent(0);
                break;
            }
            case 60169: {
                this.carMenus.modelBank.carSystemApsVolRange.fireEvent(0);
                break;
            }
            case 60086: {
                this.switchRVCParkingMode();
                break;
            }
            case 60110: {
                this.switchAPSMute();
                break;
            }
            case 60131: {
                this.carMenus.modelBank.displayContextChoice.setValue(0);
                this.carMenus.modelBank.carOpsSelectGraphicButton.fireEvent(0);
                this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.setValue(0);
                this.popupAction(60014, 3);
                this.popupAction(60012, 1);
                break;
            }
            case 60132: {
                this.carMenus.modelBank.carOpsSelectRearviewButton.fireEvent(0);
                this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.setValue(1);
                this.popupAction(60012, 3);
                if (this.parkingSystemType == 4) {
                    this.popupAction(60013, 1);
                    break;
                }
                this.popupAction(60014, 1);
                break;
            }
            case 60133: {
                this.carMenus.modelBank.carOpsSettingsBackButton.fireEvent(0);
                break;
            }
            case 60136: {
                this.carMenus.modelBank.displayContextChoice.setValue(0);
                this.carMenus.modelBank.carOpsSettingsRvcButton.fireEvent(0);
                this.popupAction(60014, 3);
                this.popupAction(60013, 5);
                this.inSettings = true;
                break;
            }
            case 60135: {
                this.carMenus.modelBank.displayContextChoice.setValue(0);
                this.carMenus.modelBank.carOpsSettingsOpsRvcButton.fireEvent(0);
                this.popupAction(60013, 3);
                this.popupAction(60013, 5);
                this.inSettings = true;
                break;
            }
            case 60134: {
                this.carMenus.modelBank.carOpsSettingsOpsButton.fireEvent(0);
                this.popupAction(60012, 3);
                this.popupAction(60013, 5);
                this.inSettings = true;
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393616, (long)n);
            }
        }
    }

    public void parkingSettingsReturned() {
        this.inSettings = false;
        if (this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.getValue() == 1) {
            if (this.parkingSystemType == 4) {
                this.popupAction(60013, 1);
            } else {
                this.popupAction(60014, 1);
            }
        } else {
            this.popupAction(60012, 1);
        }
    }

    private void switchRVCParkingMode() {
        this.carMenus.logChannel.log(10000000, 393617, (long)this.carMenus.modelBank.carParkingModeChoice.getValue());
        this.carMenus.modelBank.carParkingModeChoice.setValue(this.carMenus.modelBank.carParkingModeChoice.getValue() ^ 1);
        this.carMenus.logChannel.log(10000000, 393618, (long)this.carMenus.modelBank.carParkingModeChoice.getValue());
        try {
            this.carMenus.lcDSIParking.log(1000000, 393619, (Object)(this.carMenus.modelBank.carParkingModeChoice.getValue() == 0 ? "RVCPARKINGMODE_PARALLELTOROAD" : "RVCPARKINGMODE_PARKBOX"));
            this.carMenus.dsiCarParkingSystem.setRVCParkingMode(this.carMenus.modelBank.carParkingModeChoice.getValue() == 0 ? 1 : 0);
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393620, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393620, (Throwable)dSINonFatalException);
        }
    }

    private void switchAPSMute() {
        this.carMenus.logChannel.log(10000000, 393621, (long)this.carMenus.modelBank.carMuteLabelChoice.getValue());
        this.carMenus.modelBank.carMuteLabelChoice.setValue(this.carMenus.modelBank.carMuteLabelChoice.getValue() ^ 1);
        this.carMenus.logChannel.log(10000000, 393622, (long)this.carMenus.modelBank.carMuteLabelChoice.getValue());
        try {
            this.carMenus.lcDSIParking.log(1000000, 393623, this.carMenus.modelBank.carMuteLabelChoice.getValue() == 0 ? false : true);
            this.carMenus.dsiCarParkingSystem.setAPSMute(this.carMenus.modelBank.carMuteLabelChoice.getValue() == 0 ? false : true);
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393624, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393624, (Throwable)dSINonFatalException);
        }
    }

    public void keyReleased(int n) {
    }

    public void decrement(int n, int n2) {
        if (this.carMenus.dsiCarParkingSystem == null) {
            this.carMenus.logChannel.log(10000, 393625, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393626, (long)n, (long)n2);
        int n3;
        try {
            switch (n) {
                case 60163: {
                    n3 = this.carMenus.modelBank.carSystemApsFreqFRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIParking.log(1000000, 393627, (long)n3);
                    this.carMenus.dsiCarParkingSystem.setAPSFrequenceFront(n3);
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemApsFreqFRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsFreqFRange.setValue(n3);
                    }
                    break;
                }
                case 60164: {
                    n3 = this.carMenus.modelBank.carSystemApsFreqRRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIParking.log(1000000, 393628, (long)n3);
                    this.carMenus.dsiCarParkingSystem.setAPSFrequenceRear(n3);
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemApsFreqRRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsFreqRRange.setValue(n3);
                    }
                    break;
                }
                case 60170: {
                    n3 = this.carMenus.modelBank.carSystemApsVolFRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIParking.log(1000000, 393629, (long)n3);
                    this.carMenus.dsiCarParkingSystem.setAPSVolumeFront(n3);
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemApsVolFRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsVolFRange.setValue(n3);
                    }
                    break;
                }
                case 60171: {
                    n3 = this.carMenus.modelBank.carSystemApsVolRRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIParking.log(1000000, 393630, (long)n3);
                    this.carMenus.dsiCarParkingSystem.setAPSVolumeRear(n3);
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemApsVolRRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsVolRRange.setValue(n3);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393631, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393632, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393632, (Throwable)dSINonFatalException);
        }
    }

    public void increment(int n, int n2) {
        if (this.carMenus.dsiCarParkingSystem == null) {
            this.carMenus.logChannel.log(10000, 393633, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393634, (long)n, (long)n2);
        int n3;
        try {
            switch (n) {
                case 60163: {
                    n3 = this.carMenus.modelBank.carSystemApsFreqFRange.getValue() + n2;
                    if (n3 > 9) {
                        n3 = 9;
                    }
                    this.carMenus.lcDSIParking.log(1000000, 393627, (long)n3);
                    this.carMenus.dsiCarParkingSystem.setAPSFrequenceFront(n3);
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemApsFreqFRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsFreqFRange.setValue(n3);
                    }
                    break;
                }
                case 60164: {
                    n3 = this.carMenus.modelBank.carSystemApsFreqRRange.getValue() + n2;
                    if (n3 > 9) {
                        n3 = 9;
                    }
                    this.carMenus.lcDSIParking.log(1000000, 393628, (long)n3);
                    this.carMenus.dsiCarParkingSystem.setAPSFrequenceRear(n3);
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemApsFreqRRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsFreqRRange.setValue(n3);
                    }
                    break;
                }
                case 60170: {
                    n3 = this.carMenus.modelBank.carSystemApsVolFRange.getValue() + n2;
                    if (n3 > 9) {
                        n3 = 9;
                    }
                    this.carMenus.lcDSIParking.log(1000000, 393629, (long)n3);
                    this.carMenus.dsiCarParkingSystem.setAPSVolumeFront(n3);
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemApsVolFRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsVolFRange.setValue(n3);
                    }
                    break;
                }
                case 60171: {
                    n3 = this.carMenus.modelBank.carSystemApsVolRRange.getValue() + n2;
                    if (n3 > 9) {
                        n3 = 9;
                    }
                    this.carMenus.lcDSIParking.log(1000000, 393630, (long)n3);
                    this.carMenus.dsiCarParkingSystem.setAPSVolumeRear(n3);
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carSystemApsVolRRange, n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemApsVolRRange.setValue(n3);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393635, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393636, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393636, (Throwable)dSINonFatalException);
        }
    }

    public void popupVisible(int n) {
        if (this.isParkingPopupId(n)) {
            this.carMenus.logChannel.log(10000000, 393637, (long)n);
            if (this.popupRequestedAtHMIService) {
                this.carMenus.logChannel.log(10000000, 393638, (long)n);
                if (this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.getValue() == 1) {
                    if (this.parkingSystemType == 4) {
                        this.popupAction(60013, 1);
                    } else {
                        this.popupAction(60014, 1);
                    }
                } else {
                    this.popupAction(60012, 1);
                }
            } else {
                this.carMenus.logChannel.log(10000000, 393639, (long)n);
            }
        } else if (this.isSideviewPopupId(n)) {
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupVisible: id = %1 (Sideview)", (long)n);
            if (this.sideviewPopupRequestedAtHMIService) {
                this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupVisible: sending SHOW", (long)n);
                this.sideviewPopupAction(n, 1);
            } else {
                this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupVisible: ignored, because popup not requested");
            }
        } else {
            this.carMenus.logChannel.log(10000000, 393640, (long)n);
        }
    }

    public void popupHidden(int n) {
        if (this.isParkingPopupId(n)) {
            this.carMenus.logChannel.log(10000000, 393641, (long)n);
            if (this.popupRequestedAtHMIService) {
                this.carMenus.logChannel.log(10000000, 393642, (long)n);
                this.popupAction(n, 3);
                this.popupAction(n, 7);
            } else {
                this.carMenus.logChannel.log(10000000, 393643, (long)n);
            }
        } else if (this.isSideviewPopupId(n)) {
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupHidden: id = %1 (Sideview)", (long)n);
            if (this.sideviewPopupRequestedAtHMIService) {
                this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupRemoved: sending QUEUE", (long)n);
                this.sideviewPopupAction(n, 3);
            } else {
                this.carMenus.logChannel.log(10000000, 393647, (long)n);
            }
        } else {
            this.carMenus.logChannel.log(10000000, 393644, (long)n);
        }
    }

    public void popupRemoved(int n) {
        if (this.isParkingPopupId(n)) {
            this.carMenus.logChannel.log(10000000, 393645, (long)n);
            if (this.popupRequestedAtHMIService) {
                this.carMenus.logChannel.log(10000000, 393646, (long)n);
                this.popupAction(n, 4);
            } else {
                this.carMenus.logChannel.log(10000000, 393647, (long)n);
            }
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupRemoved(): trying to set EXTENDED_POWERSTATE_REARVIEW_INACTIVE");
            this.powerStateParkingActive = false;
            this.startupManagerStateParkingActive = false;
            this.setPowerStateInactive();
            this.setStartupManagerStateInactive();
        } else if (this.isSideviewPopupId(n)) {
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupRemoved: id = %1 (Sideview)", (long)n);
            if (this.sideviewPopupRequestedAtHMIService) {
                this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupRemoved: sending CANCEL", (long)n);
                this.sideviewPopupAction(n, 4);
            } else {
                this.carMenus.logChannel.log(10000000, 393647, (long)n);
            }
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.popupRemoved(SIDEVIEW): trying to set EXTENDED_POWERSTATE_REARVIEW_INACTIVE");
            this.powerStateSideviewActive = false;
            this.startupManagerStateSideviewActive = false;
            this.setPowerStateInactive();
            this.setStartupManagerStateInactive();
        } else {
            this.carMenus.logChannel.log(10000000, 393649, (long)n);
        }
    }

    boolean isParkingPopupId(int n) {
        return n == 60016 || n == 60014 || n == 60012 || n == 60013;
    }

    boolean isSideviewPopupId(int n) {
        return n == 60017;
    }

    void popupAction(int n, int n2) {
        try {
            this.carMenus.logChannel.log(10000000, 393650, (long)n, (long)n2);
            int n3 = 0;
            switch (n) {
                case 60016: {
                    n3 = 2;
                    break;
                }
                case 60014: {
                    n3 = 2;
                    break;
                }
                case 60012: {
                    n3 = 1;
                    break;
                }
                case 60013: {
                    n3 = 3;
                    break;
                }
                default:
            }
            if (n3 == 0) {
                this.carMenus.logChannel.log(10000000, 393651, (long)n);
                return;
            }
            try {
                switch (n2) {
                    case 1: {
                        this.carMenus.lcDSIParking.log(1000000, 393652, (long)n3);
                        if (!this.parkingPopupActive) {
                            this.parkingPopupId = n;
                        }
                        this.carMenus.dsiCarParkingSystem.showPopup(n3);
                        break;
                    }
                    case 2: {
                        this.parkingPopupActive = false;
                        this.carMenus.lcDSIParking.log(1000000, 393653, (long)n3);
                        this.carMenus.lcDSIParking.log(1000000, 393654, false);
                        this.carMenus.dsiCarParkingSystem.cancelPopupNew(n3, false);
                        if (this.carMenus.climateProcessor != null) {
                            this.carMenus.climateProcessor.processQueuedPopins();
                        }
                        break;
                    }
                    case 4: {
                        this.parkingPopupActive = false;
                        this.carMenus.lcDSIParking.log(1000000, 393653, (long)n3);
                        this.carMenus.lcDSIParking.log(1000000, 393654, true);
                        this.carMenus.dsiCarParkingSystem.cancelPopupNew(n3, true);
                        if (this.carMenus.climateProcessor != null) {
                            this.carMenus.climateProcessor.processQueuedPopins();
                        }
                        break;
                    }
                    case 3: {
                        this.carMenus.lcDSIParking.log(1000000, 393656, (long)n3);
                        this.carMenus.dsiCarParkingSystem.queuePopup(n3);
                        break;
                    }
                    case 5: {
                        n3 = 4;
                        this.carMenus.lcDSIParking.log(1000000, 393657);
                        this.carMenus.dsiCarParkingSystem.showPopup(n3);
                        break;
                    }
                    case 6: {
                        n3 = 4;
                        this.carMenus.lcDSIParking.log(1000000, 393656, (long)n3);
                        this.carMenus.dsiCarParkingSystem.queuePopup(n3);
                        break;
                    }
                    case 7: {
                        n3 = 5;
                        this.carMenus.lcDSIParking.log(1000000, 393658);
                        this.carMenus.dsiCarParkingSystem.showPopup(n3);
                        break;
                    }
                    default:
                }
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log(10000, 393659, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log(10000, 393659, (Throwable)dSINonFatalException);
            }
        }
        catch (Throwable throwable) {
            System.err.println("ParkingProcessor.popupAction: state t reached");
            System.err.println("ParkingProcessor.popupAction: logChannel          == " + this.carMenus.logChannel);
            System.err.println("ParkingProcessor.popupAction: lcDSIParking        == " + this.carMenus.lcDSIParking);
            System.err.println("ParkingProcessor.popupAction: dsiCarParkingSystem == " + this.carMenus.dsiCarParkingSystem);
        }
    }

    void sideviewPopupAction(int n, int n2) {
        this.carMenus.logChannel.log(10000000, "ParkingProcessor.sideviewPopupAction: id = %1, action = %2", (long)n, (long)n2);
        int n3 = 0;
        switch (n) {
            case 60017: {
                n3 = 1;
                break;
            }
            default:
        }
        if (n3 == 0) {
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.sideviewPopupAction: ignored id = %1", (long)n);
            return;
        }
        try {
            switch (n2) {
                case 1: {
                    this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor: dsiCarParkingSystem.showPopupSvc() popup = %1", (long)n3);
                    if (!this.sideviewPopupActive) {
                        this.sideviewPopupId = n;
                    }
                    this.carMenus.dsiCarParkingSystem.showPopupSvc(n3);
                    break;
                }
                case 2: {
                    this.sideviewPopupActive = false;
                    this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor: dsiCarParkingSystem.cancelPopupNewSvc() popup = %1", (long)n3);
                    this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor: dsiCarParkingSystem.cancelPopupNewSvc() sourcecancel = %1", false);
                    this.carMenus.dsiCarParkingSystem.cancelPopupNewSvc(n3, false);
                    if (this.carMenus.climateProcessor != null) {
                        this.carMenus.climateProcessor.processQueuedPopins();
                    }
                    break;
                }
                case 4: {
                    this.sideviewPopupActive = false;
                    this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor: dsiCarParkingSystem.cancelPopupNewSvc() popup = %1", (long)n3);
                    this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor: dsiCarParkingSystem.cancelPopupNewSvc() sourcecancel = %1", true);
                    this.carMenus.dsiCarParkingSystem.cancelPopupNewSvc(n3, true);
                    if (this.carMenus.climateProcessor != null) {
                        this.carMenus.climateProcessor.processQueuedPopins();
                    }
                    break;
                }
                case 3: {
                    this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor: dsiCarParkingSystem.queuePopupSvc() popup = %1", (long)n3);
                    this.carMenus.dsiCarParkingSystem.queuePopupSvc(n3);
                    break;
                }
                case 7: {
                    n3 = 5;
                    this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor: dsiCarParkingSystem.showPopup() popup = GENERAL");
                    this.carMenus.dsiCarParkingSystem.showPopupSvc(n3);
                    break;
                }
                default:
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, "ERR: ParkingProcessor.sideviewPopupAction: %1", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, "ERR: ParkingProcessor.sideviewPopupAction: %1", (Throwable)dSINonFatalException);
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateParkingSystemCapabilities(ParkingSystemCapabilities parkingSystemCapabilities, int n) {
        this.carMenus.lcDSIParking.log(1000000, 393660, (Object)parkingSystemCapabilities);
        if (n != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        this.lastParkingSystemCapabilities = parkingSystemCapabilities;
        this.updateParkingSystemMenuEntryStates();
    }

    private void updateParkingSystemMenuEntryStates() {
        if (this.lastParkingSystemCapabilities == null) {
            return;
        }
        int n = this.lastParkingSystemCapabilities.getOpticalParkingSystem();
        int n2 = this.lastParkingSystemCapabilities.getRearviewCamera();
        if (n == 2 || n2 == 2) {
            this.setCapabilityState(this.carMenus.modelBank.carSystemApsDisplayAvailableChoice, 2);
        } else if (n == 1 || n2 == 1) {
            this.setCapabilityState(this.carMenus.modelBank.carSystemApsDisplayAvailableChoice, 1);
        } else {
            this.setCapabilityState(this.carMenus.modelBank.carSystemApsDisplayAvailableChoice, 0);
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemApsFrontAvailableChoice, this.lastParkingSystemCapabilities.getParkingSystemFront());
        this.setCapabilityState(this.carMenus.modelBank.carSystemApsRearAvailableChoice, this.lastParkingSystemCapabilities.getParkingSystemRear());
        this.setCapabilityState(this.carMenus.modelBank.carSystemApsEntertainmentAvailableChoice, this.lastParkingSystemCapabilities.getEntertainmentVolume());
        this.setCapabilityState(this.carMenus.modelBank.carSystemApsMuteAvailableChoice, this.lastParkingSystemCapabilities.getAPSMute());
        int[] nArray = new int[]{this.lastParkingSystemCapabilities.getEntertainmentVolume(), this.lastParkingSystemCapabilities.getParkingSystemFront(), this.lastParkingSystemCapabilities.getParkingSystemRear(), this.lastParkingSystemCapabilities.getOpticalParkingSystem(), this.lastParkingSystemCapabilities.getRearviewCamera()};
        this.rearViewAvailable = this.lastParkingSystemCapabilities.getRearviewCamera() == 2;
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableApsChoice, nArray, availableConstants, this.carMenus.carViewOptionParking);
        if (this.lastParkingSystemCapabilities.getParkingSystemFront() == 0 && this.lastParkingSystemCapabilities.getParkingSystemRear() == 0) {
            if (this.lastParkingSystemCapabilities.getRearviewCamera() != 0) {
                this.parkingSystemType = 1;
                this.carMenus.logChannel.log(1000000, 393661);
            }
        } else if (this.lastParkingSystemCapabilities.getOpticalParkingSystem() != 0 && this.lastParkingSystemCapabilities.getRearviewCamera() != 0) {
            this.parkingSystemType = 4;
            this.carMenus.logChannel.log(1000000, 393662);
        } else if (this.lastParkingSystemCapabilities.getOpticalParkingSystem() != 0) {
            this.parkingSystemType = 3;
            this.carMenus.logChannel.log(1000000, 393663);
        } else if (this.lastParkingSystemCapabilities.getRearviewCamera() != 0) {
            this.parkingSystemType = 2;
            this.carMenus.logChannel.log(1000000, 393664);
        }
        if (this.parkingSystemType == 4) {
            this.carMenus.modelBank.carOpsShowRearViewSoftkeyChoice.setValue(1);
        } else {
            this.carMenus.modelBank.carOpsShowRearViewSoftkeyChoice.setValue(0);
        }
    }

    public void updateAPSDefaultParkingMode(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, 393665, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                this.carMenus.modelBank.carSystemApsMainDisplayAPSChoice.setValue(0);
                break;
            }
            case 1: {
                this.carMenus.modelBank.carSystemApsMainDisplayAPSChoice.setValue(1);
                break;
            }
            case 2: {
                this.carMenus.modelBank.carSystemApsMainDisplayAPSChoice.setValue(1);
                break;
            }
            case 3: {
                this.carMenus.modelBank.carSystemApsMainDisplayAPSChoice.setValue(1);
                break;
            }
            default:
        }
    }

    public void updateAPSFrequenceFront(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, 393666, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        if (n > 9) {
            n = 9;
        } else if (n < 1) {
            n = 1;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carSystemApsFreqFRange, n);
    }

    public void updateAPSFrequenceRear(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, 393667, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        if (n > 9) {
            n = 9;
        } else if (n < 1) {
            n = 1;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carSystemApsFreqRRange, n);
    }

    public void updateAPSVolumeFront(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, 393668, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        if (n > 9) {
            n = 9;
        } else if (n < 1) {
            n = 1;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carSystemApsVolFRange, n);
    }

    public void updateAPSVolumeRear(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, 393669, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        if (n > 9) {
            n = 9;
        } else if (n < 1) {
            n = 1;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carSystemApsVolRRange, n);
    }

    public void updateTrailerHitched(boolean bl, int n) {
        this.carMenus.lcDSIParking.log(1000000, 393670, bl);
        if (n != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        this.trailerHitched = bl;
        if (bl) {
            this.carMenus.modelBank.carOPSRearOuterFRChoice.setValue(0);
            this.carMenus.modelBank.carOPSRearInnerFRChoice.setValue(0);
            this.carMenus.modelBank.carOPSRearInnerFLChoice.setValue(0);
            this.carMenus.modelBank.carOPSRearOuterFLChoice.setValue(0);
            this.carMenus.modelBank.carOpsTrailerTypeChoice.setValue(1);
        } else {
            this.carMenus.modelBank.carOpsTrailerTypeChoice.setValue(0);
            this.carMenus.modelBank.carOPSRearOuterFRChoice.setValue(this.carOPSRearOuterFRChoiceValue);
            this.carMenus.modelBank.carOPSRearInnerFRChoice.setValue(this.carOPSRearInnerFRChoiceValue);
            this.carMenus.modelBank.carOPSRearInnerFLChoice.setValue(this.carOPSRearInnerFLChoiceValue);
            this.carMenus.modelBank.carOPSRearOuterFLChoice.setValue(this.carOPSRearOuterFLChoiceValue);
        }
    }

    private int checkOPSValue(int n, int n2, int n3) {
        return n < n2 || n > n3 ? 0 : n;
    }

    public void updateDistanceValuesFront(DistanceValuesFront distanceValuesFront, int n) {
        this.carMenus.lcDSIParkingValues.log(1000000, 393671, (Object)distanceValuesFront);
        if (n != 1) {
            this.carMenus.lcDSIParkingValues.log(1000000, 393301);
            return;
        }
        this.showOPSinRVCImage(true);
        this.carMenus.modelBank.carOPSFront1Label.setText("   " + Integer.toString(distanceValuesFront.getDistanceRight()));
        this.carMenus.modelBank.carOPSFront2Label.setText("   " + Integer.toString(distanceValuesFront.getDistanceMiddleRight()));
        this.carMenus.modelBank.carOPSFront3Label.setText("   " + Integer.toString(distanceValuesFront.getDistanceMiddleLeft()));
        this.carMenus.modelBank.carOPSFront4Label.setText("   " + Integer.toString(distanceValuesFront.getDistanceLeft()));
        this.carMenus.modelBank.carOPSFrontOuterFRChoice.setValue(this.checkOPSValue(distanceValuesFront.getDistanceRight(), 1, 6));
        this.carMenus.modelBank.carOPSFrontInnerFRChoice.setValue(this.checkOPSValue(distanceValuesFront.getDistanceMiddleRight(), 1, 8));
        this.carMenus.modelBank.carOPSFrontInnerFLChoice.setValue(this.checkOPSValue(distanceValuesFront.getDistanceMiddleLeft(), 1, 8));
        this.carMenus.modelBank.carOPSFrontOuterFLChoice.setValue(this.checkOPSValue(distanceValuesFront.getDistanceLeft(), 1, 6));
    }

    public void updateDistanceValuesRear(DistanceValuesRear distanceValuesRear, int n) {
        this.carMenus.lcDSIParkingValues.log(1000000, 393672, (Object)distanceValuesRear);
        if (n != 1) {
            this.carMenus.lcDSIParkingValues.log(1000000, 393301);
            return;
        }
        this.showOPSinRVCImage(true);
        this.carMenus.modelBank.carOPSBack1Label.setText(Integer.toString(distanceValuesRear.getDistanceRight()) + "   ");
        this.carMenus.modelBank.carOPSBack2Label.setText(Integer.toString(distanceValuesRear.getDistanceMiddleRight()) + "   ");
        this.carMenus.modelBank.carOPSBack3Label.setText(Integer.toString(distanceValuesRear.getDistanceMiddleLeft()) + "   ");
        this.carMenus.modelBank.carOPSBack4Label.setText(Integer.toString(distanceValuesRear.getDistanceLeft()) + "   ");
        if (!this.trailerHitched) {
            this.carMenus.modelBank.carOPSRearOuterFRChoice.setValue(this.checkOPSValue(distanceValuesRear.getDistanceRight(), 1, 4));
            this.carMenus.modelBank.carOPSRearInnerFRChoice.setValue(this.checkOPSValue(distanceValuesRear.getDistanceMiddleRight(), 1, 11));
            this.carMenus.modelBank.carOPSRearInnerFLChoice.setValue(this.checkOPSValue(distanceValuesRear.getDistanceMiddleLeft(), 1, 11));
            this.carMenus.modelBank.carOPSRearOuterFLChoice.setValue(this.checkOPSValue(distanceValuesRear.getDistanceLeft(), 1, 4));
        }
        this.carOPSRearOuterFRChoiceValue = this.carMenus.modelBank.carOPSRearOuterFRChoice.getValue();
        this.carOPSRearInnerFRChoiceValue = this.carMenus.modelBank.carOPSRearInnerFRChoice.getValue();
        this.carOPSRearInnerFLChoiceValue = this.carMenus.modelBank.carOPSRearInnerFLChoice.getValue();
        this.carOPSRearOuterFLChoiceValue = this.carMenus.modelBank.carOPSRearOuterFLChoice.getValue();
    }

    public void updateAPSMute(boolean bl, int n) {
        this.carMenus.lcDSIParking.log(1000000, 393673, bl);
        if (n != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carMuteLabelChoice.setValue(bl ? 1 : 0);
    }

    public void updateRVCDefaultParkingMode(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, 393675, (long)n);
        this.carMenus.lcDSIParking.log(1000000, 393676);
    }

    public void updateRVCParkingMode(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, 393677, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                this.carMenus.modelBank.carParkingModeChoice.setValue(1);
                break;
            }
            case 1: {
                this.carMenus.modelBank.carParkingModeChoice.setValue(0);
                break;
            }
            default:
        }
    }

    public void updateRVCInfo(RVCInfo rVCInfo, int n) {
        this.carMenus.lcDSIParking.log(1000000, 393678, (Object)rVCInfo);
        if (n != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        this.trailerHitched = rVCInfo.isTrailerHitched();
        this.trunkOpen = rVCInfo.isTrunkOpen();
        this.speedToHigh = rVCInfo.isSpeedToHigh();
    }

    public void updateActiveOpsRvcMode(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, 393682, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIParking.log(1000000, 393301);
            return;
        }
        if (this.inSettings) {
            this.carMenus.lcDSIParking.log(1000000, 393683);
            return;
        }
        this.popupRequested = true;
        if (n == 1 || n == 2 || n == 3) {
            this.carMenus.logChannel.log(10000000, 393684);
            ((HMIServicePopin)((Object)this.carMenus.hmiService)).removeAllPopins(0);
        }
        if (this.hmiReadySent) {
            switch (n) {
                case 1: {
                    this.popupAction(60012, 1);
                    this.startupManagerStateParkingActive = false;
                    this.setStartupManagerStateInactive();
                    break;
                }
                case 2: {
                    this.popupAction(60014, 1);
                    Framework.getStartupManager().setRVCActive(true);
                    this.startupManagerStateParkingActive = true;
                    break;
                }
                case 3: {
                    this.popupAction(60013, 1);
                    Framework.getStartupManager().setRVCActive(true);
                    this.startupManagerStateParkingActive = true;
                    break;
                }
                default: {
                    this.carMenus.lcDSIParking.log(10000000, 393685);
                    this.startupManagerStateParkingActive = false;
                    this.setStartupManagerStateInactive();
                    break;
                }
            }
        } else {
            this.sendHMIReady();
            this.hmiReadySent = true;
            switch (n) {
                case 1: {
                    this.popupAction(60012, 1);
                    this.startupManagerStateParkingActive = false;
                    this.setStartupManagerStateInactive();
                    break;
                }
                case 2: {
                    Framework.getStartupManager().setRVCActive(true);
                    this.startupManagerStateParkingActive = true;
                    break;
                }
                case 3: {
                    Framework.getStartupManager().setRVCActive(true);
                    this.startupManagerStateParkingActive = true;
                    break;
                }
                case 0: {
                    this.carMenus.lcDSIParking.log(10000000, "ParkingProcessor.updateActiveOpsRvcMode(): calling StartupManager().setRVCActive( false )");
                    this.startupManagerStateParkingActive = false;
                    this.setStartupManagerStateInactive();
                    break;
                }
                default: {
                    this.carMenus.lcDSIParking.log(10000000, 393685);
                    this.startupManagerStateParkingActive = false;
                    this.setStartupManagerStateInactive();
                }
            }
            this.doAcknowledgePopup(n);
            if (n == 1 || n == 2 || n == 3) {
                this.carMenus.logChannel.log(10000000, 393686);
                this.powerManager.setExtendedPowerState(100);
                this.powerStateParkingActive = true;
            }
        }
    }

    private void sendHMIReady() {
        try {
            this.carMenus.lcDSIParking.log(1000000, 393687);
            this.carMenus.dsiCarParkingSystem.setHMIStateIsReady(true);
            this.carMenus.lcDSIParking.log(1000000, 393688);
            this.powerManager.setHMIReady();
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393689, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393689, (Throwable)dSINonFatalException);
        }
    }

    public void requestPopup(int n) {
    }

    public void cancelPopup(int n) {
        if (!this.popupRequested) {
            this.carMenus.lcDSIParking.log(1000000, 393690, (long)n);
            return;
        }
        this.carMenus.lcDSIParking.log(1000000, 393691, (long)n);
        this.inSettings = false;
        if (this.parkingPopupActive) {
            this.carMenus.lcDSIParking.log(1000000, 393692);
            this.carMenus.logChannel.log(10000000, 393693);
            if (!this.sideviewPopupActive) {
                this.carMenus.modelBank.displayContextChoice.setValue(0);
            }
            this.popupAction(60013, 2);
            this.popupRequestedAtHMIService = false;
            this.carMenus.hmiService.removePopup(this.parkingPopupId);
            this.parkingPopupActive = false;
            this.parkingPopupId = 0;
        } else if (this.popupRequestedAtHMIService) {
            this.carMenus.lcDSIParking.log(1000000, 393692);
            this.carMenus.logChannel.log(100000, 393694);
            if (!this.sideviewPopupActive) {
                this.carMenus.modelBank.displayContextChoice.setValue(0);
            }
            this.popupAction(60013, 2);
            this.popupRequestedAtHMIService = false;
            this.carMenus.hmiService.removePopup(this.parkingPopupId);
            this.parkingPopupActive = false;
            this.parkingPopupId = 0;
        } else {
            this.carMenus.lcDSIParking.log(100000, 393695);
        }
    }

    public void acknowledgePopup(int n) {
        this.carMenus.lcDSIParking.log(1000000, 393696, (long)n);
        if (!this.hmiReadySent) {
            this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor.acknowledgePopup: ignored, because still in early RV mode!");
            return;
        }
        this.doAcknowledgePopup(n);
        if (n == 1 || n == 2 || n == 3) {
            this.carMenus.logChannel.log(10000000, 393697);
            this.powerManager.setExtendedPowerState(100);
            this.powerStateParkingActive = true;
        }
    }

    private void doAcknowledgePopup(int n) {
        switch (n) {
            case 1: {
                if (!this.carMenus.basicSystem) {
                    this.carMenus.modelBank.displayContextChoice.setValue(11);
                } else {
                    this.carMenus.lcDSIParking.log(10000000, "ParkingProcessor.acknowledgePopup(): OPS (Basic) -> CONTEXT_REARVIEW_CAMERA suppressed!");
                }
                if (this.parkingPopupActive) {
                    this.carMenus.lcDSIParking.log(10000000, 393698);
                    this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.setValue(0);
                    break;
                }
                this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.setValue(0);
                if (this.parkingSystemType == 3) {
                    this.carMenus.lcDSIParking.log(10000000, 393699);
                    this.carMenus.hmiService.showPopup(60012);
                    this.popupRequestedAtHMIService = true;
                    this.parkingPopupId = 60012;
                } else {
                    this.carMenus.lcDSIParking.log(10000000, 393700);
                    this.carMenus.hmiService.showPopup(60013);
                    this.popupRequestedAtHMIService = true;
                    this.parkingPopupId = 60013;
                }
                this.parkingPopupActive = true;
                break;
            }
            case 3: {
                this.carMenus.modelBank.displayContextChoice.setValue(11);
                if (this.parkingPopupActive) {
                    this.carMenus.lcDSIParking.log(10000000, 393701);
                    this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.setValue(1);
                    break;
                }
                this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.setValue(1);
                this.carMenus.lcDSIParking.log(10000000, 393702);
                this.carMenus.hmiService.showPopup(60013);
                this.popupRequestedAtHMIService = true;
                this.parkingPopupId = 60013;
                this.parkingPopupActive = true;
                break;
            }
            case 2: {
                this.carMenus.modelBank.displayContextChoice.setValue(11);
                if (this.parkingPopupActive) {
                    this.carMenus.lcDSIParking.log(10000000, 393701);
                    this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.setValue(1);
                    break;
                }
                this.carMenus.modelBank.carOpsRvcScreenSelectorChoice.setValue(1);
                if (this.parkingSystemType == 1) {
                    this.carMenus.lcDSIParking.log(10000000, 393703);
                    this.carMenus.hmiService.showPopup(60016);
                    this.popupRequestedAtHMIService = true;
                    this.parkingPopupId = 60016;
                } else if (this.parkingSystemType == 2) {
                    this.carMenus.lcDSIParking.log(10000000, 393704);
                    this.carMenus.hmiService.showPopup(60014);
                    this.popupRequestedAtHMIService = true;
                    this.parkingPopupId = 60014;
                } else if (this.parkingSystemType == 3) {
                    this.carMenus.lcDSIParking.log(100000, 393705);
                    this.carMenus.hmiService.showPopup(60013);
                    this.popupRequestedAtHMIService = true;
                    this.parkingPopupId = 60013;
                } else if (this.parkingSystemType == 4) {
                    this.carMenus.lcDSIParking.log(10000000, 393706);
                    this.carMenus.hmiService.showPopup(60013);
                    this.popupRequestedAtHMIService = true;
                    this.parkingPopupId = 60013;
                } else {
                    this.carMenus.lcDSIParking.log(10000000, 393707);
                    this.carMenus.hmiService.showPopup(60016);
                    this.popupRequestedAtHMIService = true;
                    this.parkingPopupId = 60016;
                }
                this.parkingPopupActive = true;
                break;
            }
            default: {
                this.carMenus.lcDSIParking.log(10000000, 393708);
            }
        }
    }

    private void doAcknowledgeSideviewPopup(int n) {
        switch (n) {
            case 1: {
                this.carMenus.modelBank.displayContextChoice.setValue(11);
                if (this.sideviewPopupActive) {
                    this.carMenus.lcDSIParking.log(10000000, "ParkingProcessor.doAcknowledgeSideviewPopup(): already active --> ignored");
                    break;
                }
                this.carMenus.lcDSIParking.log(10000000, "ParkingProcessor.doAcknowledgeSideviewPopup(): SVCPOPUP_SVC_ACTIVE --> showing HMIPopUps.POPUP_TEMPSIDEVIEW_ID");
                this.carMenus.hmiService.showPopup(60017);
                this.sideviewPopupRequestedAtHMIService = true;
                this.sideviewPopupId = 60017;
                this.sideviewPopupActive = true;
                break;
            }
            default: {
                this.carMenus.lcDSIParking.log(10000000, "ParkingProcessor.doAcknowledgeSideviewPopup(): invalid ID ignored");
            }
        }
    }

    private void showOPSinRVCImage(boolean bl) {
        this.carMenus.modelBank.carOPSTempShowOPSChoice.setValue(bl ? 1 : 0);
    }

    void updateMenuEntryStates() {
        this.carMenus.logChannel.log(1000000, 393709);
        this.updateParkingSystemMenuEntryStates();
    }

    public void updateActiveSvcMode(int n, int n2) {
        this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor.updateActiveSvcMode: activeSvcMode = %1", (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIParking.log(1000000, "invalid");
            return;
        }
        if (n == 1) {
            this.carMenus.logChannel.log(10000000, "updateActiveSvcMode(): removeAllPopins");
            ((HMIServicePopin)((Object)this.carMenus.hmiService)).removeAllPopins(0);
        }
        if (this.hmiReadySent) {
            switch (n) {
                case 1: {
                    this.sideviewPopupAction(60017, 1);
                    this.startupManagerStateSideviewActive = false;
                    this.setStartupManagerStateInactive();
                    break;
                }
                default: {
                    this.carMenus.lcDSIParking.log(10000000, "ParkingProcessor.updateActiveSvcMode(): ignored");
                    this.startupManagerStateSideviewActive = false;
                    this.setStartupManagerStateInactive();
                    break;
                }
            }
        } else {
            this.sendHMIReady();
            this.hmiReadySent = true;
            switch (n) {
                case 1: {
                    this.sideviewPopupAction(60017, 1);
                    Framework.getStartupManager().setRVCActive(true);
                    this.startupManagerStateSideviewActive = true;
                    break;
                }
                case 0: {
                    this.carMenus.lcDSIParking.log(10000000, "ParkingProcessor.updateActiveSvcMode(): calling StartupManager().setRVCActive( false )");
                    this.startupManagerStateSideviewActive = false;
                    this.setStartupManagerStateInactive();
                    break;
                }
                default: {
                    this.carMenus.lcDSIParking.log(10000000, "ParkingProcessor.updateActiveSvcMode(): ignored");
                    this.startupManagerStateSideviewActive = false;
                    this.setStartupManagerStateInactive();
                }
            }
            this.doAcknowledgeSideviewPopup(n);
            if (n == 1) {
                this.carMenus.logChannel.log(10000000, "ParkingProcessor.updateActiveSvcMode(): set EXTENDED_POWERSTATE_REARVIEW_ACTIVE");
                this.powerManager.setExtendedPowerState(100);
                this.powerStateSideviewActive = true;
            }
        }
    }

    public void cancelPopupSvc(int n) {
        this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor.cancelPopupSvc: popupSvc = %1", (long)n);
        this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor.cancelPopupSvc: popupSvc = %1", (long)n);
        if (this.sideviewPopupActive) {
            this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor.cancelPopupSvc(): removing sideview popup");
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.cancelPopupSvc(): sideviewPopupActive --> removing sideview popup");
            if (!this.parkingPopupActive) {
                this.carMenus.modelBank.displayContextChoice.setValue(0);
            }
            this.sideviewPopupAction(60017, 2);
            this.sideviewPopupRequestedAtHMIService = false;
            this.carMenus.hmiService.removePopup(this.sideviewPopupId);
            this.sideviewPopupActive = false;
            this.sideviewPopupId = 0;
        } else if (this.sideviewPopupRequestedAtHMIService) {
            this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor.cancelPopup(): removing sideview popup");
            this.carMenus.logChannel.log(100000, "WRN: ParkingProcessor.cancelPopup(): ! sideviewPopupActive, but sideviewPopupRequestedAtHMIService --> removing sideview popup");
            if (!this.parkingPopupActive) {
                this.carMenus.modelBank.displayContextChoice.setValue(0);
            }
            this.sideviewPopupAction(60017, 2);
            this.sideviewPopupRequestedAtHMIService = false;
            this.carMenus.hmiService.removePopup(this.sideviewPopupId);
            this.sideviewPopupActive = false;
            this.sideviewPopupId = 0;
        } else {
            this.carMenus.lcDSIParking.log(100000, "WRN: ParkingProcessor.cancelPopup(): sideview popup not active --> ignored");
        }
    }

    public void acknowledgePopupSvc(int n) {
        this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor.acknowledgePopupSvc: popupSvc = %1", (long)n);
        if (!this.hmiReadySent) {
            this.carMenus.lcDSIParking.log(1000000, "ParkingProcessor.acknowledgePopupSvc: ignored, because still in early SV mode!");
            return;
        }
        this.doAcknowledgeSideviewPopup(n);
        if (n == 1) {
            this.carMenus.logChannel.log(10000000, "ParkingProcessor.acknowledgePopup(): set EXTENDED_POWERSTATE_REARVIEW_ACTIVE");
            this.powerManager.setExtendedPowerState(100);
            this.powerStateSideviewActive = true;
        }
    }

    public void updateSvcRvcActivateSequence(int n, int n2) {
    }
}

