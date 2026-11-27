/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIServicePopin;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.MetricsListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.MetricsModelApp;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Temperature;
import de.audi.atip.power.PowerManager;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.car.app.CarMenus;
import de.audi.tghu.car.app.RangeModelWatcherTimer;
import java.util.Calendar;
import java.util.Date;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carclimate.ACAirVolume;
import org.dsi.ifc.carclimate.ACCapabilities;
import org.dsi.ifc.carclimate.ACConfiguration;
import org.dsi.ifc.carclimate.ACDistributionCapabilities;
import org.dsi.ifc.carclimate.ACPopupRequest;
import org.dsi.ifc.carclimate.ACSetupInfo;
import org.dsi.ifc.carclimate.ACTempMetric;
import org.dsi.ifc.carclimate.AUXHeaterCapabilities;
import org.dsi.ifc.carclimate.AUXTimer;
import org.dsi.ifc.carclimate.DSICarClimateListener;
import org.dsi.ifc.carclimate.SEATCapabilities;
import de.audi.atip.metrics.Metrics;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.navi.app.command.HandleClockAdjustedCommand;

public class ClimateProcessor
implements ChoiceListener,
RangeListener,
DSICarClimateListener,
MetricsListener,
TimerListener {
    private static final boolean DEBUG = false;
    static boolean SIMULATION = true;
    boolean ignoreClimatePopups;
    boolean ignoreClimatePopins = false;
    private static final float TEMPERATURE_FIRST_CELSIUS = 15.5f;
    private static final float TEMPERATURE_STEP_CELSIUS = 0.5f;
    private static final float TEMPERATURE_FIRST_FAHRENHEIT = 59.0f;
    private static final float TEMPERATURE_STEP_FAHRENHEIT = 1.0f;
    private float tempStart;
    private float tempStartRear;
    private float tempStep;
    private float tempStepRear;
    private int steps;
    private int stepsRear;
    private int currentTemperatureUnit;
    private int currentTemperatureUnitRear;
    PowerManager powerManager;
    CarMenus carMenus;
    short[] attributes = new short[]{7, 45, 2, 31, 23, 1, 44, 22, 12, 13, 14, 15, 8, 9, 10, 11, 3, 4, 5, 6, 32, 33, 34, 35, 36, 37, 38, 39, 17, 16, 19, 18, 43, 20, 21, 24, 26, 27, 29, 30, 25, 40, 41, 42};
    private RangeModelWatcherTimer rangeModelWatcherTimer = new RangeModelWatcherTimer();
    private static int[] availableConstants = new int[]{0, 1, 2};
    private boolean lhdVehicle = true;
    int lastShownClimatePopup;
    int zones;
    private PopinZoneSM popinZoneSMLeft;
    private PopinZoneSM popinZoneSMRight;
    private PopinZoneSM popinZoneSMRearLeft;
    private PopinZoneSM popinZoneSMRearRight;
    private int zoneVL = 0;
    private int zoneVR = 0;
    private int zoneHL = 0;
    private int zoneHR = 0;
    private int lastRequestedVL = 0;
    private int lastRequestedVR = 0;
    private int lastRequestedHL = 0;
    private int lastRequestedHR = 0;
    private boolean timer1Set;
    private boolean timer2Set;
    private boolean timer3Set;
    private Timer auxTimer1Expired;
    private Timer auxTimer2Expired;
    private Timer auxTimer3Expired;
    private String auxTimer1ExpiredName = "auxT1";
    private String auxTimer2ExpiredName = "auxT2";
    private String auxTimer3ExpiredName = "auxT3";
    private MetricsModelApp acTemperatureMetrics;
    private ChoiceModelApp acTemperatureStatusChoice;
    private boolean temperatureInStatusBar;
    private boolean isB8Q5;
    private boolean isB8Q5CombinedClimate;
    private boolean isD3;
    private boolean mostOn = true;
    private final boolean acRcPopupEnabled = true;
    static CarMenus carMenusInstance;
    private boolean temperatureInStatusBarInitialized;
    private Calendar auxTimerCalendar = Calendar.getInstance();
    short lastFrontLeftAttribute;
    short lastFrontRightAttribute;
    short lastRearLeftAttribute;
    short lastRearRightAttribute;
    private static final int POPUP_ACTION_SHOW = 1;
    private static final int POPUP_ACTION_CANCEL = 2;
    private static final int POPUP_ACTION_QUEUE = 3;
    private Calendar calendar = Calendar.getInstance();
    private ACCapabilities lastACCapabilities = new ACCapabilities(1, 1, 1, 1, 1, 1, 1, 1, new ACDistributionCapabilities(), new ACDistributionCapabilities(), 1, 1);
    private AUXHeaterCapabilities lastAUXHeaterCapabilities;
    private Calendar responseCalendar = Calendar.getInstance();
    private int queuedZoneVL = 0;
    private int queuedZoneVR = 0;
    private int queuedZoneHL = 0;
    private int queuedZoneHR = 0;
    private boolean climateOn;
    private Calendar auxTimerExpiredCalendar = Calendar.getInstance();

    public void setDSIValue(int n) {
        ClimateProcessor.airCondTest(n);
    }

    public static void airCondTest(int n) {
        System.out.println("carAirConditionSKAvailableChoice.setValue " + n);
        ClimateProcessor.carMenusInstance.modelBank.carAirConditionSKAvailableChoice.setValue(n);
        ClimateProcessor.carMenusInstance.modelBank.carSystemMainEntryAvailableAccChoice.setStatus(n);
        ClimateProcessor.carMenusInstance.modelBank.carSystemMainEntryAvailableAccChoice.setValue(1);
    }

    public ClimateProcessor(CarMenus carMenus) {
        this.carMenus = carMenus;
        this.createClimateListener();
        this.powerManager = Framework.getPowerManager();
        if (carMenus.carCodingOptionVehicleModelLine == 4 || carMenus.carCodingOptionVehicleModelLine == 3) {
            carMenus.logChannel.log(1000000, "ClimateProcessor: isB8Q5 = TRUE");
            this.isB8Q5 = true;
        } else {
            carMenus.logChannel.log(1000000, "ClimateProcessor: isB8Q5 = FALSE");
        }
        if (carMenus.carCodingOptionVehicleModelLine == 0) {
            this.isD3 = true;
        }
        this.mostOn = Framework.getSysApp().getModelBank().mostStatusChoice.getValue() == 0;
        if (this.isD3) {
            carMenus.modelBank.popinAirDistributionQ7ModeChoice.setValue(1);
            carMenus.logChannel.log(1000000, "ClimateProcessor: isD3 = TRUE --> expecting D3 Fond");
        } else {
            carMenus.modelBank.popinAirDistributionQ7ModeChoice.setValue(0);
            carMenus.logChannel.log(1000000, "ClimateProcessor: isD3 = FALSE --> expecting Q7 Fond");
        }
        this.lhdVehicle = carMenus.carCodingOptionSteeringWheelDerivat == 0;
        this.auxTimer1Expired = new Timer(this.auxTimer1ExpiredName, 10000L, true, this);
        this.auxTimer2Expired = new Timer(this.auxTimer2ExpiredName, 20000L, true, this);
        this.auxTimer3Expired = new Timer(this.auxTimer3ExpiredName, 30000L, true, this);
        carMenus.modelBank.acSeatheaterFSRange.setLimits(0, 6, 1, 3);
        carMenus.modelBank.acSeatheaterFSRange.setRangeListener(this);
        carMenus.modelBank.acSeatheaterBFSRange.setLimits(0, 6, 1, 3);
        carMenus.modelBank.acSeatheaterBFSRange.setRangeListener(this);
        carMenus.modelBank.acSeatheaterFSFondRange.setLimits(0, 6, 1, 3);
        carMenus.modelBank.acSeatheaterFSFondRange.setRangeListener(this);
        carMenus.modelBank.acSeatheaterBFSFondRange.setLimits(0, 6, 1, 3);
        carMenus.modelBank.acSeatheaterBFSFondRange.setRangeListener(this);
        carMenus.modelBank.acSeatventilationFSRange.setLimits(0, 6, 1, 3);
        carMenus.modelBank.acSeatventilationFSRange.setRangeListener(this);
        carMenus.modelBank.acSeatventilationBFSRange.setLimits(0, 6, 1, 3);
        carMenus.modelBank.acSeatventilationBFSRange.setRangeListener(this);
        carMenus.modelBank.acSeatventilationFSFondRange.setLimits(0, 6, 1, 3);
        carMenus.modelBank.acSeatventilationFSFondRange.setRangeListener(this);
        carMenus.modelBank.acSeatventilationBFSFondRange.setLimits(0, 6, 1, 3);
        carMenus.modelBank.acSeatventilationBFSFondRange.setRangeListener(this);
        carMenus.modelBank.acSeatHeaterVentilationBFSRange.setLimits(-6, 6, 1, 0);
        carMenus.modelBank.acSeatHeaterVentilationBFSRange.setRangeListener(this);
        carMenus.modelBank.acSeatHeaterVentilationBFSFondRange.setLimits(-6, 6, 1, 0);
        carMenus.modelBank.acSeatHeaterVentilationBFSFondRange.setRangeListener(this);
        carMenus.modelBank.acSeatHeaterVentilationFSRange.setLimits(-6, 6, 1, 0);
        carMenus.modelBank.acSeatHeaterVentilationFSRange.setRangeListener(this);
        carMenus.modelBank.acSeatHeaterVentilationFSFondRange.setLimits(-6, 6, 1, 0);
        carMenus.modelBank.acSeatHeaterVentilationFSFondRange.setRangeListener(this);
        this.initStatusBar();
        this.initUnitDependants();
        carMenus.modelBank.acTempFSRange.setRangeListener(this);
        carMenus.modelBank.acTempBFSRange.setRangeListener(this);
        carMenus.modelBank.acTempFSFondRange.setRangeListener(this);
        carMenus.modelBank.acTempBFSFondRange.setRangeListener(this);
        carMenus.modelBank.acAirflowFSRange.setLimits(1, 12, 1, 6);
        carMenus.modelBank.acAirflowFSRange.setRangeListener(this);
        carMenus.modelBank.acAirflowFSRange.setValue(1);
        carMenus.modelBank.acAirflowBFSRange.setLimits(1, 12, 1, 6);
        carMenus.modelBank.acAirflowBFSRange.setRangeListener(this);
        carMenus.modelBank.acAirflowBFSRange.setValue(1);
        carMenus.modelBank.acAirflowFSFondRange.setLimits(1, 12, 1, 6);
        carMenus.modelBank.acAirflowFSFondRange.setRangeListener(this);
        carMenus.modelBank.acAirflowFSFondRange.setValue(1);
        carMenus.modelBank.acAirflowBFSFondRange.setLimits(1, 12, 1, 6);
        carMenus.modelBank.acAirflowBFSFondRange.setRangeListener(this);
        carMenus.modelBank.acAirflowBFSFondRange.setValue(1);
        carMenus.modelBank.acAirDistributionFSChoice.setChoiceListener(this);
        carMenus.modelBank.acAirDistributionBFSChoice.setChoiceListener(this);
        carMenus.modelBank.acAirDistributionFSFondChoice.setChoiceListener(this);
        carMenus.modelBank.acAirDistributionBFSFondChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainAddHeaterChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainAirCirculationChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainAuxHeatingChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainEconChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainOptimeChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainSolarChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainSynchronistationChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainTimerStatusChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMainVentilationChoice.setChoiceListener(this);
        carMenus.modelBank.carACSetupEkbtMittelRange.setLimits(0, 12, 2);
        carMenus.modelBank.carACSetupEkbtMittelRange.setRangeListener(this);
        carMenus.modelBank.carACSetupEkbtMittelRange.setRangeListener(this);
        carMenus.modelBank.hidePopupButton.setButtonListener(this);
        carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.setMetricsListener(this);
        carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.setMetricsListener(this);
        carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.setMetricsListener(this);
        carMenus.modelBank.carAcFondOperationButton.setButtonListener(this);
        carMenus.modelBank.carAirConditionSKAvailableChoice.setValue((carMenus.carViewOptionAirCond & 1) != 0 ? 1 : 0);
        carMenus.modelBank.airconditionSoftkeyAvailableChoice.setValue((carMenus.carViewOptionAirCond & 1) != 0 ? 1 : 0);
        carMenus.modelBank.airconditionSoftkeyAvailableChoice.setStatus(0);
        carMenus.modelBank.acSystemMainEntryAvailableAircirculationChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableAuxHeaterChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableSyncModeChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableFondChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableMiddleExhaustionChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableAuxVentilationChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableOperationTimeChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableTimerStateChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableTimer1Choice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableTimer2Choice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableTimer3Choice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableSolarChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableHeaterChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableIndirectAirVentilationChoice.setValue(0);
        carMenus.modelBank.acSystemMainEntryAvailableQuickheaterChoice.setValue(0);
        this.popinZoneSMLeft = new PopinZoneSM((HMIServicePopin)((Object)carMenus.hmiService), 0, "L", carMenus.lcDSIClimate);
        this.popinZoneSMRight = new PopinZoneSM((HMIServicePopin)((Object)carMenus.hmiService), 0, "R", carMenus.lcDSIClimate);
        this.popinZoneSMRearLeft = new PopinZoneSM((HMIServicePopin)((Object)carMenus.hmiService), 0, "RL", carMenus.lcDSIClimate);
        this.popinZoneSMRearRight = new PopinZoneSM((HMIServicePopin)((Object)carMenus.hmiService), 0, "RR", carMenus.lcDSIClimate);
        carMenus.carRCACButton.setButtonListener(this);
    }

    void initStatusBar() {
        if (!this.temperatureInStatusBarInitialized) {
            if (this.acTemperatureMetrics == null) {
                this.acTemperatureMetrics = Framework.getSysApp().getModelBank().acTemperatureMetrics;
            }
            if (this.acTemperatureStatusChoice == null) {
                this.acTemperatureStatusChoice = Framework.getSysApp().getModelBank().acTemperatureStatusChoice;
            }
            switch (Temperature.getSystemUnit()) {
                case 1: {
                    if (this.temperatureInStatusBar) {
                        this.acTemperatureMetrics.setMetric(new Temperature(15.5f, 1));
                        this.acTemperatureStatusChoice.setValue(1);
                        break;
                    }
                    break;
                }
                case 2: {
                    if (this.temperatureInStatusBar) {
                        this.acTemperatureMetrics.setMetric(new Temperature(59.0f, 2));
                        this.acTemperatureStatusChoice.setValue(1);
                        break;
                    }
                    break;
                }
                default: {
                    if (this.temperatureInStatusBar) {
                        this.acTemperatureMetrics.setMetric(new Temperature(15.5f, 1));
                        this.acTemperatureStatusChoice.setValue(1);
                        break;
                    }
                    break;
                }
            }
        }
        this.temperatureInStatusBarInitialized = true;
    }

    void createClimateListener() {
        if (this.carMenus.dsiCarClimate != null) {
            try {
                this.carMenus.lcDSIClimate.log(1000000, 393217, (Object)this.attributes);
                this.carMenus.dsiCarClimate.setNotification(this.attributes, (DSIListener)this);
                this.carMenus.dsiCarClimate.hmiIsReady(true);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.carMenus.logChannel.log(10000000, 393218);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.carMenus.logChannel.log(10000000, 393219);
                dSIFatalException.printStackTrace();
            }
        } else {
            this.carMenus.logChannel.log(10000000, 393220);
        }
    }

    private void initUnitDependants() {
        switch (Temperature.getSystemUnit()) {
            case 1: {
                this.carMenus.modelBank.acTempFSRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempBFSRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempFSFondRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempBFSFondRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTemperatureFSMetrics.getMetric().setValue(15.5f);
                this.carMenus.modelBank.acTemperatureBFSMetrics.getMetric().setValue(15.5f);
                this.carMenus.modelBank.acTemperatureFSFondMetrics.getMetric().setValue(15.5f);
                this.carMenus.modelBank.acTemperatureBFSFondMetrics.getMetric().setValue(15.5f);
                this.carMenus.modelBank.acTempLimitsChoice.setValue(1);
                this.carMenus.modelBank.acTempLimitBfsChoice.setValue(1);
                this.carMenus.modelBank.acTempLimitsFondChoice.setValue(1);
                this.carMenus.modelBank.acTempLimitBFSFondChoice.setValue(1);
                this.tempStart = 15.5f;
                this.tempStartRear = 15.5f;
                this.tempStep = 0.5f;
                this.tempStepRear = 0.5f;
                this.steps = 26;
                this.stepsRear = 26;
                this.currentTemperatureUnit = 1;
                this.currentTemperatureUnitRear = 1;
                this.acTemperatureMetrics.setMetric(new Temperature(15.5f, 1));
                this.acTemperatureStatusChoice.setValue(1);
                break;
            }
            case 2: {
                this.carMenus.modelBank.acTempFSRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempBFSRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempFSFondRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempBFSFondRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTemperatureFSMetrics.setMetric(new Temperature(59.0f, 2));
                this.carMenus.modelBank.acTemperatureBFSMetrics.setMetric(new Temperature(59.0f, 2));
                this.carMenus.modelBank.acTemperatureFSFondMetrics.setMetric(new Temperature(59.0f, 2));
                this.carMenus.modelBank.acTemperatureBFSFondMetrics.setMetric(new Temperature(59.0f, 2));
                this.carMenus.modelBank.acTempLimitsChoice.setValue(1);
                this.carMenus.modelBank.acTempLimitBfsChoice.setValue(1);
                this.carMenus.modelBank.acTempLimitsFondChoice.setValue(1);
                this.carMenus.modelBank.acTempLimitBFSFondChoice.setValue(1);
                this.tempStart = 59.0f;
                this.tempStartRear = 59.0f;
                this.tempStep = 1.0f;
                this.tempStepRear = 1.0f;
                this.steps = 26;
                this.stepsRear = 26;
                this.currentTemperatureUnit = 2;
                this.currentTemperatureUnitRear = 2;
                this.acTemperatureMetrics.setMetric(new Temperature(59.0f, 2));
                this.acTemperatureStatusChoice.setValue(1);
                break;
            }
            default: {
                this.carMenus.modelBank.acTempFSRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempBFSRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempFSFondRange.setLimits(0, 26, 1, 13);
                this.carMenus.modelBank.acTempBFSFondRange.setLimits(0, 26, 1, 13);
                this.tempStart = 15.5f;
                this.tempStartRear = 15.5f;
                this.tempStep = 0.5f;
                this.tempStepRear = 0.5f;
                this.steps = 26;
                this.stepsRear = 26;
                this.currentTemperatureUnit = 1;
                this.currentTemperatureUnitRear = 1;
                this.acTemperatureMetrics.setMetric(new Temperature(15.5f, 1));
                this.acTemperatureStatusChoice.setValue(1);
            }
        }
    }

    void initClimateTimer() {
        DateMetric dateMetric = (DateMetric) Framework.getSysApp().getClock().getMetric();
        Date date = dateMetric.getDate();
        this.auxTimerCalendar.setTime(date);
        this.auxTimerCalendar.set(this.auxTimerCalendar.get(1), this.auxTimerCalendar.get(2), this.auxTimerCalendar.get(5), 0, 0);
        this.auxTimerCalendar.add(5, 1);
        Date time = this.auxTimerCalendar.getTime();
        this.carMenus.logChannel.log(10000000, 393221, date);
        this.carMenus.logChannel.log(10000000, 393222, time);
        if (!this.timer1Set) {
            ((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric()).setDate(time);
            this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.setMetric((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric());
            setAUXTimerTimer(time, this.auxTimer1Expired);
            this.carMenus.logChannel.log(10000000, 393223);
            setTimer(1, ((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric()).getDate());
        }
        if (!this.timer2Set) {
            ((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric()).setDate(time);
            this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.setMetric((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric());
            setAUXTimerTimer(time, this.auxTimer2Expired);
            this.carMenus.logChannel.log(10000000, 393224);
            setTimer(2, ((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric()).getDate());
        }
        if (!this.timer3Set) {
            ((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric()).setDate(time);
            this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.setMetric((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric());
            setAUXTimerTimer(time, this.auxTimer3Expired);
            this.carMenus.logChannel.log(10000000, 393225);
            setTimer(3, ((DateMetric) this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric()).getDate());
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

    public void unitsChanged() {
    }

    public void mostStateChanged() {
        this.mostOn = Framework.getSysApp().getModelBank().mostStatusChoice.getValue() == 0;
        this.carMenus.logChannel.log(1000000, 393226, this.mostOn);
        this.configureTemperatureInStatusBar();
    }

    private short setNotification(short s, short s2) {
        return 0;
    }

    private short getAttribFrontLeft(int n) {
        switch (n) {
            case 60080: {
                return 8;
            }
            case 60095: {
                return 3;
            }
            case 60098: {
                return 32;
            }
            case 60097: {
                return 36;
            }
            case 60096: {
                return 12;
            }
        }
        return (short)(this.lastRequestedVL != 0 ? this.lastRequestedVL : 0);
    }

    private short getAttribFrontRight(int n) {
        switch (n) {
            case 60103: {
                return 9;
            }
            case 60099: {
                return 4;
            }
            case 60101: {
                return 33;
            }
            case 60100: {
                return 37;
            }
            case 60102: {
                return 13;
            }
        }
        return (short)(this.lastRequestedVR != 0 ? this.lastRequestedVR : 0);
    }

    private short getAttribRearLeft(int n) {
        switch (n) {
            case 60105: {
                return 10;
            }
            case 60113: {
                return 5;
            }
            case 60109: {
                return 34;
            }
            case 60111: {
                return 38;
            }
            case 60107: {
                return 14;
            }
        }
        return (short)(this.lastRequestedHL != 0 ? this.lastRequestedHL : 0);
    }

    private short getattribRearRight(int n) {
        switch (n) {
            case 60104: {
                return 11;
            }
            case 60112: {
                return 6;
            }
            case 60108: {
                return 35;
            }
            case 60110: {
                return 39;
            }
            case 60106: {
                return 15;
            }
        }
        return (short)(this.lastRequestedHR != 0 ? this.lastRequestedHR : 0);
    }

    private void clearNotification(short s) {
    }

    public void itemSelected(int n, int n2, int n3) {
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, 393228, (long)n, (long)n2);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393229, (long)n, (long)n2);
        try {
            switch (n) {
                case 60001: 
                int n4;
                case 60003: {
                    if (n != 60003 && n != 60001) {
                        this.carMenus.logChannel.log(100000000, 393230);
                        return;
                    }
                    n4 = 0;
                    switch (n2) {
                        case 0: {
                            n4 = 1;
                            break;
                        }
                        case 1: {
                            n4 = 2;
                            break;
                        }
                        case 2: {
                            n4 = 3;
                            break;
                        }
                        case 3: {
                            n4 = 4;
                            break;
                        }
                        case 4: {
                            n4 = 5;
                            break;
                        }
                        case 5: {
                            n4 = 6;
                            break;
                        }
                        case 6: {
                            n4 = 7;
                            break;
                        }
                        case 7: {
                            n4 = 0;
                            break;
                        }
                        default:
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393231, (long)n4);
                    this.carMenus.dsiCarClimate.setACAirDistributionFrontLeft(n4);
                    if (SIMULATION) {
                        this.carMenus.modelBank.acAirDistributionFSChoice.setValue(n2);
                    }
                    break;
                }
                case 60059: {
                    this.carMenus.lcDSIClimate.log(1000000, 393234, (long)(n2 == 0 ? 0 : 1));
                    this.carMenus.dsiCarClimate.switchAUXHeater(n2 == 0 ? 0 : 1);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainAddHeaterChoice.setValue(n2);
                    }
                    break;
                }
                case 60060: {
                    this.carMenus.lcDSIClimate.log(1000000, 393235, n2 == 0 ? false : true);
                    this.carMenus.dsiCarClimate.switchACAircirculation(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainAirCirculationChoice.setValue(n2);
                    }
                    break;
                }
                case 60061: {
                    this.carMenus.lcDSIClimate.log(1000000, 393236, n2 == 0 ? false : true);
                    this.carMenus.dsiCarClimate.switchAUXAuxHeater(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainAuxHeatingChoice.setValue(n2);
                    }
                    break;
                }
                case 60062: {
                    this.carMenus.lcDSIClimate.log(1000000, 393237, n2 == 0 ? false : true);
                    this.carMenus.dsiCarClimate.switchACEcon(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainEconChoice.setValue(n2);
                    }
                    break;
                }
                case 60063: {
                    int n5 = -1;
                    switch (n2) {
                        case 0: {
                            n5 = 15;
                            break;
                        }
                        case 1: {
                            n5 = 30;
                            break;
                        }
                        case 2: {
                            n5 = 45;
                            break;
                        }
                        case 3: {
                            n5 = 60;
                            break;
                        }
                        default:
                    }
                    if (n5 != -1) {
                        this.carMenus.lcDSIClimate.log(1000000, 393238, (long)n5);
                        this.carMenus.dsiCarClimate.setAUXOperationTime(n5);
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainOptimeChoice.setValue(n2);
                    }
                    break;
                }
                case 60064: {
                    this.carMenus.lcDSIClimate.log(1000000, 393239, n2 == 0 ? false : true);
                    this.carMenus.dsiCarClimate.switchACSolar(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainSolarChoice.setValue(n2);
                    }
                    break;
                }
                case 60065: {
                    this.carMenus.lcDSIClimate.log(1000000, 393240, n2 == 0 ? 0L : 1L);
                    this.carMenus.dsiCarClimate.setACSyncMode(n2 == 0 ? 0 : 1);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainSynchronistationChoice.setValue(n2);
                    }
                    break;
                }
                case 60069: {
                    switch (n2) {
                        case 0: {
                            this.carMenus.lcDSIClimate.log(1000000, 393241);
                            this.carMenus.dsiCarClimate.switchAUXTimerStatus(0);
                            break;
                        }
                        case 1: {
                            this.carMenus.lcDSIClimate.log(1000000, 393242);
                            this.carMenus.dsiCarClimate.switchAUXTimerStatus(1);
                            break;
                        }
                        case 2: {
                            this.carMenus.lcDSIClimate.log(1000000, 393243);
                            this.carMenus.dsiCarClimate.switchAUXTimerStatus(2);
                            break;
                        }
                        case 3: {
                            this.carMenus.lcDSIClimate.log(1000000, 393244);
                            this.carMenus.dsiCarClimate.switchAUXTimerStatus(3);
                            break;
                        }
                        default:
                    }
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainTimerStatusChoice.setValue(n2);
                    }
                    break;
                }
                case 60070: {
                    this.carMenus.lcDSIClimate.log(1000000, 393245, n2 == 0 ? false : true);
                    this.carMenus.dsiCarClimate.switchAUXVentilation(n2 == 0 ? false : true);
                    if (SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMainVentilationChoice.setValue(n2);
                    }
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393246, (long)n, (long)n2);
                    break;
                }
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393247, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393247, (Throwable)dSINonFatalException);
        }
    }

    public void keyTyped(int n) {
    }

    public void keyPressed(int n) {
        switch (n) {
            case 60071: {
                this.carMenus.modelBank.carACSetupEkbtMittelRange.fireEvent(0);
                break;
            }
            case 60341: {
                if (this.lastShownClimatePopup != 0) {
                    this.carMenus.hmiService.removePopup(this.lastShownClimatePopup);
                }
                break;
            }
            case 60072: {
                this.requestFondOperation();
                break;
            }
            case 5: {
                this.activateSyncMode();
                if (this.lhdVehicle) {
                    this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor: RC-AC pressed --> showing climate popup lhd");
                    this.carMenus.hmiService.showPopup(60019);
                    break;
                }
                this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor: RC-AC pressed --> showing climate popup rhd");
                this.carMenus.hmiService.showPopup(60018);
                break;
            }
            default: {
                this.carMenus.logChannel.log(10000, 393248, (long)n);
            }
        }
    }

    private void activateSyncMode() {
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, "ERR: ClimateProcessor.activateSyncMode: no DSI");
            return;
        }
        this.carMenus.logChannel.log(10000000, "ClimateProcessor.activateSyncMode() ...");
        try {
            int n = 1;
            this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor: dsiCarClimate.setACSyncMode() %1", (long)n);
            this.carMenus.dsiCarClimate.setACSyncMode(n);
            if (SIMULATION) {
                this.carMenus.modelBank.carACSetupEkbtMainSynchronistationChoice.setValue(1);
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, "ERR: ClimateProcessor.activateSyncMode: %1", (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, "ERR: ClimateProcessor.activateSyncMode: %1", (Throwable)dSINonFatalException);
        }
    }

    public void keyReleased(int n) {
    }

    public void decrement(final int n, final int n2) {
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, 393249, n, n2);
            return;
        }
        if (n != 60071 && n != 60044 && n != 60042 && n != 60009 && n != 60005) {
            this.carMenus.logChannel.log(100000000, 393250);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393251, n, n2);
        int n3;
        try {
            switch (n) {
                case 60044: {
                    n3 = this.carMenus.modelBank.acTempFSRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393252, n3);
                    this.carMenus.dsiCarClimate.setACTempFrontLeft(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acTempFSRange.setValue(n3);
                        switch (Temperature.getSystemUnit()) {
                            case 1: {
                                this.carMenus.modelBank.acTemperatureFSMetrics.getMetric().setValue(15.5f + n3 * 0.5f);
                                break;
                            }
                            case 2: {
                                ((Temperature)this.carMenus.modelBank.acTemperatureFSMetrics.getMetric()).setValue(59.0f + n3 * 1.0f, 2);
                                break;
                            }
                            default: {
                                this.carMenus.modelBank.acTemperatureFSMetrics.getMetric().setValue(15.5f + n3 * 0.5f);
                                break;
                            }
                        }
                        this.carMenus.modelBank.acTemperatureFSMetrics.setMetric(this.carMenus.modelBank.acTemperatureFSMetrics.getMetric());
                        break;
                    }
                    break;
                }
                case 60042: {
                    n3 = this.carMenus.modelBank.acTempBFSRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393253, n3);
                    this.carMenus.dsiCarClimate.setACTempFrontRight(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acTempBFSRange.setValue(n3);
                        this.carMenus.modelBank.acTemperatureBFSMetrics.getMetric().setValue(15.5f + (float)(n3 * 0.5));
                        this.carMenus.modelBank.acTemperatureBFSMetrics.setMetric(this.carMenus.modelBank.acTemperatureBFSMetrics.getMetric());
                        break;
                    }
                    break;
                }
                case 60009: {
                    n3 = this.carMenus.modelBank.acAirflowFSRange.getValue() - n2;
                    if (n3 < 1) {
                        n3 = 1;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393254, n3);
                    this.carMenus.dsiCarClimate.setACAirVolumeFrontLeft(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acAirflowFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60005: {
                    n3 = this.carMenus.modelBank.acAirflowBFSRange.getValue() - n2;
                    if (n3 < 1) {
                        n3 = 1;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393255, n3);
                    this.carMenus.dsiCarClimate.setACAirVolumeFrontRight(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acAirflowBFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60017: {
                    n3 = this.carMenus.modelBank.acSeatheaterFSRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393256, n3);
                    this.carMenus.dsiCarClimate.setSEATHeaterFrontLeft(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acSeatheaterFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60015: {
                    n3 = this.carMenus.modelBank.acSeatheaterBFSRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393257, n3);
                    this.carMenus.dsiCarClimate.setSEATHeaterFrontRight(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acSeatheaterBFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60021: {
                    n3 = this.carMenus.modelBank.acSeatventilationFSRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393258, n3);
                    this.carMenus.dsiCarClimate.setSEATVentilationFrontLeft(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acSeatventilationFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60019: {
                    n3 = this.carMenus.modelBank.acSeatventilationBFSRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393259, n3);
                    this.carMenus.dsiCarClimate.setSEATVentilationFrontRight(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acSeatventilationBFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60071: {
                    n3 = this.carMenus.modelBank.carACSetupEkbtMittelRange.getValue() - n2;
                    if (n3 < 0) {
                        n3 = 0;
                    }
                    n3 -= 6;
                    this.carMenus.lcDSIClimate.log(1000000, 393260, n3);
                    this.carMenus.dsiCarClimate.setACMiddleExhaustion(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMittelRange.setValue(n3 + 6);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carACSetupEkbtMittelRange, n3 + 6);
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393261, n, n2);
                    break;
                }
            }
        }
        catch (final DSIFatalException ex) {
            this.carMenus.logChannel.log(10000, 393262, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.carMenus.logChannel.log(10000, 393262, ex2);
        }
    }

    public void increment(final int n, final int n2) {
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, 393263, n, n2);
            return;
        }
        if (n != 60071 && n != 60044 && n != 60042 && n != 60009 && n != 60005) {
            this.carMenus.logChannel.log(100000000, 393264);
            return;
        }
        this.carMenus.logChannel.log(10000000, 393265, n, n2);
        int n3;
        try {
            switch (n) {
                case 60044: {
                    n3 = this.carMenus.modelBank.acTempFSRange.getValue() + n2;
                    if (n3 > 26) {
                        n3 = 26;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393252, n3);
                    this.carMenus.dsiCarClimate.setACTempFrontLeft(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acTempFSRange.setValue(n3);
                        switch (Temperature.getSystemUnit()) {
                            case 1: {
                                this.carMenus.modelBank.acTemperatureFSMetrics.getMetric().setValue(15.5f + n3 * 0.5f);
                                break;
                            }
                            case 2: {
                                ((Temperature)this.carMenus.modelBank.acTemperatureFSMetrics.getMetric()).setValue(59.0f + n3 * 1.0f, 2);
                                break;
                            }
                            default: {
                                this.carMenus.modelBank.acTemperatureFSMetrics.getMetric().setValue(15.5f + n3 * 0.5f);
                                break;
                            }
                        }
                        this.carMenus.modelBank.acTemperatureFSMetrics.setMetric(this.carMenus.modelBank.acTemperatureFSMetrics.getMetric());
                        break;
                    }
                    break;
                }
                case 60042: {
                    n3 = this.carMenus.modelBank.acTempBFSRange.getValue() + n2;
                    if (n3 > 26) {
                        n3 = 26;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393253, n3);
                    this.carMenus.dsiCarClimate.setACTempFrontRight(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acTempBFSRange.setValue(n3);
                        this.carMenus.modelBank.acTemperatureBFSMetrics.getMetric().setValue(15.5f + (float)(n3 * 0.5));
                        this.carMenus.modelBank.acTemperatureBFSMetrics.setMetric(this.carMenus.modelBank.acTemperatureBFSMetrics.getMetric());
                        break;
                    }
                    break;
                }
                case 60009: {
                    n3 = this.carMenus.modelBank.acAirflowFSRange.getValue() + n2;
                    if (n3 > 12) {
                        n3 = 12;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393254, n3);
                    this.carMenus.dsiCarClimate.setACAirVolumeFrontLeft(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acAirflowFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60005: {
                    n3 = this.carMenus.modelBank.acAirflowBFSRange.getValue() + n2;
                    if (n3 > 12) {
                        n3 = 12;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393255, n3);
                    this.carMenus.dsiCarClimate.setACAirVolumeFrontRight(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acAirflowBFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60017: {
                    n3 = this.carMenus.modelBank.acSeatheaterFSRange.getValue() + n2;
                    if (n3 > 12) {
                        n3 = 12;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393256, n3);
                    this.carMenus.dsiCarClimate.setSEATHeaterFrontLeft(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acSeatheaterFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60015: {
                    n3 = this.carMenus.modelBank.acSeatheaterBFSRange.getValue() + n2;
                    if (n3 > 12) {
                        n3 = 12;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393257, n3);
                    this.carMenus.dsiCarClimate.setSEATHeaterFrontRight(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acSeatheaterBFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60021: {
                    n3 = this.carMenus.modelBank.acSeatventilationFSRange.getValue() + n2;
                    if (n3 > 12) {
                        n3 = 12;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393258, n3);
                    this.carMenus.dsiCarClimate.setSEATVentilationFrontLeft(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acSeatventilationFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60019: {
                    n3 = this.carMenus.modelBank.acSeatventilationBFSRange.getValue() + n2;
                    if (n3 > 12) {
                        n3 = 12;
                    }
                    this.carMenus.lcDSIClimate.log(1000000, 393259, n3);
                    this.carMenus.dsiCarClimate.setSEATVentilationFrontRight(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.acSeatventilationBFSRange.setValue(n3);
                        break;
                    }
                    break;
                }
                case 60071: {
                    n3 = this.carMenus.modelBank.carACSetupEkbtMittelRange.getValue() + n2;
                    if (n3 > 12) {
                        n3 = 12;
                    }
                    n3 -= 6;
                    this.carMenus.lcDSIClimate.log(1000000, 393260, n3);
                    this.carMenus.dsiCarClimate.setACMiddleExhaustion(n3);
                    if (ClimateProcessor.SIMULATION) {
                        this.carMenus.modelBank.carACSetupEkbtMittelRange.setValue(n3 + 6);
                    }
                    this.rangeModelWatcherTimer.start(this.carMenus.modelBank.carACSetupEkbtMittelRange, n3 + 6);
                    break;
                }
                default: {
                    this.carMenus.logChannel.log(10000, 393266, n, n2);
                    break;
                }
            }
        }
        catch (final DSIFatalException ex) {
            this.carMenus.logChannel.log(10000, 393267, ex);
        }
        catch (final DSINonFatalException ex2) {
            this.carMenus.logChannel.log(10000, 393267, ex2);
        }
    }

    private void requestFondOperation() {
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, 393268);
            return;
        }
        try {
            this.carMenus.dsiCarClimate.requestPopup(0, 0, 2, 2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393269, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393269, (Throwable)dSINonFatalException);
        }
    }

    public void popupVisible(int n) {
        this.carMenus.logChannel.log(10000000, 393270, (long)n);
        this.popinZoneSMLeft.popinVisible(n);
        this.popinZoneSMRight.popinVisible(n);
        this.popinZoneSMRearLeft.popinVisible(n);
        this.popinZoneSMRearRight.popinVisible(n);
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
        this.carMenus.logChannel.log(10000000, 393271, (long)n);
        int n2 = 0;
        int n3 = 0;
        int n4 = 0;
        int n5 = 0;
        boolean bl = false;
        if (n == this.popinZoneSMLeft.currentPopinId) {
            short s = this.getAttribFrontLeft(n);
            if (s == 3) {
                this.carMenus.lcDSIClimate.log(1000000, 393272);
            } else {
                this.clearNotification(s);
            }
            this.lastFrontLeftAttribute = 0;
            this.popinZoneSMLeft.popinRemoved(n);
            n2 = this.zoneVL;
            this.zoneVL = 0;
            bl = true;
            if (n2 != 0) {
                n3 = this.zoneVR;
                this.zoneVR = 0;
                this.carMenus.lcDSIClimate.log(1000000, 393273);
            }
        } else if (n == this.popinZoneSMRight.currentPopinId) {
            this.clearNotification(this.getAttribFrontRight(n));
            this.lastFrontRightAttribute = 0;
            this.popinZoneSMRight.popinRemoved(n);
            n3 = this.zoneVR;
            this.zoneVR = 0;
            bl = true;
            if (n3 != 0) {
                n2 = this.zoneVL;
                this.zoneVL = 0;
                this.carMenus.lcDSIClimate.log(1000000, 393274);
            }
        } else if (n == this.popinZoneSMRearLeft.currentPopinId) {
            this.clearNotification(this.getAttribRearLeft(n));
            this.lastRearLeftAttribute = 0;
            this.popinZoneSMRearLeft.popinRemoved(n);
            n4 = this.zoneHL;
            this.zoneHL = 0;
            bl = true;
            if (n4 != 0) {
                n5 = this.zoneHR;
                this.zoneHR = 0;
                this.carMenus.lcDSIClimate.log(1000000, 393275);
            }
        } else if (n == this.popinZoneSMRearRight.currentPopinId) {
            this.clearNotification(this.getattribRearRight(n));
            this.lastRearRightAttribute = 0;
            this.popinZoneSMRearRight.popinRemoved(n);
            n5 = this.zoneHR;
            this.zoneHR = 0;
            bl = true;
            if (n5 != 0) {
                n4 = this.zoneHL;
                this.zoneHL = 0;
                this.carMenus.lcDSIClimate.log(1000000, 393276);
            }
        }
        if (n2 != 0 || n3 != 0 || n4 != 0 || n5 != 0) {
            this.sendPopinCancelState(n2, n3, n4, n5, true);
        }
        if (bl && this.zoneVL == 0 && this.zoneVR == 0 && this.zoneHL == 0 && this.zoneHR == 0) {
            this.carMenus.logChannel.log(10000000, 393277);
            this.powerManager.setExtendedPowerState(103);
        }
    }

    private void popupAction(int n, int n2) {
        int n3 = 0;
        int n4 = 0;
        int n5 = 0;
        int n6 = 0;
        int n7 = 0;
        int n8 = 0;
        switch (n) {
            case 60002: {
                n7 = 1;
                n8 = this.lhdVehicle ? 1 : 2;
                if (this.lhdVehicle) {
                    n3 = 1;
                    break;
                }
                n4 = 1;
                break;
            }
            case 60001: {
                n7 = 1;
                n8 = this.lhdVehicle ? 2 : 1;
                if (this.lhdVehicle) {
                    n4 = 1;
                    break;
                }
                n3 = 1;
                break;
            }
            case 60010: {
                n7 = 2;
                n8 = this.lhdVehicle ? 1 : 2;
                if (this.lhdVehicle) {
                    n3 = 2;
                    break;
                }
                n4 = 2;
                break;
            }
            case 60009: {
                n7 = 2;
                n8 = this.lhdVehicle ? 2 : 1;
                if (this.lhdVehicle) {
                    n4 = 2;
                    break;
                }
                n3 = 2;
                break;
            }
            case 60006: {
                n7 = 3;
                n8 = this.lhdVehicle ? 1 : 2;
                if (this.lhdVehicle) {
                    n3 = 3;
                    break;
                }
                n4 = 3;
                break;
            }
            case 60005: {
                n7 = 3;
                n8 = this.lhdVehicle ? 2 : 1;
                if (this.lhdVehicle) {
                    n4 = 3;
                    break;
                }
                n3 = 3;
                break;
            }
            case 60008: {
                n7 = 4;
                n8 = this.lhdVehicle ? 1 : 2;
                if (this.lhdVehicle) {
                    n3 = 4;
                    break;
                }
                n4 = 4;
                break;
            }
            case 60007: {
                n7 = 4;
                n8 = this.lhdVehicle ? 2 : 1;
                if (this.lhdVehicle) {
                    n4 = 4;
                    break;
                }
                n3 = 4;
                break;
            }
            case 60004: {
                n7 = 5;
                n8 = this.lhdVehicle ? 1 : 2;
                if (this.lhdVehicle) {
                    n3 = 5;
                    break;
                }
                n4 = 5;
                break;
            }
            case 60003: {
                n7 = 5;
                n8 = this.lhdVehicle ? 2 : 1;
                if (this.lhdVehicle) {
                    n4 = 5;
                    break;
                }
                n3 = 5;
                break;
            }
            case 60011: {
                n7 = 6;
                n8 = 0;
                break;
            }
            default:
        }
        if (n7 == 0) {
            this.carMenus.logChannel.log(10000000, 393278, (long)n);
            return;
        }
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, 393279);
            return;
        }
        try {
            switch (n2) {
                case 1: {
                    this.carMenus.lcDSIClimate.log(1000000, 393280, (long)n7, (long)n8);
                    this.carMenus.dsiCarClimate.showPopup(n3, n4, n5, n6);
                    break;
                }
                case 2: {
                    this.carMenus.lcDSIClimate.log(1000000, 393281, (long)n7, (long)n8);
                    this.carMenus.dsiCarClimate.cancelPopup(n3, n4, n5, n6);
                    break;
                }
                case 3: {
                    this.carMenus.lcDSIClimate.log(1000000, 393282, (long)n7, (long)n8);
                    this.carMenus.dsiCarClimate.queuePopup(n3, n4, n5, n6);
                    break;
                }
                default:
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393283, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393283, (Throwable)dSINonFatalException);
        }
    }

    public void sendPopinState(int n) {
        if (this.carMenus.dsiCarClimate == null) {
            System.err.println("#####  ERR: ClimateProcessor.popupAction: dsiCarClimate == null");
            this.carMenus.logChannel.log(10000, 393279);
            return;
        }
        try {
            switch (n) {
                case 1: {
                    this.carMenus.lcDSIClimate.log(1000000, 393284, (long)this.zoneVL, (long)this.zoneVR);
                    this.carMenus.lcDSIClimate.log(1000000, 393285, (long)this.zoneHL, (long)this.zoneHR);
                    this.carMenus.dsiCarClimate.showPopup(this.zoneVL, this.zoneVR, this.zoneHL, this.zoneHR);
                    break;
                }
                case 2: {
                    this.carMenus.lcDSIClimate.log(1000000, 393286, (long)this.zoneVL, (long)this.zoneVR);
                    this.carMenus.lcDSIClimate.log(1000000, 393287, (long)this.zoneHL, (long)this.zoneHR);
                    this.carMenus.dsiCarClimate.cancelPopup(this.zoneVL, this.zoneVR, this.zoneHL, this.zoneHR);
                    break;
                }
                case 3: {
                    this.carMenus.lcDSIClimate.log(1000000, 393286, (long)this.zoneVL, (long)this.zoneVR);
                    this.carMenus.lcDSIClimate.log(1000000, 393287, (long)this.zoneHL, (long)this.zoneHR);
                    this.carMenus.dsiCarClimate.queuePopup(this.zoneVL, this.zoneVR, this.zoneHL, this.zoneHR);
                    break;
                }
                default:
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393283, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393283, (Throwable)dSINonFatalException);
        }
    }

    private void sendPopinCancelState(int n, int n2, int n3, int n4, boolean bl) {
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, 393288);
            return;
        }
        this.resetQueuedPopins();
        try {
            this.carMenus.lcDSIClimate.log(1000000, 393286, (long)n, (long)n2);
            this.carMenus.lcDSIClimate.log(1000000, 393287, (long)n3, (long)n4);
            this.carMenus.lcDSIClimate.log(1000000, 393289, bl);
            this.carMenus.dsiCarClimate.cancelPopupNew(n, n2, n3, n4, bl);
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393290, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393290, (Throwable)dSINonFatalException);
        }
    }

    private void sendPopinQueueState(int n, int n2, int n3, int n4) {
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, 393291);
            return;
        }
        try {
            this.carMenus.lcDSIClimate.log(1000000, 393292, (long)n, (long)n2);
            this.carMenus.lcDSIClimate.log(1000000, 393293, (long)n3, (long)n4);
            this.carMenus.dsiCarClimate.queuePopup(n, n2, n3, n4);
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393294, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393294, (Throwable)dSINonFatalException);
        }
    }

    public void setTimer(int n, Date date) {
        if (this.carMenus.dsiCarClimate == null) {
            this.carMenus.logChannel.log(10000, 393295);
            return;
        }
        this.calendar.setTime(date);
        AUXTimer aUXTimer = new AUXTimer((short)this.calendar.get(11), (short)this.calendar.get(12), (short)this.calendar.get(5), (short)this.calendar.get(2) + 1, (short)this.calendar.get(1) - 2000);
        try {
            this.carMenus.lcDSIClimate.log(1000000, 393296, (Object)aUXTimer, (long)n);
            this.carMenus.dsiCarClimate.setAUXTimer(n, aUXTimer);
        }
        catch (DSIFatalException dSIFatalException) {
            this.carMenus.logChannel.log(10000, 393297, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.carMenus.logChannel.log(10000, 393297, (Throwable)dSINonFatalException);
        }
    }

    public void metricsUpdated(int n) {
        this.carMenus.logChannel.log(10000000, 393298, (long)n);
        switch (n) {
            case 60066: {
                this.setTimer(1, ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric()).getDate());
                break;
            }
            case 60067: {
                this.setTimer(2, ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric()).getDate());
                break;
            }
            case 60068: {
                this.setTimer(3, ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric()).getDate());
                break;
            }
            default: {
                this.carMenus.logChannel.log(100000, 393299, (long)n);
            }
        }
    }

    public void updateACConfiguration(ACConfiguration aCConfiguration, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393300, (Object)aCConfiguration);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.zones = aCConfiguration.getNumberOfZones();
        if (!aCConfiguration.externalDisplay && this.zones == 1) {
            this.temperatureInStatusBar = true;
        } else {
            this.temperatureInStatusBar = false;
        }
        this.configureTemperatureInStatusBar();
    }

    private void configureTemperatureInStatusBar() {
        if (this.temperatureInStatusBar && this.climateOn && (this.carMenus.carViewOptionAirCond & 1) != 0 && this.mostOn) {
            Framework.getSysApp().getModelBank().statusbarTemperatureVisibleChoice.setValue(1);
        } else {
            Framework.getSysApp().getModelBank().statusbarTemperatureVisibleChoice.setValue(0);
        }
    }

    public void updateACCapabilities(ACCapabilities aCCapabilities, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393302, (Object)aCCapabilities);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.lastACCapabilities = aCCapabilities;
        ACDistributionCapabilities aCDistributionCapabilities = aCCapabilities.getACDistributionFond();
        if (!(aCDistributionCapabilities.airDistribution_UP || aCDistributionCapabilities.airDistribution_UP_DOWN || aCDistributionCapabilities.airDistribution_UP_MIDDLE || aCDistributionCapabilities.airDistribution_DOWN || aCDistributionCapabilities.airDistribution_MIDDLE || aCDistributionCapabilities.airDistribution_MIDDLE_DOWN || aCDistributionCapabilities.airDistribution_All || aCDistributionCapabilities.airDistribution_Auto)) {
            this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor.updateACCapabilities: invalid ACDistributionCapabilities --> ignored");
        } else if (!(aCDistributionCapabilities.airDistribution_UP || aCDistributionCapabilities.airDistribution_UP_DOWN || aCDistributionCapabilities.airDistribution_UP_MIDDLE)) {
            this.carMenus.modelBank.popinAirDistributionQ7ModeChoice.setValue(1);
            this.carMenus.lcDSIClimate.log(1000000, 393303);
        } else {
            this.carMenus.modelBank.popinAirDistributionQ7ModeChoice.setValue(0);
            this.carMenus.lcDSIClimate.log(1000000, 393304);
        }
        this.updateACMenuEntryStates();
    }

    private void updateACMenuEntryStates() {
        if (this.lastACCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableSyncModeChoice, this.lastACCapabilities.getSyncMode());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableMiddleExhaustionChoice, this.lastACCapabilities.getMiddleExhaustion());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableSolarChoice, this.lastACCapabilities.getSolar());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableHeaterChoice, this.lastACCapabilities.getACHeater());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableIndirectAirVentilationChoice, this.lastACCapabilities.getIndirectAirVentilation());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableFondChoice, this.lastACCapabilities.getRearhandling());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableAircirculationChoice, this.lastACCapabilities.getAircirculation());
        int[] array;
        if (this.lastAUXHeaterCapabilities == null) {
            array = new int[] { this.lastACCapabilities.getSyncMode(), this.lastACCapabilities.getMiddleExhaustion(), this.lastACCapabilities.getSolar(), this.lastACCapabilities.getRearhandling(), this.lastACCapabilities.getAircirculation(), this.lastACCapabilities.getACHeater() };
        }
        else {
            array = new int[] { this.lastACCapabilities.getSyncMode(), this.lastACCapabilities.getMiddleExhaustion(), this.lastACCapabilities.getSolar(), this.lastACCapabilities.getRearhandling(), this.lastACCapabilities.getAircirculation(), this.lastACCapabilities.getACHeater(), this.lastAUXHeaterCapabilities.getAuxHeater(), this.lastAUXHeaterCapabilities.getAuxVentilation(), this.lastAUXHeaterCapabilities.getOperationTime(), this.lastAUXHeaterCapabilities.getTimer(), this.lastAUXHeaterCapabilities.getAuxHeater() };
        }
        CarMenus.setMenuAvailableStateExtendedSK(this.carMenus.modelBank.airconditionSoftkeyAvailableChoice, array, ClimateProcessor.availableConstants, this.carMenus.carViewOptionAirCond);
        this.calculateEmptyLinesAboveAUXTimers();
    }

    public void updateAUXHeaterCapabilities(AUXHeaterCapabilities aUXHeaterCapabilities, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393305, (Object)aUXHeaterCapabilities);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.lastAUXHeaterCapabilities = aUXHeaterCapabilities;
        this.updateAUXHeaterMenuEntryStates();
    }

    private void updateAUXHeaterMenuEntryStates() {
        if (this.lastAUXHeaterCapabilities == null) {
            return;
        }
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableAuxHeaterChoice, this.lastAUXHeaterCapabilities.getAuxHeater());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableAuxVentilationChoice, this.lastAUXHeaterCapabilities.getAuxVentilation());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableOperationTimeChoice, this.lastAUXHeaterCapabilities.getOperationTime());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableTimerStateChoice, this.lastAUXHeaterCapabilities.getTimer());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableTimer1Choice, this.lastAUXHeaterCapabilities.getTimer());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableTimer2Choice, this.lastAUXHeaterCapabilities.getTimer());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableTimer3Choice, this.lastAUXHeaterCapabilities.getTimer());
        this.setCapabilityState(this.carMenus.modelBank.acSystemMainEntryAvailableQuickheaterChoice, this.lastAUXHeaterCapabilities.getQuickheater());
        switch (this.lastAUXHeaterCapabilities.getTimer()) {
            case 2: {
                this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.setStatus(1);
                this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.setStatus(1);
                this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.setStatus(1);
                break;
            }
            case 0: {
                this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.setStatus(0);
                this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.setStatus(0);
                this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.setStatus(0);
                break;
            }
            case 1: {
                this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.setStatus(0);
                this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.setStatus(0);
                this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.setStatus(0);
                break;
            }
            default:
        }
        int[] array;
        if (this.lastACCapabilities == null) {
            array = new int[] { this.lastAUXHeaterCapabilities.getAuxHeater(), this.lastAUXHeaterCapabilities.getAuxVentilation(), this.lastAUXHeaterCapabilities.getOperationTime(), this.lastAUXHeaterCapabilities.getTimer(), this.lastAUXHeaterCapabilities.getAuxHeater() };
        }
        else {
            array = new int[] { this.lastAUXHeaterCapabilities.getAuxHeater(), this.lastAUXHeaterCapabilities.getAuxVentilation(), this.lastAUXHeaterCapabilities.getOperationTime(), this.lastAUXHeaterCapabilities.getTimer(), this.lastAUXHeaterCapabilities.getAuxHeater(), this.lastACCapabilities.getSyncMode(), this.lastACCapabilities.getMiddleExhaustion(), this.lastACCapabilities.getSolar(), this.lastACCapabilities.getRearhandling(), this.lastACCapabilities.getAircirculation(), this.lastACCapabilities.getACHeater() };
        }
        CarMenus.setMenuAvailableStateExtendedSK(this.carMenus.modelBank.airconditionSoftkeyAvailableChoice, array, ClimateProcessor.availableConstants, this.carMenus.carViewOptionAirCond);
        this.calculateEmptyLinesAboveAUXTimers();
    }

    private void calculateEmptyLinesAboveAUXTimers() {
        if (this.carMenus.modelBank.acSystemMainEntryAvailableTimer1Choice.getValue() == 0) {
            this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(0);
            return;
        }
        int n = this.carMenus.modelBank.acSystemMainEntryAvailableAircirculationChoice.getValue() + this.carMenus.modelBank.acSystemMainEntryAvailableSyncModeChoice.getValue() + this.carMenus.modelBank.acSystemMainEntryAvailableMiddleExhaustionChoice.getValue() + this.carMenus.modelBank.acSystemMainEntryAvailableHeaterChoice.getValue() + this.carMenus.modelBank.acSystemMainEntryAvailableAuxHeaterChoice.getValue() + this.carMenus.modelBank.acSystemMainEntryAvailableAuxVentilationChoice.getValue() + this.carMenus.modelBank.acSystemMainEntryAvailableFondChoice.getValue() + this.carMenus.modelBank.acSystemMainEntryAvailableOperationTimeChoice.getValue() + 1;
        switch (n) {
            case 0: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(0);
                break;
            }
            case 1: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(3);
                break;
            }
            case 2: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(0);
                break;
            }
            case 3: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(2);
                break;
            }
            case 4: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(0);
                break;
            }
            case 5: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(1);
                break;
            }
            case 6: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(0);
                break;
            }
            case 7: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(3);
                break;
            }
            case 8: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(0);
                break;
            }
            case 9: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(2);
                break;
            }
            default: {
                this.carMenus.modelBank.acSetupEmptyLineChoice.setValue(0);
            }
        }
    }

    public void updateSEATCapabilities(SEATCapabilities sEATCapabilities, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393306, (Object)sEATCapabilities);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        if ((sEATCapabilities.getSeatheaterFront() == 2 || sEATCapabilities.getSeatheaterFront() == 1) && (sEATCapabilities.getSeatVentilationFront() == 2 || sEATCapabilities.getSeatVentilationFront() == 1) && this.isB8Q5) {
            this.isB8Q5CombinedClimate = true;
        } else {
            this.isB8Q5CombinedClimate = false;
        }
    }

    public void updateACAirDistributionFrontLeft(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393307, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        if ((n = this.adjustAirDistributionChoice(n)) == -1) {
            return;
        }
        this.carMenus.modelBank.acAirDistributionFSChoice.setValue(n);
    }

    private int adjustAirDistributionChoice(int n) {
        int n2 = -1;
        switch (n) {
            case 1: {
                n2 = 0;
                break;
            }
            case 2: {
                n2 = 1;
                break;
            }
            case 3: {
                n2 = 2;
                break;
            }
            case 4: {
                n2 = 3;
                break;
            }
            case 5: {
                n2 = 4;
                break;
            }
            case 6: {
                n2 = 5;
                break;
            }
            case 7: {
                n2 = 6;
                break;
            }
            case 0: {
                n2 = 7;
                break;
            }
            default:
        }
        return n2;
    }

    private int adjustAirDistributionChoiceD3Fond(int n) {
        int n2 = -1;
        switch (n) {
            case 4: {
                n2 = 0;
                break;
            }
            case 5: {
                n2 = 1;
                break;
            }
            case 6: {
                n2 = 2;
                break;
            }
            case 0: {
                n2 = 3;
                break;
            }
            default: {
                this.carMenus.lcDSIClimate.log(100000, 393308, (long)n);
            }
        }
        return n2;
    }

    public void updateACAirDistributionFrontRight(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393309, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        if ((n = this.adjustAirDistributionChoice(n)) == -1) {
            return;
        }
        this.carMenus.modelBank.acAirDistributionBFSChoice.setValue(n);
    }

    public void updateACAirDistributionRearLeft(int value, final int n) {
        this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor.updateACAirDistributionRearLeft %1", value);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        if (this.carMenus.modelBank.popinAirDistributionQ7ModeChoice.getValue() == 1) {
            value = this.adjustAirDistributionChoiceD3Fond(value);
        }
        else {
            value = this.adjustAirDistributionChoice(value);
        }
        if (value == -1) {
            return;
        }
        this.carMenus.modelBank.acAirDistributionFSFondChoice.setValue(value);
    }

    public void updateACAirDistributionRearRight(int value, final int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393310, value);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        if (this.carMenus.modelBank.popinAirDistributionQ7ModeChoice.getValue() == 1) {
            value = this.adjustAirDistributionChoiceD3Fond(value);
        }
        else {
            value = this.adjustAirDistributionChoice(value);
        }
        if (value == -1) {
            return;
        }
        this.carMenus.modelBank.acAirDistributionBFSFondChoice.setValue(value);
    }

    public void updateACTempFrontLeft(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393311, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.setTemperature(n, this.carMenus.modelBank.acTempFSRange, this.carMenus.modelBank.acTempLimitsChoice, this.carMenus.modelBank.acTemperatureFSMetrics);
        if (this.lhdVehicle) {
            this.setTemperature(n, null, this.acTemperatureStatusChoice, this.acTemperatureMetrics);
        }
    }

    private void setTemperature(int n, RangeModelApp rangeModelApp, ChoiceModelApp choiceModelApp, MetricsModelApp metricsModelApp) {
        if (n < 0) {
            n = 0;
        }
        if (n > this.steps) {
            n = this.steps;
        }
        if (rangeModelApp != null) {
            rangeModelApp.setValue(n);
        }
        switch (n) {
            case 0: {
                choiceModelApp.setValue(1);
                break;
            }
            default: {
                if (n == this.steps) {
                    choiceModelApp.setValue(2);
                    break;
                }
                choiceModelApp.setValue(0);
            }
        }
        metricsModelApp.getMetric().setValue(this.tempStart + (float)n * this.tempStep);
        metricsModelApp.setMetric(metricsModelApp.getMetric());
    }

    private void setTemperatureRear(int n, RangeModelApp rangeModelApp, ChoiceModelApp choiceModelApp, MetricsModelApp metricsModelApp) {
        if (n < 0) {
            n = 0;
        }
        if (n > this.stepsRear) {
            n = this.stepsRear;
        }
        if (rangeModelApp != null) {
            rangeModelApp.setValue(n);
        }
        if (this.isD3) {
            choiceModelApp.setValue(0);
        } else {
            switch (n) {
                case 0: {
                    choiceModelApp.setValue(1);
                    break;
                }
                default: {
                    if (n == this.stepsRear) {
                        choiceModelApp.setValue(2);
                        break;
                    }
                    choiceModelApp.setValue(0);
                }
            }
        }
        metricsModelApp.getMetric().setValue(this.tempStartRear + (float)n * this.tempStepRear);
        metricsModelApp.setMetric(metricsModelApp.getMetric());
    }

    public void updateACTempFrontRight(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393312, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.setTemperature(n, this.carMenus.modelBank.acTempBFSRange, this.carMenus.modelBank.acTempLimitBfsChoice, this.carMenus.modelBank.acTemperatureBFSMetrics);
        if (!this.lhdVehicle) {
            this.setTemperature(n, null, this.acTemperatureStatusChoice, this.acTemperatureMetrics);
        }
    }

    public void updateACTempRearLeft(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393313, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.setTemperatureRear(n, this.carMenus.modelBank.acTempFSFondRange, this.carMenus.modelBank.acTempLimitsFondChoice, this.carMenus.modelBank.acTemperatureFSFondMetrics);
    }

    public void updateACTempRearRight(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393314, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.setTemperatureRear(n, this.carMenus.modelBank.acTempBFSFondRange, this.carMenus.modelBank.acTempLimitBFSFondChoice, this.carMenus.modelBank.acTemperatureBFSFondMetrics);
    }

    public void updateACEcon(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393315, bl);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carACSetupEkbtMainEconChoice.setValue(bl ? 1 : 0);
    }

    public void updateACAircirculation(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393316, bl);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carACSetupEkbtMainAirCirculationChoice.setValue(bl ? 1 : 0);
    }

    public void updateACSyncMode(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393317, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        switch (n) {
            case 0: {
                this.carMenus.modelBank.carACSetupEkbtMainSynchronistationChoice.setValue(0);
                break;
            }
            case 1: 
            case 2: 
            case 3: {
                this.carMenus.modelBank.carACSetupEkbtMainSynchronistationChoice.setValue(1);
                break;
            }
            default:
        }
    }

    public void updateACMiddleExhaustion(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393318, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.rangeModelWatcherTimer.updateWatchedRangeModel(this.carMenus.modelBank.carACSetupEkbtMittelRange, n + 6);
    }

    public void updateACSolar(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393319, bl);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carACSetupEkbtMainSolarChoice.setValue(bl ? 1 : 0);
    }

    public void updateAUXQuickheater(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393320, bl);
        this.carMenus.lcDSIClimate.log(1000000, 393321);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
    }

    public void updateAUXOperationTime(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393322, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        int n3 = -1;
        switch (n) {
            case 15: {
                n3 = 0;
                break;
            }
            case 30: {
                n3 = 1;
                break;
            }
            case 45: {
                n3 = 2;
                break;
            }
            case 60: {
                n3 = 3;
                break;
            }
            default: {
                this.carMenus.lcDSIClimate.log(10000, 393323, (long)n);
            }
        }
        if (n3 != -1) {
            this.carMenus.modelBank.carACSetupEkbtMainOptimeChoice.setValue(n3);
        }
    }

    public void updateAUXTimerStatus(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393324, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        int n3 = -1;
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
            case 3: {
                n3 = 3;
                break;
            }
            default: {
                this.carMenus.lcDSIClimate.log(10000, 393325, (long)n);
                n3 = 1;
            }
        }
        if (n3 != -1) {
            this.carMenus.modelBank.carACSetupEkbtMainTimerStatusChoice.setValue(n3);
        }
    }

    public void responseAUXTimer(int n, AUXTimer aUXTimer) {
        this.carMenus.lcDSIClimate.log(1000000, 393326);
    }

    private void checkHeaterVentilationCombination(RangeModelApp rangeModelApp, RangeModelApp rangeModelApp2, RangeModelApp rangeModelApp3) {
        if (rangeModelApp2.getValue() == 0) {
            rangeModelApp3.setValue(rangeModelApp.getValue());
        } else if (rangeModelApp.getValue() == 0) {
            rangeModelApp3.setValue(-1 * rangeModelApp2.getValue());
        }
    }

    public void updateSEATHeaterFrontLeft(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393327, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.acSeatheaterFSRange.setValue(n);
        this.checkHeaterVentilationCombination(this.carMenus.modelBank.acSeatheaterFSRange, this.carMenus.modelBank.acSeatventilationFSRange, this.carMenus.modelBank.acSeatHeaterVentilationFSRange);
    }

    public void updateSEATHeaterFrontRight(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393328, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.acSeatheaterBFSRange.setValue(n);
        this.checkHeaterVentilationCombination(this.carMenus.modelBank.acSeatheaterBFSRange, this.carMenus.modelBank.acSeatventilationBFSRange, this.carMenus.modelBank.acSeatHeaterVentilationBFSRange);
    }

    public void updateSEATHeaterRearLeft(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393329, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.acSeatheaterFSFondRange.setValue(n);
        this.checkHeaterVentilationCombination(this.carMenus.modelBank.acSeatheaterFSFondRange, this.carMenus.modelBank.acSeatventilationFSFondRange, this.carMenus.modelBank.acSeatHeaterVentilationFSFondRange);
    }

    public void updateSEATHeaterRearRight(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393330, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.acSeatheaterBFSFondRange.setValue(n);
        this.checkHeaterVentilationCombination(this.carMenus.modelBank.acSeatheaterBFSFondRange, this.carMenus.modelBank.acSeatventilationBFSFondRange, this.carMenus.modelBank.acSeatHeaterVentilationBFSFondRange);
    }

    public void updateSEATVentilationFrontLeft(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393331, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.acSeatventilationFSRange.setValue(n);
        this.checkHeaterVentilationCombination(this.carMenus.modelBank.acSeatheaterFSRange, this.carMenus.modelBank.acSeatventilationFSRange, this.carMenus.modelBank.acSeatHeaterVentilationFSRange);
    }

    public void updateSEATVentilationFrontRight(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393332, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.acSeatventilationBFSRange.setValue(n);
        this.checkHeaterVentilationCombination(this.carMenus.modelBank.acSeatheaterBFSRange, this.carMenus.modelBank.acSeatventilationBFSRange, this.carMenus.modelBank.acSeatHeaterVentilationBFSRange);
    }

    public void updateSEATVentilationRearLeft(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393333, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.acSeatventilationFSFondRange.setValue(n);
        this.checkHeaterVentilationCombination(this.carMenus.modelBank.acSeatheaterFSFondRange, this.carMenus.modelBank.acSeatventilationFSFondRange, this.carMenus.modelBank.acSeatHeaterVentilationFSFondRange);
    }

    public void updateSEATVentilationRearRight(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393334, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.acSeatventilationBFSFondRange.setValue(n);
        this.checkHeaterVentilationCombination(this.carMenus.modelBank.acSeatheaterBFSFondRange, this.carMenus.modelBank.acSeatventilationBFSFondRange, this.carMenus.modelBank.acSeatHeaterVentilationBFSFondRange);
    }

    public void requestPopup(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393335, (long)n, (long)n2);
    }

    private int getPopId(int n, int n2) {
        switch (n) {
            case 1: {
                switch (n2) {
                    case 0: 
                    case 1: {
                        return this.lhdVehicle ? 60002 : 60001;
                    }
                    case 2: {
                        return this.lhdVehicle ? 60001 : 60002;
                    }
                }
                break;
            }
            case 2: {
                switch (n2) {
                    case 0: 
                    case 1: {
                        return this.lhdVehicle ? 60010 : 60009;
                    }
                    case 2: {
                        return this.lhdVehicle ? 60009 : 60010;
                    }
                }
                break;
            }
            case 3: {
                switch (n2) {
                    case 0: 
                    case 1: {
                        return this.lhdVehicle ? 60006 : 60005;
                    }
                    case 2: {
                        return this.lhdVehicle ? 60005 : 60006;
                    }
                }
                break;
            }
            case 4: {
                switch (n2) {
                    case 0: 
                    case 1: {
                        return this.lhdVehicle ? 60008 : 60007;
                    }
                    case 2: {
                        return this.lhdVehicle ? 60007 : 60008;
                    }
                }
                break;
            }
            case 5: {
                switch (n2) {
                    case 0: 
                    case 1: {
                        return this.lhdVehicle ? 60004 : 60003;
                    }
                    case 2: {
                        return this.lhdVehicle ? 60003 : 60004;
                    }
                }
                break;
            }
            case 6: {
                return 60011;
            }
            case 7: {
                break;
            }
            default:
        }
        return 0;
    }

    private int getPopinIdLeft(int n) {
        switch (n) {
            case 1: {
                return 60080;
            }
            case 2: {
                return 60095;
            }
            case 3: {
                return this.isB8Q5CombinedClimate ? 60128 : 60098;
            }
            case 4: {
                return this.isB8Q5CombinedClimate ? 60128 : 60097;
            }
            case 5: {
                return 60096;
            }
        }
        return 0;
    }

    private int getPopinIdRight(int n) {
        switch (n) {
            case 1: {
                return 60103;
            }
            case 2: {
                return 60099;
            }
            case 3: {
                return this.isB8Q5CombinedClimate ? 60130 : 60101;
            }
            case 4: {
                return this.isB8Q5CombinedClimate ? 60130 : 60100;
            }
            case 5: {
                return 60102;
            }
        }
        return 0;
    }

    private int getPopinIdRearLeft(int n) {
        switch (n) {
            case 1: {
                return 60105;
            }
            case 2: {
                return 60113;
            }
            case 3: {
                return this.isB8Q5 ? 60129 : 60109;
            }
            case 4: {
                return this.isB8Q5 ? 60129 : 60111;
            }
            case 5: {
                return 60107;
            }
        }
        return 0;
    }

    private int getPopinIdRearRight(int n) {
        switch (n) {
            case 1: {
                return 60104;
            }
            case 2: {
                return 60112;
            }
            case 3: {
                return this.isB8Q5 ? 60131 : 60108;
            }
            case 4: {
                return this.isB8Q5 ? 60131 : 60110;
            }
            case 5: {
                return 60106;
            }
        }
        return 0;
    }

    public void cancelPopup(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393341, (long)n, (long)n2);
    }

    public void acknowledgePopup(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393345, (long)n, (long)n2);
        if (this.ignoreClimatePopups) {
            this.carMenus.lcDSIClimate.log(1000000, 393346);
            return;
        }
    }

    public void requestPopup(int n, int n2, int n3, int n4) {
        this.carMenus.lcDSIClimate.log(1000000, 393347, (long)n, (long)n2);
        this.carMenus.lcDSIClimate.log(1000000, 393348, (long)n3, (long)n4);
        this.carMenus.lcDSIClimate.log(1000000, 393349);
    }

    void processQueuedPopins() {
        this.cancelQueuedPopins();
    }

    private void cancelQueuedPopins() {
        if (this.queuedZoneVL != 0 || this.queuedZoneVR != 0 || this.queuedZoneHL != 0 || this.queuedZoneHR != 0) {
            if (this.carMenus.lcDSIClimate != null) {
                this.carMenus.lcDSIClimate.log(1000000, 393350);
                this.sendPopinCancelState(this.queuedZoneVL, this.queuedZoneVR, this.queuedZoneHL, this.queuedZoneHR, true);
            }
        } else if (this.carMenus.lcDSIClimate != null) {
            this.carMenus.lcDSIClimate.log(1000000, 393351);
        }
    }

    private void queuePopins(int n, int n2, int n3, int n4) {
        this.queuedZoneVL = n;
        this.queuedZoneVR = n2;
        this.queuedZoneHL = n3;
        this.queuedZoneHR = n4;
        this.sendPopinQueueState(n, n2, n3, n4);
    }

    private void resetQueuedPopins() {
        this.queuedZoneVL = 0;
        this.queuedZoneVR = 0;
        this.queuedZoneHL = 0;
        this.queuedZoneHR = 0;
    }

    private void cancelQueuedPopins(int n, int n2, int n3, int n4) {
        if (n != 0) {
            this.queuedZoneVL = 0;
        }
        if (n2 != 0) {
            this.queuedZoneVR = 0;
        }
        if (n3 != 0) {
            this.queuedZoneHL = 0;
        }
        if (n4 != 0) {
            this.queuedZoneHR = 0;
        }
    }

    private void requestPopupImpl(final int n, final int n2, final int n3, final int n4) {
        if (this.ignoreClimatePopins) {
            this.carMenus.lcDSIClimate.log(1000000, 393353);
            return;
        }
        if (n != 0 || n2 != 0 || n3 != 0 || n4 != 0) {
            if ((this.carMenus.parkingProcessor.parkingPopupActive || this.carMenus.parkingProcessor.sideviewPopupActive) && !this.temperatureInStatusBar) {
                this.carMenus.lcDSIClimate.log(1000000, 393354);
                this.queuePopins(n, n2, n3, n4);
                return;
            }
            this.carMenus.logChannel.log(10000000, 393355);
            this.powerManager.setExtendedPowerState(102);
            if (this.lhdVehicle) {
                this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor: popin requested --> hiding climate popup lhd");
                this.carMenus.hmiService.removePopup(60019);
            }
            else {
                this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor: popin requested --> hiding climate popup rhd");
                this.carMenus.hmiService.removePopup(60018);
            }
        }
        else {
            this.carMenus.lcDSIClimate.log(1000000, 393356);
        }
        if (n != 0) {
            final int popinIdLeft = this.getPopinIdLeft(n);
            if (popinIdLeft != 0) {
                if (popinIdLeft == 60095) {
                    this.carMenus.lcDSIClimate.log(1000000, 393357);
                }
                else {
                    this.lastFrontLeftAttribute = this.setNotification(this.getAttribFrontLeft(popinIdLeft), this.lastFrontLeftAttribute);
                }
                this.popinZoneSMLeft.showPopin(popinIdLeft);
                this.zoneVL = n;
                this.lastRequestedVL = n;
            }
        }
        else if (this.zoneVL != 0) {
            final int popinIdLeft2 = this.getPopinIdLeft(this.zoneVL);
            if (popinIdLeft2 != 0) {
                this.popinZoneSMLeft.hidePopin(popinIdLeft2);
            }
            this.zoneVL = 0;
        }
        if (n2 != 0) {
            final int popinIdRight = this.getPopinIdRight(n2);
            if (popinIdRight != 0) {
                this.lastFrontRightAttribute = this.setNotification(this.getAttribFrontRight(popinIdRight), this.lastFrontRightAttribute);
                this.popinZoneSMRight.showPopin(popinIdRight);
                this.zoneVR = n2;
                this.lastRequestedVR = n2;
            }
        }
        else if (this.zoneVR != 0) {
            final int popinIdRight2 = this.getPopinIdRight(this.zoneVR);
            if (popinIdRight2 != 0) {
                this.popinZoneSMRight.hidePopin(popinIdRight2);
            }
            this.zoneVR = 0;
        }
        if (n == 0 && n2 == 0) {
            if (n3 != 0) {
                final int popinIdRearLeft = this.getPopinIdRearLeft(n3);
                if (popinIdRearLeft != 0) {
                    this.lastRearLeftAttribute = this.setNotification(this.getAttribRearLeft(popinIdRearLeft), this.lastRearLeftAttribute);
                    this.popinZoneSMRearLeft.showPopin(popinIdRearLeft);
                    this.zoneHL = n3;
                    this.lastRequestedHL = n3;
                }
            }
            else if (this.zoneHL != 0) {
                final int popinIdRearLeft2 = this.getPopinIdRearLeft(this.zoneHL);
                if (popinIdRearLeft2 != 0) {
                    this.popinZoneSMRearLeft.hidePopin(popinIdRearLeft2);
                }
                this.zoneHL = 0;
            }
            if (n4 != 0) {
                final int popinIdRearRight = this.getPopinIdRearRight(n4);
                if (popinIdRearRight != 0) {
                    this.lastRearRightAttribute = this.setNotification(this.getattribRearRight(popinIdRearRight), this.lastRearRightAttribute);
                    this.popinZoneSMRearRight.showPopin(popinIdRearRight);
                    this.zoneHR = n4;
                    this.lastRequestedHR = n4;
                }
            }
            else if (this.zoneHR != 0) {
                final int popinIdRearRight2 = this.getPopinIdRearRight(this.zoneHR);
                if (popinIdRearRight2 != 0) {
                    this.popinZoneSMRearRight.hidePopin(popinIdRearRight2);
                }
                this.zoneHR = 0;
            }
        }
        this.sendPopinState(1);
    }

    public void cancelPopup(int n, int n2, int n3, int n4) {
        int n5;
        this.carMenus.lcDSIClimate.log(1000000, 393358, (long)n, (long)n2);
        this.carMenus.lcDSIClimate.log(1000000, 393359, (long)n3, (long)n4);
        if (this.ignoreClimatePopins) {
            this.carMenus.lcDSIClimate.log(1000000, 393360);
            return;
        }
        if (n != 0 && (n5 = this.getPopinIdLeft(n)) != 0) {
            this.popinZoneSMLeft.hidePopin(n5);
        }
        if (n2 != 0 && (n5 = this.getPopinIdRight(n2)) != 0) {
            this.popinZoneSMRight.hidePopin(n5);
        }
        if (n3 != 0) {
            n5 = this.getPopinIdRearLeft(n3);
            int n6 = this.getPopinIdRearRight(n3);
            if (n5 != 0) {
                this.popinZoneSMRearLeft.hidePopin(n5);
                this.popinZoneSMRearRight.hidePopin(n6);
            }
        } else if (n4 != 0) {
            n5 = this.getPopinIdRearLeft(n4);
            int n7 = this.getPopinIdRearRight(n4);
            if (n5 != 0) {
                this.popinZoneSMRearLeft.hidePopin(n5);
                this.popinZoneSMRearRight.hidePopin(n7);
            }
        }
        this.sendPopinCancelState(n, n2, n3, n4, false);
        this.cancelQueuedPopins(n, n2, n3, n4);
        if (n != 0) {
            this.zoneVL = 0;
        }
        if (n2 != 0) {
            this.zoneVR = 0;
        }
        if (n3 != 0 || n4 != 0) {
            this.zoneHL = 0;
            this.zoneHR = 0;
        }
    }

    public void updateACTempMetrics(ACTempMetric aCTempMetric, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393361, (Object)aCTempMetric);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.tempStart = aCTempMetric.getMin();
        switch (aCTempMetric.getTempUnit()) {
            case 0: {
                if (this.currentTemperatureUnit != 1) {
                    this.tempStep = 0.5f;
                    this.currentTemperatureUnit = 1;
                    this.carMenus.modelBank.acTemperatureFSMetrics.setMetric(new Temperature(15.5f, 1));
                    this.carMenus.modelBank.acTemperatureBFSMetrics.setMetric(new Temperature(15.5f, 1));
                    this.acTemperatureMetrics.setMetric(new Temperature(15.5f, 1));
                }
                break;
            }
            case 1: {
                if (this.currentTemperatureUnit != 2) {
                    this.tempStep = 1.0f;
                    this.currentTemperatureUnit = 2;
                    this.carMenus.modelBank.acTemperatureFSMetrics.setMetric(new Temperature(59.0f, 2));
                    this.carMenus.modelBank.acTemperatureBFSMetrics.setMetric(new Temperature(59.0f, 2));
                    this.acTemperatureMetrics.setMetric(new Temperature(59.0f, 2));
                }
                break;
            }
            default:
        }
        this.steps = aCTempMetric.getSteps();
        this.carMenus.modelBank.acTempFSRange.setLimits(0, this.steps, 1, this.steps / 2);
        this.carMenus.modelBank.acTempBFSRange.setLimits(0, this.steps, 1, this.steps / 2);
        this.refreshTemperatureMetric(this.carMenus.modelBank.acTempFSRange.getValue(), this.carMenus.modelBank.acTemperatureFSMetrics);
        this.refreshTemperatureMetric(this.carMenus.modelBank.acTempBFSRange.getValue(), this.carMenus.modelBank.acTemperatureBFSMetrics);
        if (this.lhdVehicle) {
            this.refreshTemperatureMetric(this.carMenus.modelBank.acTempFSRange.getValue(), this.acTemperatureMetrics);
        } else {
            this.refreshTemperatureMetric(this.carMenus.modelBank.acTempBFSRange.getValue(), this.acTemperatureMetrics);
        }
    }

    public void updateACTempMetricsRear(ACTempMetric aCTempMetric, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393362, (Object)aCTempMetric);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.tempStartRear = aCTempMetric.getMin();
        switch (aCTempMetric.getTempUnit()) {
            case 0: {
                if (this.currentTemperatureUnitRear != 1) {
                    this.tempStepRear = 0.5f;
                    this.currentTemperatureUnitRear = 1;
                    this.carMenus.modelBank.acTemperatureFSFondMetrics.setMetric(new Temperature(this.tempStartRear, 1));
                    this.carMenus.modelBank.acTemperatureBFSFondMetrics.setMetric(new Temperature(this.tempStartRear, 1));
                }
                break;
            }
            case 1: {
                if (this.currentTemperatureUnitRear != 2) {
                    this.tempStepRear = 1.0f;
                    this.currentTemperatureUnitRear = 2;
                    this.carMenus.modelBank.acTemperatureFSFondMetrics.setMetric(new Temperature(this.tempStartRear, 2));
                    this.carMenus.modelBank.acTemperatureBFSFondMetrics.setMetric(new Temperature(this.tempStartRear, 2));
                }
                break;
            }
            default:
        }
        this.stepsRear = aCTempMetric.getSteps();
        this.carMenus.modelBank.acTempFSFondRange.setLimits(0, this.stepsRear, 1, this.stepsRear / 2);
        this.carMenus.modelBank.acTempBFSFondRange.setLimits(0, this.stepsRear, 1, this.stepsRear / 2);
        this.refreshTemperatureMetricRear(this.carMenus.modelBank.acTempFSFondRange.getValue(), this.carMenus.modelBank.acTemperatureFSFondMetrics);
        this.refreshTemperatureMetricRear(this.carMenus.modelBank.acTempBFSFondRange.getValue(), this.carMenus.modelBank.acTemperatureBFSFondMetrics);
    }

    private void refreshTemperatureMetric(int n, MetricsModelApp metricsModelApp) {
        metricsModelApp.getMetric().setValue(this.tempStart + (float)n * this.tempStep);
        metricsModelApp.setMetric(metricsModelApp.getMetric());
    }

    private void refreshTemperatureMetricRear(int n, MetricsModelApp metricsModelApp) {
        metricsModelApp.getMetric().setValue(this.tempStartRear + (float)n * this.tempStepRear);
        metricsModelApp.setMetric(metricsModelApp.getMetric());
    }

    public void updateACAirVolumeFrontLeft(ACAirVolume aCAirVolume, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393363, (Object)aCAirVolume);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.setAirVolume(aCAirVolume, this.carMenus.modelBank.acAirflowFSRange, this.carMenus.modelBank.acAirflowFsShowAutoChoice);
    }

    private void setAirVolume(ACAirVolume aCAirVolume, RangeModelApp rangeModelApp, ChoiceModelApp choiceModelApp) {
        rangeModelApp.setValue(aCAirVolume.getAirVolume());
        if (aCAirVolume.isAirVolumeAuto()) {
            choiceModelApp.setValue(1);
        } else {
            choiceModelApp.setValue(0);
        }
        rangeModelApp.setLimits(1, 12, 1, aCAirVolume.getAirVolumeRegulated());
    }

    public void updateACAirVolumeFrontRight(ACAirVolume aCAirVolume, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393364, (Object)aCAirVolume);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.setAirVolume(aCAirVolume, this.carMenus.modelBank.acAirflowBFSRange, this.carMenus.modelBank.acAirflowBfsShowAutoChoice);
    }

    public void updateACAirVolumeRearLeft(ACAirVolume aCAirVolume, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393365, (Object)aCAirVolume);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.setAirVolume(aCAirVolume, this.carMenus.modelBank.acAirflowFSFondRange, this.carMenus.modelBank.acAirflowFSFondShowAutoChoice);
    }

    public void updateACAirVolumeRearRight(ACAirVolume aCAirVolume, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393366, (Object)aCAirVolume);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.setAirVolume(aCAirVolume, this.carMenus.modelBank.acAirflowBFSFondRange, this.carMenus.modelBank.acAirflowBFSFondShowAutoChoice);
    }

    public void updateACIndirectAirVentilation(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393367, bl);
        this.carMenus.lcDSIClimate.log(1000000, 393368);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
    }

    public void updateACSetupInfo(ACSetupInfo aCSetupInfo, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393369, (Object)aCSetupInfo);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.lcDSIClimate.log(1000000, 393370);
    }

    public void handleError(int n, int n2, String string) {
        this.carMenus.lcDSIClimate.log(1000000, 393371, (long)n, (long)n2);
        this.carMenus.lcDSIClimate.log(1000000, 393372, (Object)string);
    }

    public void asyncException(int n, String string, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393373, (long)n, (long)n2);
        this.carMenus.lcDSIClimate.log(1000000, 393374, (Object)string);
    }

    public void updateAUXAuxHeater(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393375, bl);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carACSetupEkbtMainAuxHeatingChoice.setValue(bl ? 1 : 0);
    }

    public void updateAUXVentilation(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393376, bl);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.modelBank.carACSetupEkbtMainVentilationChoice.setValue(bl ? 1 : 0);
    }

    public void updateAUXEnginePreHeater(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393377, bl);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.lcDSIClimate.log(1000000, 393378);
    }

    public void updateAUXHeater(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393379, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        int n3 = -1;
        switch (n) {
            case 0: {
                n3 = 0;
                break;
            }
            case 2: {
                n3 = 1;
                break;
            }
            case 1: {
                n3 = 1;
                break;
            }
            default: {
                this.carMenus.lcDSIClimate.log(10000, 393380, (long)n);
                n3 = 0;
            }
        }
        if (n3 != -1) {
            this.carMenus.modelBank.carACSetupEkbtMainAddHeaterChoice.setValue(n3);
        }
    }

    public void updateAUXQuickheater(int n, int n2) {
        this.carMenus.lcDSIClimate.log(1000000, 393381, (long)n);
        if (n2 != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.lcDSIClimate.log(1000000, 393382);
    }

    public void updateACRequestPopupMode(ACPopupRequest aCPopupRequest, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393389, (Object)aCPopupRequest);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.requestPopupImpl(aCPopupRequest.getZoneVl(), aCPopupRequest.getZoneVR(), aCPopupRequest.getZoneHL(), aCPopupRequest.getZoneHR());
    }

    private void setAUXTimerTimer(Date date, Timer timer) {
        Date date2 = ((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate();
        long l = date.getTime() - date2.getTime();
        if (l <= 0L) {
            this.carMenus.lcDSIClimate.log(1000000, 393390);
            return;
        }
        timer.cancel();
        timer.setDelay(l);
        timer.restart();
    }

    public void updateAUXTimer1(AUXTimer aUXTimer, int n) {
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.lcDSIClimate.log(1000000, 393391, (Object)aUXTimer);
        if (aUXTimer.getYear() <= 0) {
            this.carMenus.lcDSIClimate.log(1000000, 393392, (long)aUXTimer.getYear());
        }
        this.responseCalendar.set(aUXTimer.getYear() + 2000, aUXTimer.getMonth() - 1, aUXTimer.getDay(), aUXTimer.getHours(), aUXTimer.getMinutes());
        Date date = this.responseCalendar.getTime();
        Date date2 = ((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate();
        long l = date.getTime() - date2.getTime() / 60000L * 60000L;
        if (l < 0L) {
            this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor.updateAUXTimer1: expired date --> incrementing day");
            Calendar calendar = Calendar.getInstance();
            calendar.setTime(((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate());
            calendar.set(calendar.get(1), calendar.get(2), calendar.get(5), this.responseCalendar.get(11), this.responseCalendar.get(12));
            calendar.add(5, 1);
            Date date3 = calendar.getTime();
            this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor.updateAUXTimer1: set new timer 1, date = %1", (Object)date3);
            ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric()).setDate(date3);
            this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.setMetric((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric());
            this.timer1Set = true;
            this.setAUXTimerTimer(date3, this.auxTimer1Expired);
            this.setTimer(1, ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric()).getDate());
        } else {
            this.carMenus.logChannel.log(10000000, 393394, (Object)date);
            ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric()).setDate(date);
            this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.setMetric((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics.getMetric());
            this.timer1Set = true;
            this.setAUXTimerTimer(date, this.auxTimer1Expired);
        }
    }

    public void updateAUXTimer2(AUXTimer aUXTimer, int n) {
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.lcDSIClimate.log(1000000, 393395, (Object)aUXTimer);
        if (aUXTimer.getYear() <= 0) {
            this.carMenus.lcDSIClimate.log(1000000, 393396, (long)aUXTimer.getYear());
        }
        this.responseCalendar.set(aUXTimer.getYear() + 2000, aUXTimer.getMonth() - 1, aUXTimer.getDay(), aUXTimer.getHours(), aUXTimer.getMinutes());
        Date date = this.responseCalendar.getTime();
        Date date2 = ((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate();
        long l = date.getTime() - date2.getTime() / 60000L * 60000L;
        if (l < 0L) {
            this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor.updateAUXTimer2: expired date --> incrementing day");
            Calendar calendar = Calendar.getInstance();
            calendar.setTime(((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate());
            calendar.set(calendar.get(1), calendar.get(2), calendar.get(5), this.responseCalendar.get(11), this.responseCalendar.get(12));
            calendar.add(5, 1);
            Date date3 = calendar.getTime();
            this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor.updateAUXTimer2: set new timer 2, date = %1", (Object)date3);
            ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric()).setDate(date3);
            this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.setMetric((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric());
            this.timer2Set = true;
            this.setAUXTimerTimer(date3, this.auxTimer2Expired);
            this.setTimer(2, ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric()).getDate());
        } else {
            this.carMenus.logChannel.log(10000000, 393397, (Object)date);
            ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric()).setDate(date);
            this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.setMetric((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics.getMetric());
            this.timer2Set = true;
            this.setAUXTimerTimer(date, this.auxTimer2Expired);
        }
    }

    public void updateAUXTimer3(AUXTimer aUXTimer, int n) {
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.carMenus.lcDSIClimate.log(1000000, 393398, (Object)aUXTimer);
        if (aUXTimer.getYear() <= 0) {
            this.carMenus.lcDSIClimate.log(1000000, 393399, (long)aUXTimer.getYear());
        }
        this.responseCalendar.set(aUXTimer.getYear() + 2000, aUXTimer.getMonth() - 1, aUXTimer.getDay(), aUXTimer.getHours(), aUXTimer.getMinutes());
        Date date = this.responseCalendar.getTime();
        Date date2 = ((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate();
        long l = date.getTime() - date2.getTime() / 60000L * 60000L;
        if (l < 0L) {
            this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor.updateAUXTimer3: expired date --> incrementing day");
            Calendar calendar = Calendar.getInstance();
            calendar.setTime(((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate());
            calendar.set(calendar.get(1), calendar.get(2), calendar.get(5), this.responseCalendar.get(11), this.responseCalendar.get(12));
            calendar.add(5, 1);
            Date date3 = calendar.getTime();
            this.carMenus.lcDSIClimate.log(1000000, "ClimateProcessor.updateAUXTimer3: set new timer 3, date = %1", (Object)date3);
            ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric()).setDate(date3);
            this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.setMetric((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric());
            this.timer3Set = true;
            this.setAUXTimerTimer(date3, this.auxTimer3Expired);
            this.setTimer(3, ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric()).getDate());
        } else {
            this.carMenus.logChannel.log(10000000, 393400, (Object)date);
            ((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric()).setDate(date);
            this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.setMetric((DateMetric)this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics.getMetric());
            this.timer3Set = true;
            this.setAUXTimerTimer(date, this.auxTimer3Expired);
        }
    }

    public void updateACStgONOffState(boolean bl, int n) {
        this.carMenus.lcDSIClimate.log(1000000, 393401, bl);
        if (n != 1) {
            this.carMenus.lcDSIClimate.log(1000000, 393301);
            return;
        }
        this.climateOn = bl;
        this.configureTemperatureInStatusBar();
    }

    void updateMenuEntryStates() {
        this.carMenus.logChannel.log(1000000, 393402);
        this.updateACMenuEntryStates();
        this.updateAUXHeaterMenuEntryStates();
    }

    public void fireTimer(Timer timer) {
        DateMetric dateMetric;
        MetricsModelApp metricsModelApp = null;
        int n = 0;
        if (timer == this.auxTimer1Expired) {
            metricsModelApp = this.carMenus.modelBank.carACSetupEkbtMainTimer1Metrics;
            n = 1;
        } else if (timer == this.auxTimer2Expired) {
            metricsModelApp = this.carMenus.modelBank.carACSetupEkbtMainTimer2Metrics;
            n = 2;
        } else if (timer == this.auxTimer3Expired) {
            metricsModelApp = this.carMenus.modelBank.carACSetupEkbtMainTimer3Metrics;
            n = 3;
        }
        if (metricsModelApp != null) {
            dateMetric = (DateMetric)metricsModelApp.getMetric();
            Date date = dateMetric.getDate();
            this.auxTimerExpiredCalendar.setTime(date);
            this.auxTimerExpiredCalendar.add(5, 1);
            dateMetric.setDate(this.auxTimerExpiredCalendar.getTime());
            metricsModelApp.setMetric(dateMetric);
            this.setTimer(n, this.auxTimerExpiredCalendar.getTime());
        }
    }

    public void cancelTimer(Timer timer) {
    }

    private static class PopinZoneSM {
        private static final int POPIN_STATE_INIT = 0;
        private static final int POPIN_STATE_FADEIN = 1;
        private static final int POPIN_STATE_VISIBLE = 2;
        private static final int POPIN_STATE_FADEOUT = 3;
        HMIServicePopin hmiService;
        int terminal;
        int state;
        int currentPopinId;
        int nextPopinId;
        String name;
        LogChannel lc;

        public PopinZoneSM(HMIServicePopin hMIServicePopin, int n, String string, LogChannel logChannel) {
            this.hmiService = hMIServicePopin;
            this.terminal = n;
            this.state = 0;
            this.name = string;
            this.lc = logChannel;
            if (this.lc == null) {
                this.lc = Framework.getLogChannelFactory().getLogChannel("App.CarMenus.DSI.Climate");
            }
        }

        public synchronized void showPopin(int n) {
            switch (this.state) {
                case 0: {
                    this.hmiService.showPopin(this.terminal, n);
                    this.currentPopinId = n;
                    this.state = 1;
                    break;
                }
                case 1: {
                    if (n != this.currentPopinId) {
                        this.nextPopinId = n;
                    }
                    break;
                }
                case 2: {
                    if (n != this.currentPopinId) {
                        this.hmiService.replacePopin(this.terminal, this.currentPopinId, n);
                        this.currentPopinId = n;
                    }
                    break;
                }
                case 3: {
                    this.hmiService.showPopin(this.terminal, n);
                    this.currentPopinId = n;
                    this.state = 1;
                    break;
                }
                default:
            }
        }

        public synchronized void hidePopin(int n) {
            switch (this.state) {
                case 0: {
                    this.lc.log(1000000, 393383, (Object)this.name);
                    break;
                }
                case 1: {
                    this.nextPopinId = 0;
                    this.hmiService.removePopin(this.terminal, this.currentPopinId);
                    this.state = 3;
                    break;
                }
                case 2: {
                    this.nextPopinId = 0;
                    this.hmiService.removePopin(this.terminal, this.currentPopinId);
                    this.state = 3;
                    break;
                }
                case 3: {
                    break;
                }
                default:
            }
        }

        public synchronized void popinVisible(int n) {
            if (n != this.currentPopinId) {
                return;
            }
            switch (this.state) {
                case 0: {
                    this.lc.log(1000000, 393384, (Object)this.name);
                    break;
                }
                case 1: {
                    if (this.nextPopinId != 0) {
                        this.hmiService.replacePopin(this.terminal, this.currentPopinId, this.nextPopinId);
                        this.currentPopinId = this.nextPopinId;
                        this.nextPopinId = 0;
                    }
                    this.state = 2;
                    break;
                }
                case 2: {
                    this.lc.log(1000000, 393385, (Object)this.name);
                    break;
                }
                case 3: {
                    this.lc.log(1000000, 393386, (Object)this.name);
                    break;
                }
                default:
            }
        }

        public synchronized void popinRemoved(int n) {
            if (n != this.currentPopinId) {
                return;
            }
            this.currentPopinId = 0;
            switch (this.state) {
                case 0: {
                    this.lc.log(1000000, 393387, (Object)this.name);
                    break;
                }
                case 1: {
                    this.lc.log(1000000, 393388, (Object)this.name);
                    this.state = 0;
                    break;
                }
                case 2: {
                    this.state = 0;
                    break;
                }
                case 3: {
                    this.state = 0;
                    break;
                }
                default:
            }
        }
    }
}

