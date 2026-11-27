/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.car.app.CarMenus;
import de.audi.tghu.car.app.CarStorage;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.cardriverassistance.ACCCapabilities;
import org.dsi.ifc.cardriverassistance.AWVCapabilities;
import org.dsi.ifc.cardriverassistance.DSICarDriverAssistanceListener;
import org.dsi.ifc.cardriverassistance.LDWCapabilities;
import org.dsi.ifc.cardriverassistance.MKECapabilities;
import org.dsi.ifc.cardriverassistance.SWACapabilities;

public class DriverAssistanceProcessor
implements ChoiceListener,
RangeListener,
DSICarDriverAssistanceListener {
    private static final boolean DEBUG = false;
    static boolean SIMULATION = true;
    CarMenus carMenus;
    short[] attributes = new short[]{10, 13, 11, 12, 14, 15, 16, 1, 3, 4, 2, 5, 8, 9, 6, 7, 18, 17, 19, 20};
    private static boolean hcaAvailableLastMode;
    private static int[] availableConstants;
    private LDWCapabilities lastLDWCapabilities = new LDWCapabilities(1, 1, 1, 1, 1, 1);
    private SWACapabilities lastSWACapabilities = new SWACapabilities(1, 1, 1, 1);
    private ACCCapabilities lastACCCapabilities = new ACCCapabilities(1, 1, 1, false);
    private AWVCapabilities lastAWVCapabilities = new AWVCapabilities(1, 1);
    private MKECapabilities lastMKECapabilities = new MKECapabilities(1);

    public DriverAssistanceProcessor(CarMenus carMenus) {
        this.carMenus = carMenus;
        this.createFASListener();
        carMenus.modelBank.carSystemAccMainGongVolumeChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemAccMainStandardTimeBreakChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemAccMainDriveProgramChoice.setChoiceListener(this);
        this.setCapabilityState(carMenus.modelBank.carSystemAccMainGongVolumeAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemAccMainStandardTimeBreakAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemAccMainDriveProgramAvailableChoice, 2);
        carMenus.modelBank.carSystemLaneassistVibrationSettingsChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemLaneassistWarningChoice.setChoiceListener(this);
        this.setCapabilityState(carMenus.modelBank.carSystemLaneassistVibrationSettingsAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemLaneassistWarningAvailableChoice, 2);
        carMenus.modelBank.carFasLdwMainVibrationSettingsHcChoice.setChoiceListener(this);
        carMenus.modelBank.carFasLdwMainSteeringAutoCorrectHcChoice.setChoiceListener(this);
        this.setCapabilityState(carMenus.modelBank.carFasLdwMainVibrationSettingsHcAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carFasLdwMainSteeringAutoCorrectHcAvailableChoice, 2);
        carMenus.modelBank.carSystemSideassistBrightnessRange.setLimits(0, 4, 1);
        carMenus.modelBank.carSystemSideassistBrightnessRange.setRangeListener(this);
        carMenus.modelBank.carSystemSideassistSettingsGBChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemSideassistWarningChoice.setChoiceListener(this);
        this.setCapabilityState(carMenus.modelBank.carSystemSideassistSettingsGBAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemSideassistWarningAvailableChoice, 2);
        carMenus.modelBank.carSystemPreviewApvSystemChoice.setChoiceListener(this);
        carMenus.modelBank.carSystemPreviewWarningChoice.setChoiceListener(this);
        this.setCapabilityState(carMenus.modelBank.carSystemPreviewApvSystemAvailableChoice, 2);
        this.setCapabilityState(carMenus.modelBank.carSystemPreviewWarningAvailableChoice, 2);
        carMenus.modelBank.carFasMainPauseChoice.setChoiceListener(this);
        this.setCapabilityState(carMenus.modelBank.carFasMainPauseAvailableChoice, 2);
        int n = CarStorage.loadLastHCAAvailability();
        if (n != -1) {
            carMenus.logChannel.log(10000000, "DriverAssistanceProcessor: read lastHCAAvailability = %1", (long)n);
            if (n == 1) {
                hcaAvailableLastMode = true;
                this.lastLDWCapabilities.warningTime = 0;
                this.lastLDWCapabilities.steeringWheelVibration = 0;
            } else {
                this.lastLDWCapabilities.hCASteeringWheelIntervention = 0;
                this.lastLDWCapabilities.hCASteeringWheelVibration = 0;
            }
        } else {
            carMenus.logChannel.log(10000000, "DriverAssistanceProcessor: could not read lastHCAAvailability from storage");
        }
    }

    void createFASListener() {
        if (this.carMenus.dsiCarDriverAssistance != null) {
            try {
                this.carMenus.lcDSIFAS.log(1000000, 393403, (Object)this.attributes);
                this.carMenus.dsiCarDriverAssistance.setNotification(this.attributes, (DSIListener)this);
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

    public void itemSelected(int i, int i2, int i3) {
        if (this.carMenus.dsiCarDriverAssistance == null) {
            this.carMenus.logChannel.log(10000, 393404, i, i2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393405, i, i2);
        try {
            switch (i) {
                case CarModelBank.CAR_SYSTEM_ACC_MAIN_GONG_VOLUME_CHOICE /* 60154 */:
                    this.carMenus.lcDSIFAS.log(1000000, 393406, i2);
                    this.carMenus.dsiCarDriverAssistance.setACCGongVolume(i2);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemAccMainGongVolumeChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_ACC_MAIN_STANDARD_TIME_BREAK_CHOICE /* 60156 */:
                    this.carMenus.lcDSIFAS.log(1000000, 393407, i2);
                    this.carMenus.dsiCarDriverAssistance.setACCTimeGap(i2);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemAccMainStandardTimeBreakChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_ACC_MAIN_DRIVE_PROGRAM_CHOICE /* 60152 */:
                    this.carMenus.lcDSIFAS.log(1000000, 393408, i2);
                    this.carMenus.dsiCarDriverAssistance.setACCDrivingProgram(i2);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemAccMainDriveProgramChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_LANEASSIST_VIBRATION_SETTINGS_CHOICE /* 60240 */:
                    switch (i2) {
                        case 0:
                            this.carMenus.lcDSIFAS.log(1000000, 393409, 0L);
                            this.carMenus.dsiCarDriverAssistance.setLDWSteeringWheelVibration(0);
                            break;
                        case 1:
                            this.carMenus.lcDSIFAS.log(1000000, 393409, 1L);
                            this.carMenus.dsiCarDriverAssistance.setLDWSteeringWheelVibration(1);
                            break;
                        case 2:
                            this.carMenus.lcDSIFAS.log(1000000, 393409, 2L);
                            this.carMenus.dsiCarDriverAssistance.setLDWSteeringWheelVibration(2);
                            break;
                        default:
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemLaneassistVibrationSettingsChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_LANEASSIST_WARNING_CHOICE /* 60242 */:
                    switch (i2) {
                        case 0:
                            this.carMenus.lcDSIFAS.log(1000000, 393410, 0L);
                            this.carMenus.dsiCarDriverAssistance.setLDWWarningTime(0);
                            break;
                        case 1:
                            this.carMenus.lcDSIFAS.log(1000000, 393410, 1L);
                            this.carMenus.dsiCarDriverAssistance.setLDWWarningTime(1);
                            break;
                        case 2:
                            this.carMenus.lcDSIFAS.log(1000000, 393410, 2L);
                            this.carMenus.dsiCarDriverAssistance.setLDWWarningTime(2);
                            break;
                        default:
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemLaneassistWarningChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_FAS_LDW_MAIN_VIBRATION_SETTINGS_HC_CHOICE /* 60401 */:
                    switch (i2) {
                        case 0:
                            this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor: DSICarDriverAssistanceExt.setHCACSteeringWheelVibration() off");
                            this.carMenus.dsiCarDriverAssistance.setHCASteeringWheelVibration(false);
                            if (SIMULATION) {
                                updateATTR_HCA_STEERING_WHEEL_VIBRATION(false, 1);
                            }
                            break;
                        case 1:
                            this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor: DSICarDriverAssistanceExt.setHCACSteeringWheelVibration() on");
                            this.carMenus.dsiCarDriverAssistance.setHCASteeringWheelVibration(true);
                            if (SIMULATION) {
                                updateATTR_HCA_STEERING_WHEEL_VIBRATION(true, 1);
                            }
                            break;
                        default:
                            this.carMenus.lcDSIFAS.log(10000, "DriverAssistanceProcessor: DSICarDriverAssistanceExt.setHCACSteeringWheelVibration() invalid itemID %1", i2);
                            break;
                    }
                    break;
                case CarModelBank.CAR_FAS_LDW_MAIN_STEERING_AUTO_CORRECT_HC_CHOICE /* 60398 */:
                    switch (i2) {
                        case 0:
                            this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor: DSICarDriverAssistanceExt.setHCACSteeringWheelIntervention() %1", 0L);
                            this.carMenus.dsiCarDriverAssistance.setHCASteeringWheelIntervention(0);
                            if (SIMULATION) {
                                updateATTR_HCA_STEERING_WHEEL_INTERVENTION(0, 1);
                            }
                            break;
                        case 1:
                            this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor: DSICarDriverAssistanceExt.setHCACSteeringWheelIntervention() %1", 1L);
                            this.carMenus.dsiCarDriverAssistance.setHCASteeringWheelIntervention(1);
                            if (SIMULATION) {
                                updateATTR_HCA_STEERING_WHEEL_INTERVENTION(1, 1);
                            }
                            break;
                        default:
                            this.carMenus.lcDSIFAS.log(10000, "DriverAssistanceProcessor: DSICarDriverAssistanceExt.setHCACSteeringWheelIntervention() invalid itemID %1", i2);
                            break;
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_SIDEASSIST_WARNING_CHOICE /* 60328 */:
                    switch (i2) {
                        case 0:
                            this.carMenus.lcDSIFAS.log(1000000, 393411, 0L);
                            this.carMenus.dsiCarDriverAssistance.setSWAWarningTime(0);
                            break;
                        case 1:
                            this.carMenus.lcDSIFAS.log(1000000, 393411, 1L);
                            this.carMenus.dsiCarDriverAssistance.setSWAWarningTime(1);
                            break;
                        case 2:
                            this.carMenus.lcDSIFAS.log(1000000, 393411, 2L);
                            this.carMenus.dsiCarDriverAssistance.setSWAWarningTime(2);
                            break;
                        default:
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSideassistWarningChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_SIDEASSIST_SETTINGS_G_B_CHOICE /* 60326 */:
                    this.carMenus.lcDSIFAS.log(1000000, 393412, i2);
                    this.carMenus.dsiCarDriverAssistance.setSWASystem(i2);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSideassistSettingsGBChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_PREVIEW_APV_SYSTEM_CHOICE /* 60290 */:
                    this.carMenus.lcDSIFAS.log(1000000, 393413, i2);
                    this.carMenus.dsiCarDriverAssistance.setAWVSystem(i2);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemPreviewApvSystemChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_PREVIEW_WARNING_CHOICE /* 60292 */:
                    this.carMenus.lcDSIFAS.log(1000000, 393414, i2);
                    this.carMenus.dsiCarDriverAssistance.setAWVWarning(i2);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemPreviewWarningChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_FAS_MAIN_PAUSE_CHOICE /* 60396 */:
                    boolean z = i2 == 1;
                    this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor: DSICarDriverAssistanceExt.setMKESystemOnOff() %1", z);
                    this.carMenus.dsiCarDriverAssistance.setMKESystemOnOff(z);
                    if (SIMULATION) {
                        updateATTR_MKE_SYSTEM_ONOFF(z, 1);
                    }
                    break;
                default:
                    this.carMenus.logChannel.log(10000, 393415, i, i2);
                    break;
            }
        } catch (DSIFatalException e) {
            this.carMenus.logChannel.log(10000, 393416, (Throwable) e);
        } catch (DSINonFatalException e2) {
            this.carMenus.logChannel.log(10000, 393416, (Throwable) e2);
        }
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
        switch (n) {
            case 60325: {
                this.carMenus.modelBank.carSystemSideassistBrightnessRange.fireEvent(0);
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393417, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void decrement(int n, int n2) {
        if (this.carMenus.dsiCarDriverAssistance == null) {
            this.carMenus.logChannel.log(10000, 393418, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393419, (long)n, (long)n2);
        int n3;
        try {
            switch (n) {
                case 60325: {
                    n3 = this.carMenus.modelBank.carSystemSideassistBrightnessRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIFAS.log(1000000, 393420, (long)n3);
                    this.carMenus.dsiCarDriverAssistance.setSWABrightness(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSideassistBrightnessRange.setValue(n3);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393421, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393422, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393422, (Throwable)dSINonFatalException);
        }
    }

    public void increment(int n, int n2) {
        if (this.carMenus.dsiCarDriverAssistance == null) {
            this.carMenus.logChannel.log(10000, 393423, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393424, (long)n, (long)n2);
        int n3;
        try {
            switch (n) {
                case 60325: {
                    n3 = this.carMenus.modelBank.carSystemSideassistBrightnessRange.getValue() + n2;
                    if (n3 > 4) {
                        n3 = 4;
                    }
                    this.carMenus.lcDSIFAS.log(1000000, 393420, (long)n3);
                    this.carMenus.dsiCarDriverAssistance.setSWABrightness(n3);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemSideassistBrightnessRange.setValue(n3);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393425, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393426, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393426, (Throwable)dSINonFatalException);
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateATTR_LDW_CAPABILITIES(final LDWCapabilities lastLDWCapabilities, final int n) {
        this.carMenus.lcDSIFAS.log(1000000, 393427, lastLDWCapabilities, n);
        if (n != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.lastLDWCapabilities = lastLDWCapabilities;
        this.updateLDWMenuEntryStates();
        final boolean hcaAvailableLastMode = this.carMenus.modelBank.carSystemMainEntryAvailableAudiActiveLaneAssistChoice.getValue() != 0 || this.carMenus.modelBank.carSystemMainEntryAvailableAudiActiveLaneAssistChoice.getStatus() != 0;
        if ((DriverAssistanceProcessor.hcaAvailableLastMode && !hcaAvailableLastMode) || (!DriverAssistanceProcessor.hcaAvailableLastMode && hcaAvailableLastMode)) {
            final int n2 = hcaAvailableLastMode ? 1 : 0;
            this.carMenus.logChannel.log(10000000, "DriverAssistanceProcessor.updateATTR_LDW_CAPABILITIES: store new newHCAAvailability = %1", n2);
            CarStorage.storeLastHCAAvailability(n2);
            DriverAssistanceProcessor.hcaAvailableLastMode = hcaAvailableLastMode;
        }
    }

    private void updateLDWMenuEntryStates() {
        if (this.lastLDWCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemLaneassistVibrationSettingsAvailableChoice, this.lastLDWCapabilities.getSteeringWheelVibration());
        this.setCapabilityState(this.carMenus.modelBank.carSystemLaneassistWarningAvailableChoice, this.lastLDWCapabilities.getWarningTime());
        this.setCapabilityState(this.carMenus.modelBank.carFasLdwMainVibrationSettingsHcAvailableChoice, this.lastLDWCapabilities.getHCASteeringWheelVibration());
        this.setCapabilityState(this.carMenus.modelBank.carFasLdwMainSteeringAutoCorrectHcAvailableChoice, this.lastLDWCapabilities.getHCASteeringWheelIntervention());
        int[] nArray = new int[]{this.lastLDWCapabilities.getSteeringWheelVibration(), this.lastLDWCapabilities.getWarningTime()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableAudiLaneAssistChoice, nArray, availableConstants, this.carMenus.carViewOptionLaneDeparture);
        int[] nArray2 = new int[]{this.lastLDWCapabilities.getHCASteeringWheelVibration(), this.lastLDWCapabilities.getHCASteeringWheelIntervention()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableAudiActiveLaneAssistChoice, nArray2, availableConstants, this.carMenus.carViewOptionLaneDeparture);
    }

    public void updateATTR_LDW_WARNING_TIME(int n, int n2) {
        int n3 = 0;
        this.carMenus.lcDSIFAS.log(1000000, 393428, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                n3 = 0;
                break;
            }
            case 1: {
                n3 = 1;
                break;
            }
            case 2: {
                n3 = 2;
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393429, (long)n);
                n3 = 1;
            }
        }
        this.carMenus.modelBank.carSystemLaneassistWarningChoice.setValue(n3);
    }

    public void updateATTR_LDW_STEERING_WHEEL_VIBRATION(int n, int n2) {
        int n3 = 0;
        this.carMenus.lcDSIFAS.log(1000000, 393430, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                n3 = 0;
                break;
            }
            case 1: {
                n3 = 1;
                break;
            }
            case 2: {
                n3 = 2;
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393431, (long)n);
                n3 = 1;
            }
        }
        this.carMenus.modelBank.carSystemLaneassistVibrationSettingsChoice.setValue(n3);
    }

    public void updateATTR_LDW_SYSTEM(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393432, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
    }

    public void updateATTR_SWA_CAPABILITIES(SWACapabilities sWACapabilities, int n) {
        this.carMenus.lcDSIFAS.log(1000000, 393433, (Object)sWACapabilities, (long)n);
        if (n != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.lastSWACapabilities = sWACapabilities;
        this.updateSWAMenuEntryStates();
    }

    private void updateSWAMenuEntryStates() {
        if (this.lastSWACapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemSideassistSettingsGBAvailableChoice, this.lastSWACapabilities.getBrightness());
        this.setCapabilityState(this.carMenus.modelBank.carSystemSideassistWarningAvailableChoice, this.lastSWACapabilities.getWarningtime());
        int[] nArray = new int[]{this.lastSWACapabilities.getBrightness(), this.lastSWACapabilities.getWarningtime()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableAudiSideAssistChoice, nArray, availableConstants, this.carMenus.carViewOptionLaneChange);
    }

    public void updateATTR_SWA_SYSTEM(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393434, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemSideassistSettingsGBChoice.setValue(n);
    }

    public void updateATTR_SWA_WARNING_TIME(int n, int n2) {
        int n3 = 0;
        this.carMenus.lcDSIFAS.log(1000000, 393435, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                n3 = 0;
                break;
            }
            case 1: {
                n3 = 1;
                break;
            }
            case 2: {
                n3 = 2;
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393436, (long)n);
                n3 = 1;
            }
        }
        this.carMenus.modelBank.carSystemSideassistWarningChoice.setValue(n3);
    }

    public void updateATTR_SWA_BRIGHTNESS(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393437, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        if (n < 0 || n > 4) {
            this.carMenus.logChannel.log(10000, 393438, (long)n);
            n = 2;
        }
        this.carMenus.modelBank.carSystemSideassistBrightnessRange.setValue(n);
    }

    public void updateATTR_SWA_FREQUENCE(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393439, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
    }

    public void updateATTR_ACC_CAPABILITIES(ACCCapabilities aCCCapabilities, int n) {
        this.carMenus.lcDSIFAS.log(1000000, 393440, (Object)aCCCapabilities, (long)n);
        if (n != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.carMenus.setACCFunctionFlagEngineRunning(aCCCapabilities.isEngineFlag());
        this.lastACCCapabilities = aCCCapabilities;
        this.updateACCMenuEntryStates();
    }

    private void updateACCMenuEntryStates() {
        if (this.lastACCCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemAccMainDriveProgramAvailableChoice, this.lastACCCapabilities.getDrivingProgram());
        this.setCapabilityState(this.carMenus.modelBank.carSystemAccMainGongVolumeAvailableChoice, this.lastACCCapabilities.getGongVolume());
        this.setCapabilityState(this.carMenus.modelBank.carSystemAccMainStandardTimeBreakAvailableChoice, this.lastACCCapabilities.getTimegap());
        int[] nArray = new int[]{this.lastACCCapabilities.getDrivingProgram(), this.lastACCCapabilities.getGongVolume(), this.lastACCCapabilities.getTimegap()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableAccChoice, nArray, availableConstants, this.carMenus.carViewOptionACC);
    }

    public void updateATTR_ACC_GONG_VOLUME(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393441, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemAccMainGongVolumeChoice.setValue(n);
    }

    public void updateATTR_ACC_TIME_GAP(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393442, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemAccMainStandardTimeBreakChoice.setValue(n);
    }

    public void updateATTR_ACC_DRIVING_PROGRAM(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393443, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemAccMainDriveProgramChoice.setValue(n);
    }

    public void updateATTR_AWV_CAPABILITIES(AWVCapabilities aWVCapabilities, int n) {
        this.carMenus.lcDSIFAS.log(1000000, 393444, (Object)aWVCapabilities, (long)n);
        if (n != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.lastAWVCapabilities = aWVCapabilities;
        this.updateAWVMenuEntryStates();
    }

    private void updateAWVMenuEntryStates() {
        if (this.lastAWVCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.carSystemPreviewApvSystemAvailableChoice, this.lastAWVCapabilities.getSystem());
        this.setCapabilityState(this.carMenus.modelBank.carSystemPreviewWarningAvailableChoice, this.lastAWVCapabilities.getWarning());
        int[] nArray = new int[]{this.lastAWVCapabilities.getSystem(), this.lastAWVCapabilities.getWarning()};
        CarMenus.setMenuAvailableStateExtended(this.carMenus.modelBank.carSystemMainEntryAvailableAudiPreviewChoice, nArray, availableConstants, this.carMenus.carViewOptionAWV);
    }

    public void updateATTR_AWV_SYSTEM(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393445, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemPreviewApvSystemChoice.setValue(n);
    }

    public void updateATTR_AWV_WARNING(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, 393446, (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carSystemPreviewWarningChoice.setValue(n);
    }

    void updateMenuEntryStates() {
        this.carMenus.logChannel.log(1000000, 393447);
        this.updateACCMenuEntryStates();
        this.updateAWVMenuEntryStates();
        this.updateLDWMenuEntryStates();
        this.updateSWAMenuEntryStates();
        this.updateMKEMenuEntryStates();
    }

    public void updateATTR_HCA_STEERING_WHEEL_INTERVENTION(int n, int n2) {
        this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor.updateATTR_HCA_STEERING_WHEEL_INTERVENTION %1 %2", (long)n, (long)n2);
        if (n2 != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                ((ChoiceModelApp)((Object)this.carMenus.modelBank.getModel(60398))).setValue(0);
                break;
            }
            case 1: {
                ((ChoiceModelApp)((Object)this.carMenus.modelBank.getModel(60398))).setValue(1);
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, "ERR: DriverAssistanceProcessor.updateATTR_HCA_STEERING_WHEEL_INTERVENTION: value invalid: %1", (long)n);
            }
        }
    }

    public void updateATTR_HCA_STEERING_WHEEL_VIBRATION(boolean bl, int n) {
        this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor.updateATTR_HCA_STEERING_WHEEL_VIBRATION %1 %2", bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSIFAS.log(1000000, "invalid");
            return;
        }
        int n2 = 0;
        if (bl) {
            n2 = 1;
        }
        ((ChoiceModelApp)((Object)this.carMenus.modelBank.getModel(60401))).setValue(n2);
    }

    private void updateMKEMenuEntryStates() {
        if (this.lastMKECapabilities == null) {
            return;
        }
        int[] nArray = new int[]{this.lastMKECapabilities.getSystemOnOff()};
        CarMenus.setMenuAvailableStateExtendedSK(this.carMenus.modelBank.carFasMainPauseAvailableChoice, nArray, availableConstants, this.carMenus.carViewOptionMKE);
    }

    public void updateATTR_MKE_CAPABILITIES(MKECapabilities mKECapabilities, int n) {
        this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor.updateATTR_MKE_CAPABILITIES %1 %2", (Object)mKECapabilities, (long)n);
        if (n != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.lastMKECapabilities = mKECapabilities;
        this.updateMKEMenuEntryStates();
    }

    public void updateATTR_MKE_SYSTEM_ONOFF(boolean bl, int n) {
        this.carMenus.lcDSIFAS.log(1000000, "DriverAssistanceProcessor.updateATTR_MKE_SYSTEM_ONOFF %1 %2", bl, (long)n);
        if (n != 1) {
            this.carMenus.lcDSIFAS.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carFasMainPauseChoice.setValue(bl ? 1 : 0);
    }

    static {
        availableConstants = new int[]{0, 1, 2};
    }
}

