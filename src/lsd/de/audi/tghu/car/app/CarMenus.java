/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.statemachine.ap.CarActionProxy;
import de.audi.atip.sysapp.ClampStateListener;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.browser.BrowserHandler;
import de.audi.tghu.car.app.Activator;
import de.audi.tghu.car.app.CarModelBank;
import de.audi.tghu.car.app.CarStorage;
import de.audi.tghu.car.app.ClimateProcessor;
import de.audi.tghu.car.app.CombiProcessor;
import de.audi.tghu.car.app.ComfortProcessor;
import de.audi.tghu.car.app.DriverAssistanceProcessor;
import de.audi.tghu.car.app.LightProcessor;
import de.audi.tghu.car.app.ParkingProcessor;
import de.audi.tghu.car.app.ServiceProcessor;
import de.audi.tghu.car.app.SuspensionControlProcessor;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.carclimate.DSICarClimate;
import org.dsi.ifc.carcomfort.DSICarComfort;
import org.dsi.ifc.cardriverassistance.DSICarDriverAssistance;
import org.dsi.ifc.carkombi.DSICarKombi;
import org.dsi.ifc.carlight.DSICarLight;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystem;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControl;

public class CarMenus
implements HMIApplication,
MessageListener,
PowerEventListener,
CarActionProxy,
SpeedThresholdListener,
ClampStateListener,
I18NTarget {
    private static final boolean DO_CAR_TYPE_TESTS = false;
    LogChannel logChannel;
    LogChannel lcDSIBrowser;
    LogChannel lcDSIClimate;
    LogChannel lcDSICombi;
    LogChannel lcDSIComfort;
    LogChannel lcDSIFAS;
    LogChannel lcDSILight;
    LogChannel lcDSIParking;
    LogChannel lcDSIParkingValues;
    LogChannel lcDSIServices;
    LogChannel lcDSISuspension;
    HMIService hmiService;
    SysApp sysApp;
    CarModelBank modelBank;
    DSICarClimate dsiCarClimate;
    ClimateProcessor climateProcessor;
    DSICarComfort dsiCarComfort;
    ComfortProcessor comfortProcessor;
    DSICarParkingSystem dsiCarParkingSystem;
    ParkingProcessor parkingProcessor;
    DSICarSuspensionControl dsiCarSuspensionControl;
    SuspensionControlProcessor suspensionControlProcessor;
    DSICarLight dsiCarLight;
    LightProcessor lightProcessor;
    DSICarService dsiCarService;
    ServiceProcessor serviceProcessor;
    DSIAudioManagement dsiAudioManagement;
    DSICarKombi dsiCarKombi;
    CombiProcessor combiProcessor;
    DSICarDriverAssistance dsiCarDriverAssistance;
    DriverAssistanceProcessor driverAssistanceProcessor;
    BrowserHandler browserHandler;
    CarStorage carStorage;
    boolean fctFlag15;
    boolean fctFlagV;
    int carViewOptionACC;
    int carViewOptionIntLight;
    int carViewOptionParking;
    int carViewOptionAWV;
    int carViewOptionLaneDeparture;
    int carViewOptionLaneChange;
    int carViewOptionExtLight;
    int carViewOptionBattery;
    int carViewOptionWindow;
    int carViewOptionAirCond;
    int carViewOptionInstrCluster;
    int carViewOptionRDK;
    int carViewOptionWiper;
    int carViewOptionSIA;
    int carViewOptionCentralLock;
    int carViewOptionCompass;
    int carViewOptionCharisma;
    int carViewOptionOilLevel;
    int carViewOptionVIN;
    int carViewOptionClock;
    int carViewOptionAirSusp;
    int carViewOptionSeat;
    int carViewOptionHeadUpDisplay;
    int carViewOptionCentralUnitMaster;
    int carViewOptionHybrid;
    int carViewOptionBoardBook;
    int carViewOptionMKE;
    int carCodingOptionSteeringWheelDerivat;
    int carCodingOptionConfigurationLine;
    int carCodingOptionVehicleModelLine;
    int carCodingOptionVehicleDerivat;
    boolean accFunctionFlagEngineRunning = false;
    boolean aboveVelocityThreshhold;
    int lastPowerEvent;
    boolean basicSystem;
    private static final int STATE_AVAILABLE = 1;
    private static final int STATE_TEMP_NOT_AVAILABLE = 2;
    private static final int STATE_NOT_AVAILABLE = 3;
    private static boolean motorRunning;
    private static boolean vehicleRunning;
    public ButtonModelApp carRCACButton = new ButtonModel(5);
    private static final int IGN_BIT = 1;
    private static final int SPEED_BIT = 2;
    private static final int STAND_BIT = 3;
    private static final int IGN_MASK = 2;
    private static final int SPEED_MASK = 4;
    private static final int STAND_MASK = 8;
    private static final int VISIBILITY_MASK = 1;
    private static boolean clamp15On;
    private static boolean speedBelowThreshold;

    public CarMenus(LogChannel logChannel, HMIService hMIService, Activator activator) {
        this.logChannel = logChannel;
        this.logChannel.log(1000000, 393448);
        this.hmiService = hMIService;
        if (SysConst.getSysConst(28) == 2) {
            this.basicSystem = true;
        }
        activator.logTimestamp("Before new CarModelBank");
        this.modelBank = new CarModelBank();
        activator.logTimestamp("After new CarModelBank");
        this.getEOLFlags();
        this.readCarViewOptions();
        this.evaluateCarViewOptions();
        this.readCarCodingOptions();
        this.evaluateCarCodingOptions();
        activator.logTimestamp("After reading EOL flags");
        this.parkingProcessor = new ParkingProcessor(this);
        activator.logTimestamp("After new ParkingProcessor");
        this.serviceProcessor = new ServiceProcessor(this);
        this.logChannel.log(1000000, 393449);
    }

    void startRest() {
        this.carStorage = new CarStorage(this);
        this.accFunctionFlagEngineRunning = CarStorage.loadLastACCEngineRunningMode();
        this.climateProcessor = new ClimateProcessor(this);
        this.comfortProcessor = new ComfortProcessor(this);
        this.suspensionControlProcessor = new SuspensionControlProcessor(this);
        this.lightProcessor = new LightProcessor(this);
        this.combiProcessor = new CombiProcessor(this);
        this.driverAssistanceProcessor = new DriverAssistanceProcessor(this);
        this.sysApp = Framework.getSysApp();
        this.sysApp.registerCallback(this, 1);
        this.sysApp.registerClampStateListener(this);
    }

    private void getEOLFlags() {
        this.fctFlag15 = SysConst.getSysConst(8) == 0 ? false : true;
        this.fctFlagV = SysConst.getSysConst(9) == 0 ? false : true;
    }

    private void readCarViewOptions() {
        int[] nArray = new int[]{3, 0, 0, 0, 0, 0, 20, 0};
        int[] nArray2 = new int[]{3, 0, 0, 0, 0, 0, 17, 18};
        byte[] byArray2 = new byte[]{23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23};
        byte[] byArray;
        byte[] byArray3 = byArray = new byte[]{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        try {
            byte[] byArray4 = Framework.getStorageManager().getByteArray(nArray2, byArray3);
            this.carViewOptionACC = byArray4[0];
            this.carViewOptionIntLight = byArray4[1];
            this.carViewOptionParking = byArray4[2];
            this.carViewOptionAWV = byArray4[3];
            this.carViewOptionLaneDeparture = byArray4[4];
            this.carViewOptionLaneChange = byArray4[5];
            this.carViewOptionExtLight = byArray4[6];
            this.carViewOptionBattery = byArray4[7];
            this.carViewOptionWindow = byArray4[8];
            this.carViewOptionAirCond = byArray4[9];
            this.carViewOptionInstrCluster = byArray4[10];
            this.carViewOptionRDK = byArray4[11];
            this.carViewOptionWiper = byArray4[12];
            this.carViewOptionSIA = byArray4[13];
            this.carViewOptionSeat = byArray4[14];
            this.carViewOptionCentralLock = byArray4[15];
            this.carViewOptionCompass = byArray4[16];
            this.carViewOptionCharisma = byArray4[17];
            this.carViewOptionOilLevel = byArray4[18];
            this.carViewOptionVIN = byArray4[19];
            this.carViewOptionClock = byArray4[20];
            this.carViewOptionAirSusp = byArray4[21];
            this.carViewOptionHeadUpDisplay = byArray4[22];
            this.carViewOptionCentralUnitMaster = byArray4[23];
            this.carViewOptionHybrid = byArray4[24];
            this.carViewOptionBoardBook = byArray4[25];
            this.carViewOptionMKE = byArray4[26];
            this.logChannel.log(1000000, 393450, (Object)Integer.toBinaryString(this.carViewOptionACC & 0x1F));
            this.logChannel.log(1000000, 393451, (Object)Integer.toBinaryString(this.carViewOptionIntLight & 0x1F));
            this.logChannel.log(1000000, 393452, (Object)Integer.toBinaryString(this.carViewOptionParking & 0x1F));
            this.logChannel.log(1000000, 393453, (Object)Integer.toBinaryString(this.carViewOptionAWV & 0x1F));
            this.logChannel.log(1000000, 393454, (Object)Integer.toBinaryString(this.carViewOptionLaneDeparture & 0x1F));
            this.logChannel.log(1000000, 393455, (Object)Integer.toBinaryString(this.carViewOptionLaneChange & 0x1F));
            this.logChannel.log(1000000, 393456, (Object)Integer.toBinaryString(this.carViewOptionExtLight & 0x1F));
            this.logChannel.log(1000000, 393457, (Object)Integer.toBinaryString(this.carViewOptionBattery & 0x1F));
            this.logChannel.log(1000000, 393458, (Object)Integer.toBinaryString(this.carViewOptionWindow & 0x1F));
            this.logChannel.log(1000000, 393459, (Object)Integer.toBinaryString(this.carViewOptionAirCond & 0x1F));
            this.logChannel.log(1000000, 393460, (Object)Integer.toBinaryString(this.carViewOptionInstrCluster & 0x1F));
            this.logChannel.log(1000000, 393461, (Object)Integer.toBinaryString(this.carViewOptionRDK & 0x1F));
            this.logChannel.log(1000000, 393462, (Object)Integer.toBinaryString(this.carViewOptionWiper & 0x1F));
            this.logChannel.log(1000000, 393463, (Object)Integer.toBinaryString(this.carViewOptionSIA & 0x1F));
            this.logChannel.log(1000000, 393464, (Object)Integer.toBinaryString(this.carViewOptionSeat & 0x1F));
            this.logChannel.log(1000000, 393465, (Object)Integer.toBinaryString(this.carViewOptionCentralLock & 0x1F));
            this.logChannel.log(1000000, 393466, (Object)Integer.toBinaryString(this.carViewOptionCompass & 0x1F));
            this.logChannel.log(1000000, 393467, (Object)Integer.toBinaryString(this.carViewOptionCharisma & 0x1F));
            this.logChannel.log(1000000, 393468, (Object)Integer.toBinaryString(this.carViewOptionOilLevel & 0x1F));
            this.logChannel.log(1000000, 393469, (Object)Integer.toBinaryString(this.carViewOptionVIN & 0x1F));
            this.logChannel.log(1000000, 393470, (Object)Integer.toBinaryString(this.carViewOptionClock & 0x1F));
            this.logChannel.log(1000000, 393471, (Object)Integer.toBinaryString(this.carViewOptionAirSusp & 0x1F));
            this.logChannel.log(1000000, 393472, (Object)Integer.toBinaryString(this.carViewOptionHeadUpDisplay & 0x1F));
            this.logChannel.log(1000000, 393473, (Object)Integer.toBinaryString(this.carViewOptionCentralUnitMaster & 0x1F));
            this.logChannel.log(1000000, 393474, (Object)Integer.toBinaryString(this.carViewOptionHybrid & 0x1F));
            this.logChannel.log(1000000, 393475, (Object)Integer.toBinaryString(this.carViewOptionBoardBook & 0x1F));
            this.logChannel.log(1000000, "CarMenus.readCarViewOptions(): carViewOptionMKE               = %1", (Object)Integer.toBinaryString(this.carViewOptionMKE & 0x1F));
        }
        catch (Exception exception) {
            exception.printStackTrace();
            Framework.getLogChannel("App.CarMenus.DSI").log(1000, "CarMenus.readCarViewOptions: Exception in getByteArray: %1", (Throwable)exception);
            Framework.getLogChannel("Fw.Storage.Provider").log(1000, "CarMenus.readCarViewOptions: Exception in getByteArray: %1", (Throwable)exception);
            Framework.getLogChannel("Fw.Storage.Access").log(1000, "CarMenus.readCarViewOptions: Exception in getByteArray: %1", (Throwable)exception);
        }
    }

    void enableCarViewOptions() {
        this.carViewOptionACC = 31;
        this.carViewOptionIntLight = 31;
        this.carViewOptionParking = 31;
        this.carViewOptionAWV = 31;
        this.carViewOptionLaneDeparture = 31;
        this.carViewOptionLaneChange = 31;
        this.carViewOptionExtLight = 31;
        this.carViewOptionBattery = 31;
        this.carViewOptionWindow = 31;
        this.carViewOptionAirCond = 31;
        this.carViewOptionInstrCluster = 31;
        this.carViewOptionRDK = 31;
        this.carViewOptionWiper = 31;
        this.carViewOptionSIA = 31;
        this.carViewOptionCentralLock = 31;
        this.carViewOptionCompass = 31;
        this.carViewOptionCharisma = 31;
        this.carViewOptionOilLevel = 31;
        this.carViewOptionVIN = 31;
        this.carViewOptionClock = 31;
        this.carViewOptionAirSusp = 31;
        this.carViewOptionSeat = 31;
        this.carViewOptionHeadUpDisplay = 31;
        this.carViewOptionCentralUnitMaster = 31;
        this.carViewOptionHybrid = 31;
        this.carViewOptionBoardBook = 31;
        this.carViewOptionMKE = 31;
    }

    void evaluateCarViewOptions() {
        int n = SysConst.getSysConst(1);
        if (n == 1) {
            this.modelBank.carAirSpringChoice.setValue(this.carViewOptionAirSusp == 0 ? 0 : 1);
        } else {
            this.modelBank.carAirSpringChoice.setValue(0);
        }
        this.modelBank.carSystemMainEntryAvailableAccChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableAmbLightsChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableApsChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableAudiDriveSelectChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableAudiLaneAssistChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableAudiActiveLaneAssistChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableAudiPreviewChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableAudiSideAssistChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableBatterieChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableCombiChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableExtLightChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableLockChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableOilChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailablePauseChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableProtectChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableRDKChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableSeatChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableSiaChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableWindowChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableWiperChoice.setStatus(0);
        this.modelBank.carSystemMainEntryAvailableAccChoice.setValue((this.carViewOptionACC & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableAmbLightsChoice.setValue((this.carViewOptionIntLight & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableApsChoice.setValue((this.carViewOptionParking & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableAudiDriveSelectChoice.setValue((this.carViewOptionCharisma & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableAudiLaneAssistChoice.setValue((this.carViewOptionLaneDeparture & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableAudiActiveLaneAssistChoice.setValue((this.carViewOptionLaneDeparture & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableAudiPreviewChoice.setValue((this.carViewOptionAWV & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableAudiSideAssistChoice.setValue((this.carViewOptionLaneChange & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableBatterieChoice.setValue((this.carViewOptionBattery & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableCombiChoice.setValue((this.carViewOptionInstrCluster & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableExtLightChoice.setValue((this.carViewOptionExtLight & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableLockChoice.setValue((this.carViewOptionCentralLock & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableOilChoice.setValue((this.carViewOptionOilLevel & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailablePauseChoice.setValue((this.carViewOptionMKE & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableProtectChoice.setValue((this.carViewOptionVIN & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableRDKChoice.setValue((this.carViewOptionRDK & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableSeatChoice.setValue((this.carViewOptionSeat & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableSiaChoice.setValue((this.carViewOptionSIA & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableWindowChoice.setValue((this.carViewOptionWindow & 1) == 0 ? 0 : 1);
        this.modelBank.carSystemMainEntryAvailableWiperChoice.setValue((this.carViewOptionWiper & 1) == 0 ? 0 : 1);
        this.modelBank.carAirConditionSKAvailableChoice.setValue((this.carViewOptionAirCond & 1) == 0 ? 0 : 1);
        this.modelBank.carSkManualAvailableChoice.setValue((this.carViewOptionBoardBook & 1) == 0 ? 0 : 1);
        this.modelBank.carSkManualAvailableChoice.setStatus((this.carViewOptionBoardBook & 1) == 0 ? 0 : 0);
    }

    private void readCarCodingOptions() {
        this.carCodingOptionSteeringWheelDerivat = SysConst.getSysConst(54);
        this.carCodingOptionConfigurationLine = SysConst.getSysConst(49);
        this.carCodingOptionVehicleModelLine = SysConst.getSysConst(30);
        this.carCodingOptionVehicleDerivat = SysConst.getSysConst(27);
    }

    void setDefaultCarCodingOptions() {
        this.carCodingOptionSteeringWheelDerivat = 0;
        this.carCodingOptionConfigurationLine = 3;
        this.carCodingOptionVehicleModelLine = 0;
        this.carCodingOptionVehicleDerivat = 0;
    }

    void evaluateCarCodingOptions() {
        switch (this.carCodingOptionVehicleModelLine) {
            case 0: {
                break;
            }
            case 1: {
                break;
            }
            case 2: {
                break;
            }
            default:
        }
    }

    static void setSimulationMode(boolean bl) {
        ClimateProcessor.SIMULATION = bl;
        CombiProcessor.SIMULATION = bl;
        ComfortProcessor.SIMULATION = bl;
        DriverAssistanceProcessor.SIMULATION = bl;
        LightProcessor.SIMULATION = bl;
        ParkingProcessor.SIMULATION = bl;
        ServiceProcessor.SIMULATION = bl;
        SuspensionControlProcessor.SIMULATION = bl;
    }

    void cleanup() {
        this.logChannel.log(1000000, 393476);
        this.logChannel.log(1000000, 393477);
    }

    public static void setMenuAvailableState(ChoiceModelApp choiceModelApp, int[] nArray, int[] nArray2, int n) {
        int n2 = 0;
        int n3 = 0;
        if ((n & 1) == 0) {
            choiceModelApp.setValue(0);
            return;
        }
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i] == nArray2[0]) {
                ++n2;
                continue;
            }
            if (nArray[i] == nArray2[2]) {
                ++n3;
            }
        }
        if (n2 == nArray.length) {
            choiceModelApp.setValue(0);
            choiceModelApp.setStatus(0);
        } else if (n3 > 0) {
            choiceModelApp.setValue(1);
            choiceModelApp.setStatus(1);
        } else {
            choiceModelApp.setValue(1);
            choiceModelApp.setStatus(0);
        }
    }

    public static void setMenuAvailableStateExtended(ChoiceModelApp choiceModelApp, int[] nArray, int[] nArray2, int n) {
        int n2 = 0;
        int n3 = 0;
        int n4 = 0;
        if ((n & 1) == 0) {
            choiceModelApp.setValue(0);
            return;
        }
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i] == nArray2[0]) {
                ++n2;
                continue;
            }
            if (nArray[i] == nArray2[2]) {
                ++n3;
            }
        }
        if (n2 == nArray.length) {
            n4 = 3;
        } else if (n3 > 0) {
            n4 = 1;
        } else {
            n4 = 2;
            if ((n & 2) == 0 && !clamp15On) {
                n4 = 1;
            }
            if ((n & 4) == 0 && !speedBelowThreshold) {
                n4 = 1;
            }
            if ((n & 8) == 8 && vehicleRunning) {
                n4 = 1;
            }
        }
        switch (n4) {
            case 1: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(1);
                break;
            }
            case 2: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(0);
                break;
            }
            case 3: {
                choiceModelApp.setValue(0);
                choiceModelApp.setStatus(0);
                break;
            }
            default:
        }
    }

    public static void setMenuAvailableStateExtendedSK(ChoiceModelApp choiceModelApp, int[] nArray, int[] nArray2, int n) {
        int n2 = 0;
        int n3 = 0;
        int n4 = 0;
        if ((n & 1) == 0) {
            choiceModelApp.setValue(0);
            return;
        }
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i] == nArray2[0]) {
                ++n2;
                continue;
            }
            if (nArray[i] == nArray2[2]) {
                ++n3;
            }
        }
        if (n2 == nArray.length) {
            n4 = 3;
        } else if (n3 > 0) {
            n4 = 1;
            if ((n & 2) == 0 && !clamp15On) {
                n4 = 2;
            }
            if ((n & 4) == 0 && !speedBelowThreshold) {
                n4 = 2;
            }
            if ((n & 8) == 8 && vehicleRunning) {
                n4 = 2;
            }
        } else {
            n4 = 2;
        }
        switch (n4) {
            case 1: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(1);
                break;
            }
            case 2: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(0);
                break;
            }
            case 3: {
                choiceModelApp.setValue(0);
                choiceModelApp.setStatus(0);
                break;
            }
            default:
        }
    }

    public void setACCFunctionFlagEngineRunning(boolean bl) {
        if (bl != this.accFunctionFlagEngineRunning) {
            this.logChannel.log(1000000, 393478, bl);
            CarStorage.storeLastACCEngineRunningMode(bl);
        }
        this.accFunctionFlagEngineRunning = bl;
        this.updateACCMenuEntryState();
    }

    private void updateACCMenuEntryState() {
        if (this.accFunctionFlagEngineRunning) {
            this.modelBank.carACCEngineRunningChoice.setValue(motorRunning ? 1 : 0);
        } else {
            this.modelBank.carACCEngineRunningChoice.setValue(1);
        }
    }

    public void setMotorRunningFlag(boolean bl) {
        motorRunning = bl;
        this.updateACCMenuEntryState();
    }

    public void setVehicleRunningFlag(boolean bl) {
        vehicleRunning = bl;
        this.updateMenuEntryStates();
    }

    public int getId() {
        return 6;
    }

    public HMIModel getModel(int n) {
        return this.modelBank.getModel(n);
    }

    public HMIModel[] getModels() {
        return null;
    }

    public ButtonModelGUI getVirtualButton(int n) {
        if (n == 5) {
            return (ButtonModelGUI)((Object)this.carRCACButton);
        }
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void popupVisible(int n) {
        if (this.climateProcessor != null) {
            this.climateProcessor.popupVisible(n);
        }
        if (this.parkingProcessor != null) {
            this.parkingProcessor.popupVisible(n);
        }
    }

    public void popupHidden(int n) {
        if (this.climateProcessor != null) {
            this.climateProcessor.popupHidden(n);
        }
        if (this.parkingProcessor != null) {
            this.parkingProcessor.popupHidden(n);
        }
    }

    public void popupRemoved(int n) {
        if (this.climateProcessor != null) {
            this.climateProcessor.popupRemoved(n);
        }
        if (this.parkingProcessor != null) {
            this.parkingProcessor.popupRemoved(n);
        }
    }

    public void screenVisible(int n) {
    }

    public void screenHidden(int n) {
        if (this.comfortProcessor != null) {
            this.comfortProcessor.screenHidden(n);
        }
    }

    public void processPowerEvent(int n) {
        this.logChannel.log(1000000, 393479);
        this.lastPowerEvent = n;
        this.logChannel.log(1000000, 393480);
    }

    public void setLanguage(int n) {
        if (this.browserHandler != null) {
            this.browserHandler.setLanguage(I18NTarget.LANGUAGES[n].getCode());
        }
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void processMessage(int n) {
        if (n == 34) {
            this.logChannel.log(1000000, 393481);
            if (this.climateProcessor != null) {
                this.climateProcessor.unitsChanged();
            }
            if (this.combiProcessor != null) {
                this.combiProcessor.unitsChanged();
            }
            if (this.comfortProcessor != null) {
                this.comfortProcessor.unitsChanged();
            }
            if (this.serviceProcessor != null) {
                this.serviceProcessor.unitsChanged();
            }
            if (this.suspensionControlProcessor != null) {
                this.suspensionControlProcessor.unitsChanged();
            }
        } else if (n == 25) {
            this.logChannel.log(1000000, 393482, (Object)this.browserHandler);
            if (this.browserHandler != null) {
                this.browserHandler.deleteHistory();
            }
        } else if (n == 2) {
            this.logChannel.log(1000000, 393483, (Object)this.combiProcessor);
            if (this.combiProcessor != null) {
                this.combiProcessor.languageChanged();
            }
        } else if (n == 47) {
            this.logChannel.log(1000000, "CarMenus.processMessage(LANGUAGE_CHANGED_HMI_ONLY): combiProcessor = %1", (Object)this.combiProcessor);
            if (this.combiProcessor != null) {
                this.combiProcessor.languageChanged();
            }
        } else if (n == 45) {
            this.logChannel.log(1000000, 393484, (Object)this.climateProcessor);
            if (this.climateProcessor != null) {
                this.climateProcessor.mostStateChanged();
            }
        }
    }

    public void setDSICarClimate(DSICarClimate dSICarClimate) {
        this.dsiCarClimate = dSICarClimate;
    }

    public DSICarClimate getDSICarClimate() {
        return this.dsiCarClimate;
    }

    public void setDSICarComfort(DSICarComfort dSICarComfort) {
        this.dsiCarComfort = dSICarComfort;
    }

    public DSICarComfort getDSICarComfort() {
        return this.dsiCarComfort;
    }

    public void setDSICarParking(DSICarParkingSystem dSICarParkingSystem) {
        this.dsiCarParkingSystem = dSICarParkingSystem;
    }

    public DSICarParkingSystem getDSICarParking() {
        return this.dsiCarParkingSystem;
    }

    public void setDSICarSuspensionControl(DSICarSuspensionControl dSICarSuspensionControl) {
        this.dsiCarSuspensionControl = dSICarSuspensionControl;
    }

    public DSICarSuspensionControl getDSICarSuspensionControl() {
        return this.dsiCarSuspensionControl;
    }

    public void setDSICarLight(DSICarLight dSICarLight) {
        this.dsiCarLight = dSICarLight;
    }

    public DSICarLight getDSICarLight() {
        return this.dsiCarLight;
    }

    public void setDSICarService(DSICarService dSICarService) {
        this.dsiCarService = dSICarService;
    }

    public DSICarService getDSICarService() {
        return this.dsiCarService;
    }

    public void setDSIAudioManagement(DSIAudioManagement dSIAudioManagement) {
        this.dsiAudioManagement = dSIAudioManagement;
    }

    public DSIAudioManagement getDSIAudioManagement() {
        return this.dsiAudioManagement;
    }

    public void setDSICarKombi(DSICarKombi dSICarKombi) {
        this.dsiCarKombi = dSICarKombi;
    }

    public DSICarKombi getDSICarKombi() {
        return this.dsiCarKombi;
    }

    public void setDSICarDriverAssistance(DSICarDriverAssistance dSICarDriverAssistance) {
        this.dsiCarDriverAssistance = dSICarDriverAssistance;
    }

    public DSICarDriverAssistance getDSICarDriverAssistance() {
        return this.dsiCarDriverAssistance;
    }

    public void setBrowserHandler(BrowserHandler browserHandler) {
        this.browserHandler = browserHandler;
    }

    public BrowserHandler getBrowserHandler() {
        return this.browserHandler;
    }

    public void browserScreenEntered() {
        this.logChannel.log(1000000, 393485);
        if (this.browserHandler != null) {
            this.logChannel.log(1000000, 393486, (Object)this.browserHandler);
            this.browserHandler.startBrowser();
        }
        this.logChannel.log(1000000, 393487);
    }

    public void browserScreenEnteredByHistory() {
        this.logChannel.log(1000000, "CarMenus.browserScreenEnteredByHistory() - entry: starting browser");
        if (this.browserHandler != null) {
            this.logChannel.log(1000000, "CarMenus.browserScreenEnteredByHistory(): browserHandler = %1", (Object)this.browserHandler);
            this.browserHandler.browserScreenEnteredByHistory();
        }
        this.logChannel.log(1000000, "CarMenus.browserScreenEnteredByHistory() - exit");
    }

    public void browserScreenExited() {
        this.logChannel.log(1000000, 393488);
        if (this.browserHandler != null) {
            this.browserHandler.stopBrowser();
        }
        this.logChannel.log(1000000, 393489);
    }

    public void setAccessControlModel(int n) {
        switch (n) {
            case 1: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionACC & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionACC & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionACC & 8) >> 3);
                break;
            }
            case 3: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionParking & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionParking & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionParking & 8) >> 3);
                break;
            }
            case 8: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionBattery & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionBattery & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionBattery & 8) >> 3);
                break;
            }
            case 2: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionIntLight & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionIntLight & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionIntLight & 8) >> 3);
                break;
            }
            case 18: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionCharisma & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionCharisma & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionCharisma & 8) >> 3);
                break;
            }
            case 7: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionExtLight & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionExtLight & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionExtLight & 8) >> 3);
                break;
            }
            case 11: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionInstrCluster & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionInstrCluster & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionInstrCluster & 8) >> 3);
                break;
            }
            case 5: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionLaneDeparture & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionLaneDeparture & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionLaneDeparture & 8) >> 3);
                break;
            }
            case 17: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionCentralLock & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionCentralLock & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionCentralLock & 8) >> 3);
                break;
            }
            case 12: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionOilLevel & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionOilLevel & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionOilLevel & 8) >> 3);
                break;
            }
            case 4: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionAWV & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionAWV & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionAWV & 8) >> 3);
                break;
            }
            case 13: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionRDK & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionRDK & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionRDK & 8) >> 3);
                break;
            }
            case 16: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionSeat & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionSeat & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionSeat & 8) >> 3);
                break;
            }
            case 15: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionSIA & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionSIA & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionSIA & 8) >> 3);
                break;
            }
            case 6: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionLaneChange & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionLaneChange & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionLaneChange & 8) >> 3);
                break;
            }
            case 9: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionVIN & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionVIN & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionVIN & 8) >> 3);
                break;
            }
            case 10: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionWindow & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionWindow & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionWindow & 8) >> 3);
                break;
            }
            case 14: {
                this.modelBank.carSystemAccessIGNChoice.setValue((this.carViewOptionWiper & 2) >> 1);
                this.modelBank.carSystemAccessSpeedChoice.setValue((this.carViewOptionWiper & 4) >> 2);
                this.modelBank.carSystemAccessStandChoice.setValue((this.carViewOptionWiper & 8) >> 3);
                break;
            }
            default:
        }
        this.logChannel.log(1000000, 393490, (long)n);
        this.logChannel.log(1000000, 393491, (long)this.modelBank.carSystemAccessIGNChoice.getValue(), (long)this.modelBank.carSystemAccessSpeedChoice.getValue(), (long)this.modelBank.carSystemAccessStandChoice.getValue());
    }

    public void seatMovementScreenExited() {
        if (this.comfortProcessor != null) {
            this.comfortProcessor.stopSeatMovement();
        }
    }

    public void parkingSettingsReturned(int n) {
        this.parkingProcessor.parkingSettingsReturned();
    }

    public void climateTimerScreenEntered() {
        if (this.climateProcessor != null) {
            this.climateProcessor.initClimateTimer();
        }
    }

    public void updateClampSState(boolean bl) {
    }

    public void updateClamp15State(boolean bl) {
        clamp15On = bl;
        if (this.fctFlag15) {
            if (bl) {
                this.modelBank.carSystemAccessIGNChoice.setValue(1);
            } else {
                this.modelBank.carSystemAccessIGNChoice.setValue(0);
            }
        }
        this.updateMenuEntryStates();
    }

    public void updateClampXState(boolean bl) {
    }

    private void updateMenuEntryStates() {
        if (this.driverAssistanceProcessor != null) {
            this.driverAssistanceProcessor.updateMenuEntryStates();
        }
        if (this.comfortProcessor != null) {
            this.comfortProcessor.updateMenuEntryStates();
        }
        if (this.lightProcessor != null) {
            this.lightProcessor.updateMenuEntryStates();
        }
        if (this.climateProcessor != null) {
            this.climateProcessor.updateMenuEntryStates();
        }
        if (this.combiProcessor != null) {
            this.combiProcessor.updateMenuEntryStates();
        }
        if (this.parkingProcessor != null) {
            this.parkingProcessor.updateMenuEntryStates();
        }
        if (this.serviceProcessor != null) {
            this.serviceProcessor.updateMenuEntryStates();
        }
        if (this.suspensionControlProcessor != null) {
            this.suspensionControlProcessor.updateMenuEntryStates();
        }
    }

    public void exceedsUpperThreshold() {
        this.modelBank.carSystemAccessSpeedChoice.setValue(1);
        if (this.comfortProcessor != null) {
            this.comfortProcessor.exceedsUpperThreshold();
        }
        speedBelowThreshold = false;
        this.updateMenuEntryStates();
    }

    public void belowLowerThreshold() {
        this.modelBank.carSystemAccessSpeedChoice.setValue(0);
        if (this.comfortProcessor != null) {
            this.comfortProcessor.belowLowerThreshold();
        }
        speedBelowThreshold = true;
        this.updateMenuEntryStates();
    }
}

