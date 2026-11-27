/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.metrics.Metrics;
import de.audi.atip.metrics.Speed;
import de.audi.tghu.car.app.CarMenus;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carkombi.DSICarKombiListener;
import org.dsi.ifc.carkombi.InspectionReset;
import org.dsi.ifc.carkombi.SBCCapabilities;
import org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SClockModus;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SOilInspectionService;
import org.dsi.ifc.carkombi.SResetBCParam;
import org.dsi.ifc.carkombi.SSIACapabilities;
import org.dsi.ifc.carkombi.SServiceInformation;
import org.dsi.ifc.carkombi.SSettingsCapabilities;
import de.audi.atip.hmi.app.AppCarTextConstants;
import de.audi.tghu.tuner.ifc.ISimpleTuner;

public class CombiProcessor
implements ChoiceListener,
RangeListener,
DSICarKombiListener {
    static boolean DEBUG = false;
    static boolean SIMULATION = true;
    CarMenus carMenus;
    short[] attributes = new short[]{19, 18, 6, 21, 7, 8, 1, 2};
    private static int[] availableConstants = new int[]{0, 1, 2};
    int lowestWarningSpeed;
    int highestWarningSpeed;
    int currentSpeedUnit;
    private SBordComputerDisplayData sBordComputerDisplayData = new SBordComputerDisplayData();
    private SBCWarningSpeed sBCWarningSpeed = new SBCWarningSpeed((boolean)false, (int)0, (short)30);
    private SResetBCParam sResetBCParam = new SResetBCParam();
    private boolean validExtendedSIAServiceData;
    private boolean validExtendedSIAOilInspectionData;
    private SServiceInformation lastSIAServiceData;
    private SOilInspectionService lastSOilInspectionService;
    private SBCCapabilities lastSBCCapabilities = new SBCCapabilities((int)1, (int)1, (int)1, (int)1);
    private boolean siaTypeExtended;
    private SSIACapabilities lastSSIACapabilities = new SSIACapabilities((int)1, (int)1, (int)1, (int)1, (int)1, (boolean)false);

    public CombiProcessor(CarMenus carMenus) {
        this.carMenus = carMenus;
        this.createCombiListener();
        carMenus.modelBank.carSystemInstrComp1AvgConsumptionChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp1AvgSpeedChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp1ConsumptionChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp1DrvTimeChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp1RangeChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp1DrivingRouteChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp2AvgConsumptionChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp2AvgSpeedChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp2ConsumptionChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp2DrvTimeChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp2RangeChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrComp2DrivingRouteChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrGearRecommChoice.setChoiceListener((ChoiceListener)this);
        this.currentSpeedUnit = 1;
        this.setUnitDependants();
        carMenus.modelBank.carSystemInstrMainSpeedWarningChoice.setChoiceListener((ChoiceListener)this);
        carMenus.modelBank.carSystemInstrVLevelRange.setRangeListener((RangeListener)this);
        carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().setUseInstanceUnit((boolean)true);
        carMenus.modelBank.carSystemCombiInstrVLevelMaxMetrics.getMetric().setUseInstanceUnit((boolean)true);
        carMenus.modelBank.carSystemInstrComp1DefaultButton.setButtonListener((ButtonListener)this);
        carMenus.modelBank.carSystemInstrComp2DefaultButton.setButtonListener((ButtonListener)this);
        carMenus.modelBank.carSystemInstrMainComp1AvailableChoice.setValue((int)1);
        carMenus.modelBank.carSystemInstrMainComp2AvailableChoice.setValue((int)1);
        carMenus.modelBank.carSystemInstrMainGearAvailableChoice.setValue((int)1);
        carMenus.modelBank.carSystemInstrMainSpeedWarningAvailableChoice.setValue((int)1);
        carMenus.modelBank.carSystemInstrMainVLevelAvailableChoice.setValue((int)1);
        carMenus.modelBank.carSystemSiaResetOilIntervallButton.setButtonListener((ButtonListener)this);
        carMenus.modelBank.carSystemSiaExtHideServiceChoice.setValue((int)1);
        carMenus.modelBank.carSystemSiaExtHideOilChoice.setValue((int)1);
        if ((carMenus.carViewOptionInstrCluster & 1) == 0) {
            this.lastSBCCapabilities.bCMenue1 = 0;
            this.lastSBCCapabilities.bCMenue2 = 0;
            this.lastSBCCapabilities.speedWarning = 0;
            this.lastSBCCapabilities.shiftUpIndication = 0;
        }
    }

    public void languageChanged() {
        this.updateSIAOilInspection();
        this.updateSIAServiceData();
    }

    void createCombiListener() {
        if (this.carMenus.dsiCarKombi != null) {
            try {
                this.carMenus.lcDSICombi.log((int)1000000, (int)393812, (Object)this.attributes);
                this.carMenus.dsiCarKombi.setNotification(this.attributes, (DSIListener)this);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log((int)10000000, (int)393218);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log((int)10000000, (int)393219);
                dSIFatalException.printStackTrace();
            }
        }
    }

    private void setUnitDependants() {
        int n = 0;
        if (this.carMenus.modelBank.carSystemInstrVLevelRange.getValue() > 0) {
            n = this.carMenus.modelBank.carSystemInstrVLevelRange.getValue();
        }
        switch (this.currentSpeedUnit) {
            case 1: {
                this.lowestWarningSpeed = 20;
                this.highestWarningSpeed = 240;
                if (n == 0) {
                    n = this.lowestWarningSpeed;
                } else if (this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().getUnit() != 1) {
                    this.carMenus.logChannel.log((int)10000000, (int)393813, (long)((long)n));
                    float f = ((Speed)this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric()).getValue((int)1);
                    n = (int)(((double)f + 5.0) / 10.0) * 10;
                    this.carMenus.logChannel.log((int)10000000, (int)393814, (long)((long)n));
                }
                this.carMenus.modelBank.carSystemInstrMainSpeedWarningChoice.setValue((int)1);
                this.carMenus.modelBank.carSystemInstrVLevelRange.setLimits((int)this.lowestWarningSpeed, (int)this.highestWarningSpeed, (int)10);
                this.carMenus.modelBank.carSystemInstrVLevelRange.setValue((int)n);
                this.carMenus.modelBank.carSystemInstrVLevelCurrentValueLabel.setText((String)Integer.toString((int)n));
                this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.setMetric((Metrics)new Speed((float)((float)n), (int)1));
                this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().setUseInstanceUnit((boolean)true);
                this.carMenus.modelBank.carSystemInstrVLevelMaxLabel.setText((String)"240");
                this.carMenus.modelBank.carSystemCombiInstrVLevelMaxMetrics.setMetric((Metrics)new Speed((float)240.0f, (int)1));
                this.carMenus.modelBank.carSystemCombiInstrVLevelMaxMetrics.getMetric().setUseInstanceUnit((boolean)true);
                break;
            }
            case 2: {
                this.lowestWarningSpeed = 15;
                this.highestWarningSpeed = 150;
                if (n == 0) {
                    n = this.lowestWarningSpeed;
                } else if (this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().getUnit() != 2) {
                    this.carMenus.logChannel.log((int)10000000, (int)393813, (long)((long)n));
                    float f = (float)((int)((Speed)this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric()).getValue((int)2));
                    n = (int)(((double)f + 2.5) / 5.0) * 5;
                    this.carMenus.logChannel.log((int)10000000, (int)393814, (long)((long)n));
                }
                this.carMenus.modelBank.carSystemInstrMainSpeedWarningChoice.setValue((int)1);
                this.carMenus.modelBank.carSystemInstrVLevelRange.setLimits((int)this.lowestWarningSpeed, (int)this.highestWarningSpeed, (int)5);
                this.carMenus.modelBank.carSystemInstrVLevelRange.setValue((int)n);
                this.carMenus.modelBank.carSystemInstrVLevelCurrentValueLabel.setText((String)Integer.toString((int)n));
                this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.setMetric((Metrics)new Speed((float)((float)n), (int)2));
                this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().setUseInstanceUnit((boolean)true);
                this.carMenus.modelBank.carSystemInstrVLevelMaxLabel.setText((String)"150");
                this.carMenus.modelBank.carSystemCombiInstrVLevelMaxMetrics.setMetric((Metrics)new Speed((float)150.0f, (int)2));
                this.carMenus.modelBank.carSystemCombiInstrVLevelMaxMetrics.getMetric().setUseInstanceUnit((boolean)true);
                break;
            }
            default:
        }
        if (n > this.lowestWarningSpeed) {
            this.carMenus.modelBank.carSystemINstrVLevelShowMetricsChoice.setValue((int)1);
        } else {
            this.carMenus.modelBank.carSystemINstrVLevelShowMetricsChoice.setValue((int)0);
        }
    }

    private void setCapabilityState(ChoiceModelApp choiceModelApp, int n) {
        switch (n) {
            case 2: {
                choiceModelApp.setValue((int)1);
                choiceModelApp.setStatus((int)1);
                break;
            }
            case 0: {
                choiceModelApp.setValue((int)0);
                break;
            }
            case 1: {
                choiceModelApp.setValue((int)1);
                choiceModelApp.setStatus((int)0);
                break;
            }
            default:
        }
    }

    public void unitsChanged() {
    }

    private void setBordComputerDisplayData() {
        this.sBordComputerDisplayData.averageConsumption1 = this.carMenus.modelBank.carSystemInstrComp1AvgConsumptionChoice.getValue() != 0;
        this.sBordComputerDisplayData.averageSpeed1 = this.carMenus.modelBank.carSystemInstrComp1AvgSpeedChoice.getValue() != 0;
        this.sBordComputerDisplayData.actualConsumption1 = this.carMenus.modelBank.carSystemInstrComp1ConsumptionChoice.getValue() != 0;
        this.sBordComputerDisplayData.drivingTime1 = this.carMenus.modelBank.carSystemInstrComp1DrvTimeChoice.getValue() != 0;
        this.sBordComputerDisplayData.cruisingRange1 = this.carMenus.modelBank.carSystemInstrComp1RangeChoice.getValue() != 0;
        this.sBordComputerDisplayData.displayDistance1 = this.carMenus.modelBank.carSystemInstrComp1DrivingRouteChoice.getValue() != 0;
        this.sBordComputerDisplayData.averageConsumption2 = this.carMenus.modelBank.carSystemInstrComp2AvgConsumptionChoice.getValue() != 0;
        this.sBordComputerDisplayData.averageSpeed2 = this.carMenus.modelBank.carSystemInstrComp2AvgSpeedChoice.getValue() != 0;
        this.sBordComputerDisplayData.actualConsumption2 = this.carMenus.modelBank.carSystemInstrComp2ConsumptionChoice.getValue() != 0;
        this.sBordComputerDisplayData.drivingTime2 = this.carMenus.modelBank.carSystemInstrComp2DrvTimeChoice.getValue() != 0;
        this.sBordComputerDisplayData.cruisingRange2 = this.carMenus.modelBank.carSystemInstrComp2RangeChoice.getValue() != 0;
        this.sBordComputerDisplayData.displayDistance2 = this.carMenus.modelBank.carSystemInstrComp2DrivingRouteChoice.getValue() != 0;
    }

    private void setBordComputerWarningSpeed() {
        this.sBCWarningSpeed.speedWarning = (short)this.carMenus.modelBank.carSystemInstrVLevelRange.getValue();
        this.sBCWarningSpeed.speedWarningState = this.carMenus.modelBank.carSystemInstrMainSpeedWarningChoice.getValue() != 0;
    }

    public void itemSelected(int i, int i2, int i3) {
        if (this.carMenus.dsiCarKombi == null) {
            this.carMenus.logChannel.log(10000, 393815, i, i2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393816, i, i2);
        try {
            switch (i) {
                case CarModelBank.CAR_SYSTEM_INSTR_COMP1_AVG_CONSUMPTION_CHOICE /* 60216 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.averageConsumption1 = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp1AvgConsumptionChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP1_AVG_SPEED_CHOICE /* 60217 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.averageSpeed1 = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp1AvgSpeedChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP1_CONSUMPTION_CHOICE /* 60218 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.actualConsumption1 = i2 == 0 ? false : true;
                    this.sBordComputerDisplayData.actualConsumption2 = this.sBordComputerDisplayData.actualConsumption1;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp1ConsumptionChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP1_DRV_TIME_CHOICE /* 60221 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.drivingTime1 = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp1DrvTimeChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP1_RANGE_CHOICE /* 60222 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.cruisingRange1 = i2 == 0 ? false : true;
                    this.sBordComputerDisplayData.cruisingRange2 = this.sBordComputerDisplayData.cruisingRange1;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp1RangeChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP1_DRIVING_ROUTE_CHOICE /* 60220 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.displayDistance1 = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp1DrivingRouteChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP2_AVG_CONSUMPTION_CHOICE /* 60223 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.averageConsumption2 = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp2AvgConsumptionChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP2_AVG_SPEED_CHOICE /* 60224 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.averageSpeed2 = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp2AvgSpeedChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP2_CONSUMPTION_CHOICE /* 60225 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.actualConsumption2 = i2 == 0 ? false : true;
                    this.sBordComputerDisplayData.actualConsumption1 = this.sBordComputerDisplayData.actualConsumption2;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp2ConsumptionChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP2_DRV_TIME_CHOICE /* 60228 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.drivingTime2 = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp2DrvTimeChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP2_RANGE_CHOICE /* 60229 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.cruisingRange2 = i2 == 0 ? false : true;
                    this.sBordComputerDisplayData.cruisingRange1 = this.sBordComputerDisplayData.cruisingRange2;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp2RangeChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP2_DRIVING_ROUTE_CHOICE /* 60227 */:
                    setBordComputerDisplayData();
                    this.sBordComputerDisplayData.displayDistance2 = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393817, this.sBordComputerDisplayData);
                    this.carMenus.dsiCarKombi.setBCDisplayData(this.sBordComputerDisplayData);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrComp2DrivingRouteChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_MAIN_SPEED_WARNING_CHOICE /* 60234 */:
                    setBordComputerWarningSpeed();
                    this.sBCWarningSpeed.speedWarningState = i2 == 0 ? false : true;
                    this.carMenus.lcDSICombi.log(1000000, 393818, this.sBCWarningSpeed);
                    this.carMenus.dsiCarKombi.setWarningVelocityData(this.sBCWarningSpeed);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrMainSpeedWarningChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_GEAR_RECOMM_CHOICE /* 60230 */:
                    this.carMenus.lcDSICombi.log(1000000, 393819, i2 == 0 ? false : true);
                    this.carMenus.dsiCarKombi.setShiftUpIndication(i2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrGearRecommChoice.setValue(i2);
                    }
                    break;
                case CarModelBank.CAR_SYSTEM_INSTR_COMP1_DEFAULT_BUTTON /* 60219 */:
                case CarModelBank.CAR_SYSTEM_INSTR_COMP2_DEFAULT_BUTTON /* 60226 */:
                case CarModelBank.CAR_SYSTEM_INSTR_MAIN_COMP1_AVAILABLE_CHOICE /* 60231 */:
                case CarModelBank.CAR_SYSTEM_INSTR_MAIN_COMP2_AVAILABLE_CHOICE /* 60232 */:
                case CarModelBank.CAR_SYSTEM_INSTR_MAIN_GEAR_AVAILABLE_CHOICE /* 60233 */:
                default:
                    this.carMenus.logChannel.log(10000, 393820, i, i2);
                    break;
            }
        } catch (DSIFatalException e) {
            this.carMenus.logChannel.log(10000, 393821, (Throwable) e);
        } catch (DSINonFatalException e2) {
            this.carMenus.logChannel.log(10000, 393821, (Throwable) e2);
        }
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
        if (DEBUG) {
            System.out.println((String)("###  CombiProcessor.keyPressed: id = " + n));
        }
        try {
            switch (n) {
                case 60237: {
                    this.carMenus.modelBank.carSystemInstrVLevelRange.fireEvent((int)0);
                    break;
                }
                case 60219: {
                    this.carMenus.modelBank.carSystemInstrComp1DefaultButton.fireEvent((int)0);
                    this.sResetBCParam.averageConsumption1 = true;
                    this.sResetBCParam.averageSpeed1 = true;
                    this.sResetBCParam.displayDistance1 = true;
                    this.sResetBCParam.drivingTime1 = true;
                    this.sResetBCParam.currentConsumption1 = true;
                    this.sResetBCParam.drivingDistance1 = true;
                    this.sResetBCParam.averageConsumption2 = false;
                    this.sResetBCParam.averageSpeed2 = false;
                    this.sResetBCParam.displayDistance2 = false;
                    this.sResetBCParam.drivingTime2 = false;
                    this.sResetBCParam.currentConsumption2 = false;
                    this.sResetBCParam.drivingDistance2 = false;
                    this.carMenus.lcDSICombi.log((int)1000000, (int)393822, (Object)this.sResetBCParam);
                    this.carMenus.dsiCarKombi.resetBCDisplayData((SResetBCParam)this.sResetBCParam);
                    break;
                }
                case 60226: {
                    this.carMenus.modelBank.carSystemInstrComp2DefaultButton.fireEvent((int)0);
                    this.sResetBCParam.averageConsumption1 = false;
                    this.sResetBCParam.averageSpeed1 = false;
                    this.sResetBCParam.displayDistance1 = false;
                    this.sResetBCParam.drivingTime1 = false;
                    this.sResetBCParam.currentConsumption1 = false;
                    this.sResetBCParam.drivingDistance1 = false;
                    this.sResetBCParam.averageConsumption2 = true;
                    this.sResetBCParam.averageSpeed2 = true;
                    this.sResetBCParam.displayDistance2 = true;
                    this.sResetBCParam.drivingTime2 = true;
                    this.sResetBCParam.currentConsumption2 = true;
                    this.sResetBCParam.drivingDistance2 = true;
                    this.carMenus.lcDSICombi.log((int)1000000, (int)393822, (Object)this.sResetBCParam);
                    this.carMenus.dsiCarKombi.resetBCDisplayData((SResetBCParam)this.sResetBCParam);
                    break;
                }
                case 60320: {
                    this.carMenus.lcDSICombi.log((int)1000000, (int)393823);
                    this.carMenus.dsiCarKombi.inspectionReset((InspectionReset)new InspectionReset((boolean)true, (boolean)true, (boolean)false, (boolean)false));
                    this.carMenus.modelBank.carSystemSiaResetOilIntervallButton.fireEvent((int)0);
                    break;
                }
                default: {
                    this.carMenus.logChannel.log((int)10000, (int)393824, (long)((long)n));
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log((int)10000, (int)393825, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log((int)10000, (int)393825, (Throwable)dSINonFatalException);
        }
    }

    public void keyReleased(int n) {
    }

    public void decrement(int n, int n2) {
        if (this.carMenus.dsiCarKombi == null) {
            this.carMenus.logChannel.log((int)10000, (int)393826, (long)((long)n), (long)((long)n2));
            return;
        }
        this.carMenus.logChannel.log((int)10000000, (int)393827, (long)((long)n), (long)((long)n2));
        int n3;
        try {
            switch (n) {
                case 60237: {
                    n3 = this.carMenus.modelBank.carSystemInstrVLevelRange.getValue() - n2;
                    if (n3 < this.lowestWarningSpeed) {
                        n3 = this.lowestWarningSpeed;
                    }
                    if (n3 > this.lowestWarningSpeed) {
                        this.setBordComputerWarningSpeed();
                        this.sBCWarningSpeed.speedWarning = (short)n3;
                        this.carMenus.lcDSICombi.log((int)1000000, (int)393818, (Object)this.sBCWarningSpeed);
                        this.carMenus.dsiCarKombi.setWarningVelocityData((SBCWarningSpeed)this.sBCWarningSpeed);
                        if (SIMULATION) {
                            this.carMenus.modelBank.carSystemINstrVLevelShowMetricsChoice.setValue((int)1);
                            this.carMenus.modelBank.carSystemInstrVLevelRange.setValue((int)n3);
                            this.carMenus.modelBank.carSystemInstrVLevelCurrentValueLabel.setText((String)Integer.toString((int)n3));
                        }
                    } else {
                        this.setBordComputerWarningSpeed();
                        this.sBCWarningSpeed.speedWarningState = false;
                        this.carMenus.lcDSICombi.log((int)1000000, (int)393818, (Object)this.sBCWarningSpeed);
                        this.carMenus.dsiCarKombi.setWarningVelocityData((SBCWarningSpeed)this.sBCWarningSpeed);
                        if (SIMULATION) {
                            this.carMenus.modelBank.carSystemInstrVLevelRange.setValue((int)n3);
                            this.carMenus.modelBank.carSystemInstrVLevelCurrentValueLabel.setText((String)"aus");
                            this.carMenus.modelBank.carSystemINstrVLevelShowMetricsChoice.setValue((int)0);
                            this.carMenus.modelBank.carSystemInstrMainSpeedWarningChoice.setValue((int)0);
                        }
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log((int)10000, (int)393828, (long)((long)n), (long)((long)n2));
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log((int)10000, (int)393829, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log((int)10000, (int)393829, (Throwable)dSINonFatalException);
        }
    }

    public void increment(int n, int n2) {
        if (this.carMenus.dsiCarKombi == null) {
            this.carMenus.logChannel.log((int)10000, (int)393830, (long)((long)n), (long)((long)n2));
            return;
        }
        this.carMenus.logChannel.log((int)10000000, (int)393831, (long)((long)n), (long)((long)n2));
        int n3;
        try {
            switch (n) {
                case 60237: {
                    n3 = this.carMenus.modelBank.carSystemInstrVLevelRange.getValue() + n2;
                    if (n3 > this.highestWarningSpeed) {
                        n3 = this.highestWarningSpeed;
                    }
                    this.setBordComputerWarningSpeed();
                    this.sBCWarningSpeed.speedWarningState = true;
                    this.sBCWarningSpeed.speedWarning = (short)n3;
                    this.carMenus.lcDSICombi.log((int)1000000, (int)393818, (Object)this.sBCWarningSpeed);
                    this.carMenus.dsiCarKombi.setWarningVelocityData((SBCWarningSpeed)this.sBCWarningSpeed);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemINstrVLevelShowMetricsChoice.setValue((int)1);
                        this.carMenus.modelBank.carSystemInstrVLevelRange.setValue((int)n3);
                        this.carMenus.modelBank.carSystemInstrVLevelCurrentValueLabel.setText((String)Integer.toString((int)n3));
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carSystemInstrMainSpeedWarningChoice.setValue((int)1);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log((int)10000, (int)393828, (long)((long)n), (long)((long)n2));
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log((int)10000, (int)393832, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log((int)10000, (int)393832, (Throwable)dSINonFatalException);
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    private void setSIAData(int n, long l, long l2, int n2, int n3) {
        HMIService hMIService = Framework.getHMIService();
        if (n2 == 2 || n2 == 3) {
            if (n == 0) {
                this.carMenus.modelBank.carSystemSiaTr1Label.setText((String)(Long.toString((long)l) + " km"));
            } else {
                this.carMenus.modelBank.carSystemSiaTr1Label.setText((String)(Long.toString((long)l) + " mi"));
            }
        } else {
            this.carMenus.modelBank.carSystemSiaTr1Label.setText((String)"--");
        }
        if (n3 == 2 || n3 == 3) {
            if (l2 != 1L) {
                String string = hMIService.getText((int)67003);
                this.carMenus.modelBank.carSystemSiaTr2Label.setText((String)(Long.toString((long)l2) + " " + string));
            } else {
                String string = hMIService.getText((int)67002);
                this.carMenus.modelBank.carSystemSiaTr2Label.setText((String)(Long.toString((long)l2) + " " + string));
            }
        } else {
            this.carMenus.modelBank.carSystemSiaTr2Label.setText((String)"--");
        }
    }

    private void setSIAInspectionDataExtended(final int n, final long n2, final long n3, final int n4, final int n5) {
        final HMIService hmiService = Framework.getHMIService();
        final String text = hmiService.getText(67000);
        final String text2 = hmiService.getText(67001);
        String s;
        if (n4 == 3 || n4 == 2) {
            if (n == 0) {
                s = Long.toString(n2) + " km";
            }
            else {
                s = Long.toString(n2) + " mi";
            }
        }
        else {
            s = "--";
        }
        String s2;
        if (n5 == 3 || n5 == 2) {
            if (n3 != 1L) {
                s2 = Long.toString(n3) + " " + hmiService.getText(67003);
            }
            else {
                s2 = Long.toString(n3) + " " + hmiService.getText(67002);
            }
        }
        else {
            s2 = "--";
        }
        if (n4 == 2 && n5 == 2) {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(0);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(text + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(0);
        }
        else if (n4 == 3 && n5 == 3) {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(text2 + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(1);
        }
        else if (n4 == 2 && n5 == 3) {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(text2 + " " + s2);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(1);
        }
        else if (n4 == 3 && n5 == 2) {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(text2 + " " + s);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(1);
        }
        else if (n4 == 2) {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(0);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(text + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(0);
        }
        else if (n5 == 2) {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(0);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(text + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(0);
        }
        else if (n4 == 3) {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(text2 + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(1);
        }
        else if (n5 == 3) {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(text2 + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(1);
        }
        else {
            this.carMenus.modelBank.carSystemSiaTr2Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr2Label.setText(s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtInspectionTypeChoice.setValue(1);
        }
    }

    private void setSIAOilChangeDataExtended(final int n, final long n2, final long n3, final int n4, final int n5) {
        final HMIService hmiService = Framework.getHMIService();
        final String text = hmiService.getText(67000);
        final String text2 = hmiService.getText(67001);
        String s;
        if (n4 == 2 || n4 == 3) {
            if (n == 0) {
                s = Long.toString(n2) + " km";
            }
            else {
                s = Long.toString(n2) + " mi";
            }
        }
        else {
            s = "--";
        }
        String s2;
        if (n5 == 2 || n5 == 3) {
            if (n3 != 1L) {
                s2 = Long.toString(n3) + " " + hmiService.getText(67003);
            }
            else {
                s2 = Long.toString(n3) + " " + hmiService.getText(67002);
            }
        }
        else {
            s2 = "--";
        }
        if (n4 == 2 && n5 == 2) {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(0);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(text + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(0);
        }
        else if (n4 == 3 && n5 == 3) {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(text2 + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(1);
        }
        else if (n4 == 2 && n5 == 3) {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(text2 + " " + s2);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(1);
        }
        else if (n4 == 3 && n5 == 2) {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(text2 + " " + s);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(1);
        }
        else if (n4 == 2) {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(0);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(text + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(0);
        }
        else if (n5 == 2) {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(0);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(text + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(0);
        }
        else if (n4 == 3) {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(text2 + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(1);
        }
        else if (n5 == 3) {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(text2 + " " + s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(1);
        }
        else {
            this.carMenus.modelBank.carSystemSiaTr1Choice.setValue(1);
            this.carMenus.modelBank.carSystemSiaTr1Label.setText(s + " / " + s2);
            this.carMenus.modelBank.carSystemSiaExtOilChangeTypeChoice.setValue(1);
        }
    }

    public void updateSIAServiceData(SServiceInformation sServiceInformation, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateSIAServiceData");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393833, (Object)sServiceInformation);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
        this.lastSIAServiceData = sServiceInformation;
        this.updateSIAServiceData();
    }

    private void updateSIAServiceData() {
        if (this.lastSIAServiceData == null) {
            return;
        }
        if (!this.siaTypeExtended) {
            int n = this.lastSIAServiceData.getStatusServiceDistance();
            int n2 = this.lastSIAServiceData.getStatusServiceTime();
            if (n == 1 && n2 == 1) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)4);
            } else if (n == 3 && n2 == 3) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)1);
            } else if (n == 2 && n2 == 3) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)2);
            } else if (n == 3 && n2 == 2) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)3);
            } else if (n == 2 && n2 == 2) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)0);
            } else if (n == 3) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)1);
            } else if (n2 == 3) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)1);
            } else if (n == 2) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)0);
            } else if (n2 == 2) {
                this.carMenus.modelBank.carSIAChoice.setValue((int)0);
            } else {
                this.carMenus.modelBank.carSIAChoice.setValue((int)1);
            }
            this.setSIAData((int)this.lastSIAServiceData.getDistanceUnit(), (long)this.lastSIAServiceData.getServiceDistance(), (long)this.lastSIAServiceData.getServiceTime(), (int)n, (int)n2);
        } else {
            int n = this.lastSIAServiceData.getStatusServiceDistance();
            int n3 = this.lastSIAServiceData.getStatusServiceTime();
            if (n == 1 && n3 == 1) {
                this.validExtendedSIAServiceData = false;
                this.carMenus.modelBank.carSystemSiaExtHideServiceChoice.setValue((int)1);
            } else {
                this.validExtendedSIAServiceData = true;
                this.carMenus.modelBank.carSystemSiaExtHideServiceChoice.setValue((int)0);
                this.setSIAInspectionDataExtended((int)this.lastSIAServiceData.getDistanceUnit(), (long)this.lastSIAServiceData.getServiceDistance(), (long)this.lastSIAServiceData.getServiceTime(), (int)n, (int)n3);
            }
            if (this.validExtendedSIAOilInspectionData || this.validExtendedSIAServiceData) {
                this.carMenus.modelBank.carSystemSiaDataAvailableChoice.setValue((int)1);
            } else {
                this.carMenus.modelBank.carSystemSiaDataAvailableChoice.setValue((int)0);
            }
        }
    }

    public void updateSIAOilInspection(SOilInspectionService sOilInspectionService, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateSIAOilInspection");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393834, (Object)sOilInspectionService);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
        this.lastSOilInspectionService = sOilInspectionService;
        this.updateSIAOilInspection();
    }

    private void updateSIAOilInspection() {
        if (this.lastSOilInspectionService == null) {
            return;
        }
        int n = this.lastSOilInspectionService.getOilInspectionStatus();
        int n2 = this.lastSOilInspectionService.getOilTimeInspectionStatus();
        if (n == 1 && n2 == 1) {
            this.validExtendedSIAOilInspectionData = false;
            this.carMenus.modelBank.carSystemSiaExtHideOilChoice.setValue((int)1);
        } else {
            this.validExtendedSIAOilInspectionData = true;
            this.carMenus.modelBank.carSystemSiaExtHideOilChoice.setValue((int)0);
            this.setSIAOilChangeDataExtended((int)this.lastSOilInspectionService.getOilDistanceInspectioUnit(), (long)this.lastSOilInspectionService.getOilDistanceInspection(), (long)this.lastSOilInspectionService.getOilTimeInspection(), (int)n, (int)n2);
        }
        if (this.validExtendedSIAOilInspectionData || this.validExtendedSIAServiceData) {
            this.carMenus.modelBank.carSystemSiaDataAvailableChoice.setValue((int)1);
        } else {
            this.carMenus.modelBank.carSystemSiaDataAvailableChoice.setValue((int)0);
        }
    }

    public void updateClockDate(SClockDate sClockDate, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateClockDate");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393835, (Object)sClockDate);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateClockTime(SClockTime sClockTime, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateClockTime");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393836, (Object)sClockTime);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateClockSource(SClockModus sClockModus, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateClockSource");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393837, (Object)sClockModus);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateBCDisplay(SBordComputerDisplayData sBordComputerDisplayData, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateBCDisplay");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393838, (Object)sBordComputerDisplayData);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
        this.carMenus.modelBank.carSystemInstrComp1AvgConsumptionChoice.setValue((int)(sBordComputerDisplayData.isAverageConsumption1() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp1AvgSpeedChoice.setValue((int)(sBordComputerDisplayData.isAverageSpeed1() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp1ConsumptionChoice.setValue((int)(sBordComputerDisplayData.isActualConsumption1() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp1DrvTimeChoice.setValue((int)(sBordComputerDisplayData.isDrivingTime1() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp1RangeChoice.setValue((int)(sBordComputerDisplayData.isCruisingRange1() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp1DrivingRouteChoice.setValue((int)(sBordComputerDisplayData.isDisplayDistance1() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp2AvgConsumptionChoice.setValue((int)(sBordComputerDisplayData.isAverageConsumption2() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp2AvgSpeedChoice.setValue((int)(sBordComputerDisplayData.isAverageSpeed2() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp2ConsumptionChoice.setValue((int)(sBordComputerDisplayData.isActualConsumption1() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp2DrvTimeChoice.setValue((int)(sBordComputerDisplayData.isDrivingTime2() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp2RangeChoice.setValue((int)(sBordComputerDisplayData.isCruisingRange1() ? 1 : 0));
        this.carMenus.modelBank.carSystemInstrComp2DrivingRouteChoice.setValue((int)(sBordComputerDisplayData.isDisplayDistance2() ? 1 : 0));
        this.sBordComputerDisplayData.bCLevel = sBordComputerDisplayData.bCLevel;
        this.sBordComputerDisplayData.displayDigSpeed = sBordComputerDisplayData.displayDigSpeed;
        this.sBordComputerDisplayData.displayOilTemp = sBordComputerDisplayData.displayOilTemp;
        this.sBordComputerDisplayData.displayStopWatch = sBordComputerDisplayData.displayStopWatch;
    }

    public void updateBCWarningVelocity(SBCWarningSpeed sBCWarningSpeed, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateBCWarningVelocity");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393839, (Object)sBCWarningSpeed);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
        switch (sBCWarningSpeed.getSpeedWarningUnit()) {
            case 0: {
                if (this.currentSpeedUnit != 1) {
                    this.currentSpeedUnit = 1;
                    this.setUnitDependants();
                }
                break;
            }
            case 1: {
                if (this.currentSpeedUnit != 2) {
                    this.currentSpeedUnit = 2;
                    this.setUnitDependants();
                }
                break;
            }
            default:
        }
        this.carMenus.modelBank.carSystemInstrMainSpeedWarningChoice.setValue((int)(sBCWarningSpeed.speedWarningState ? 1 : 0));
        if (sBCWarningSpeed.speedWarningState) {
            this.carMenus.modelBank.carSystemInstrVLevelRange.setValue((int)sBCWarningSpeed.getSpeedWarning());
            this.carMenus.modelBank.carSystemINstrVLevelShowMetricsChoice.setValue((int)1);
        } else {
            this.carMenus.modelBank.carSystemInstrVLevelRange.setValue((int)this.lowestWarningSpeed);
            this.carMenus.modelBank.carSystemINstrVLevelShowMetricsChoice.setValue((int)0);
        }
        this.sBCWarningSpeed.speedWarningUnit = sBCWarningSpeed.getSpeedWarningUnit();
        this.carMenus.modelBank.carSystemInstrVLevelCurrentValueLabel.setText((String)Integer.toString((int)sBCWarningSpeed.getSpeedWarning()));
        if (sBCWarningSpeed.getSpeedWarningUnit() == 0 && this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().getUnit() == 1 || sBCWarningSpeed.getSpeedWarningUnit() == 1 && this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().getUnit() == 2) {
            if (sBCWarningSpeed.speedWarningState) {
                this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().setValue((float)((float)sBCWarningSpeed.getSpeedWarning()));
            } else {
                this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().setValue((float)0.0f);
            }
            this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.setMetric((Metrics)this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric());
        } else if (sBCWarningSpeed.speedWarningState) {
            this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.setMetric((Metrics)new Speed((float)((float)sBCWarningSpeed.getSpeedWarning()), (int)(sBCWarningSpeed.getSpeedWarningUnit() == 0 ? 1 : 2)));
            this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().setUseInstanceUnit((boolean)true);
        } else {
            this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.setMetric((Metrics)new Speed((float)0.0f, (int)(sBCWarningSpeed.getSpeedWarningUnit() == 0 ? 1 : 2)));
            this.carMenus.modelBank.carSystemCombiInstrVLevelMetrics.getMetric().setUseInstanceUnit((boolean)true);
        }
    }

    public void updateShiftUpIndicationStatus(boolean bl, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateShiftUpIndicationStatus");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393840, (boolean)bl);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
        this.carMenus.modelBank.carSystemInstrGearRecommChoice.setValue((int)(bl ? 1 : 0));
    }

    public void updateLanguage(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updateLanguage");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393841, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateTemperatureUnit(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updateTemperatureUnit");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393842, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateDistanceUnit(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updateDistanceUnit");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393843, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateDistanceSpeedUnit(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updateDistanceSpeedUnit");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393844, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updatePressureUnit(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updatePressureUnit");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393845, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateVolumeUnit(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updateVolumeUnit");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393846, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateConsumptionUnit(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updateConsumptionUnit");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393847, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateClockFormat(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updateClockFormat");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393848, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateDateFormat(int n, int n2) {
        if (DEBUG) {
            System.out.println((String)"#####  updateDateFormat");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393849, (long)((long)n));
        if (n2 != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateBCCapabilities(SBCCapabilities sBCCapabilities, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateBCCapabilities");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393850, (Object)sBCCapabilities);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
        this.lastSBCCapabilities = sBCCapabilities;
        this.updateBCMenuEntryStates();
    }

    private void updateBCMenuEntryStates() {
        if (this.lastSBCCapabilities == null) {
            return;
        }
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrMainComp1AvailableChoice, (int)this.lastSBCCapabilities.getBCMenue1());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrMainComp2AvailableChoice, (int)this.lastSBCCapabilities.getBCMenue2());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrMainVLevelAvailableChoice, (int)this.lastSBCCapabilities.getSpeedWarning());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrMainSpeedWarningAvailableChoice, (int)this.lastSBCCapabilities.getSpeedWarning());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrMainGearAvailableChoice, (int)this.lastSBCCapabilities.getShiftUpIndication());
        int[] nArray = new int[]{this.lastSBCCapabilities.getBCMenue1(), this.lastSBCCapabilities.getBCMenue2(), this.lastSBCCapabilities.getSpeedWarning(), this.lastSBCCapabilities.getShiftUpIndication()};
        CarMenus.setMenuAvailableStateExtended((ChoiceModelApp)this.carMenus.modelBank.carSystemMainEntryAvailableCombiChoice, nArray, availableConstants, (int)this.carMenus.carViewOptionInstrCluster);
    }

    public void updateSIACapabilities(SSIACapabilities sSIACapabilities, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateSIACapabilities");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393851, (Object)sSIACapabilities);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
        this.siaTypeExtended = sSIACapabilities.isSIAType();
        this.carMenus.modelBank.carSystemSiaExtendedChoice.setValue((int)(this.siaTypeExtended ? 1 : 0));
        this.lastSSIACapabilities = sSIACapabilities;
        this.updateSIAMenuEntryStates();
    }

    private void updateSIAMenuEntryStates() {
        if (this.lastSSIACapabilities == null) {
            return;
        }
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemSiaOilIntervalResetAvailableChoice, (int)this.lastSSIACapabilities.getOilReset());
        int[] nArray = new int[]{this.lastSSIACapabilities.getOilDistance(), this.lastSSIACapabilities.getOilTime(), this.lastSSIACapabilities.getServiceDistance(), this.lastSSIACapabilities.getServiceTime(), this.lastSSIACapabilities.getOilReset()};
        CarMenus.setMenuAvailableStateExtended((ChoiceModelApp)this.carMenus.modelBank.carSystemMainEntryAvailableSiaChoice, nArray, availableConstants, (int)this.carMenus.carViewOptionSIA);
    }

    public void updateSettingsCapabilites(SSettingsCapabilities sSettingsCapabilities, int n) {
        if (DEBUG) {
            System.out.println((String)"#####  updateSettingsCapabilites");
        }
        this.carMenus.lcDSICombi.log((int)1000000, (int)393852, (Object)sSettingsCapabilities);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
    }

    public void updateBCDisplayMenueCapabilities(SBCMenueDisplayCapabilities sBCMenueDisplayCapabilities, int n) {
        this.carMenus.lcDSICombi.log((int)1000000, (int)393853, (Object)sBCMenueDisplayCapabilities);
        if (n != 1) {
            this.carMenus.lcDSICombi.log((int)1000000, (int)393301);
            return;
        }
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp1ConsumptionAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getActualConsumption1());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp1AvgConsumptionAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getAverageConsumption1());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp1AvgSpeedAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getAverageSpeed1());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp1RangeAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getCruisingRange1());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp1DrivingRouteAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getDisplayDistance1());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp1DrvTimeAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getDrivingTime1());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp2ConsumptionAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getActualConsumption2());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp2AvgConsumptionAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getAverageConsumption2());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp2AvgSpeedAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getAverageSpeed2());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp2RangeAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getCruisingRange2());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp2DrivingRouteAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getDisplayDistance2());
        this.setCapabilityState((ChoiceModelApp)this.carMenus.modelBank.carSystemInstrComp2DrvTimeAvailableChoiceChoice, (int)sBCMenueDisplayCapabilities.getDrivingTime2());
    }

    public void updateBCLangauge(String string, int n) {
    }

    public void updateClockDateByUserIsChanged(boolean bl, int n) {
    }

    void updateMenuEntryStates() {
        this.carMenus.logChannel.log((int)1000000, (int)393854);
        this.updateBCMenuEntryStates();
        this.updateSIAMenuEntryStates();
    }
}

