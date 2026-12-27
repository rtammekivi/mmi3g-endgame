/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.MetricsListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.view.IDisplayManager;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.metrics.Consumption;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.metrics.Distance;
import de.audi.atip.metrics.Pressure;
import de.audi.atip.metrics.Speed;
import de.audi.atip.metrics.Temperature;
import de.audi.atip.metrics.Volume;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.combi.app.LatinText;
import de.audi.tghu.fwhmi.AndroidAutoLink;
import de.audi.tghu.settings.app.Activator;
import de.audi.tghu.settings.app.CombiProcessor;
import de.audi.tghu.settings.app.DiagnosisHandler;
import de.audi.tghu.settings.app.LanguageProcessor;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.ie.ExportPasswordHandler;
import de.audi.tghu.tone.app.volume.popup.VolumePopup;
import java.io.File;
import java.util.Calendar;
import java.util.Date;
import org.dsi.ifc.carkombi.DSICarKombi;
import de.audi.atip.metrics.Metrics;
import de.audi.atip.hmi.model.ListCell;

public class AppSettings
implements HMIApplication,
ButtonListener,
ListListener,
ChoiceListener,
TimerListener,
MessageListener,
MetricsListener,
PowerEventListener,
RangeListener {
    static boolean SIMULATION = false;
    private static AppSettings instance;
    private static final String NAVMAPS_OFF_FILE = "/HBpersistence/navmaps_off";
    private static final String A2DP_SBC_FILE = "/HBpersistence/a2dp_sbc";
    private static final String KEYLESS_START_FILE = "/HBpersistence/keyless_start";
    private static final String KEYLESS_STAY_FILE = "/HBpersistence/keyless_stay";
    private final boolean bootNavMapsOff = new File(NAVMAPS_OFF_FILE).exists();
    private final boolean bootA2dpSbc = new File(A2DP_SBC_FILE).exists();
    public final LogChannel logSettingsHMI;
    public final LogChannel logSettingsMain;
    public final LogChannel logdefault;
    public final LogChannel logSettingsDSICombi;
    public final LogChannel logSettingsDSITime;
    public final SettingsModelBank modelPool;
    private MessageDistributor msgDis;
    protected Timer skinChangeTimer;
    protected String skinChangeTimerName = "skinChangeTimerName";
    private String newSkin;
    DSICarKombi dsiCarKombi;
    CombiProcessor combiProcessor;
    GpsClock gpsClock;
    LanguageProcessor languageProcessor;
    int lastmodeBrightness = -1;
    private Calendar dateCalendar = Calendar.getInstance();
    private Calendar timeCalendar = Calendar.getInstance();
    private Calendar resultCalendar = Calendar.getInstance();

    private AppSettings(Activator activator) {
        LogChannelFactory logChannelFactory = activator.getLogChannelFactory();
        this.logSettingsHMI = logChannelFactory.getLogChannel("App.Settings.HMI");
        this.logSettingsMain = logChannelFactory.getLogChannel("App.Settings.Main");
        this.logSettingsDSICombi = logChannelFactory.getLogChannel("App.Settings.DSI.Combi");
        this.logSettingsDSITime = logChannelFactory.getLogChannel("App.Settings.DSI.Time");
        this.logdefault = logChannelFactory.getLogChannel("Fw.default");
        this.modelPool = ModelAccess.getModels();
        this.languageProcessor = new LanguageProcessor(this, this.logSettingsMain, this.logSettingsDSICombi);
        this.setCapabilityState(this.modelPool.settingsResetSelectionAvailableChoice, 1);
        this.fillModels();
        this.languageProcessor.fillModels();
        this.modelPool.languageList.setListListener(this.languageProcessor);
        this.modelPool.settingsLangStartSwitchingButton.setButtonListener(this.languageProcessor);
        this.modelPool.abortSetLanguageButton.setButtonListener(this.languageProcessor);
        this.modelPool.tempSettigsActiveNeverAskAgainButton.setButtonListener(this.languageProcessor);
        this.modelPool.tempSettingsActiveLoadNowButton.setButtonListener(this.languageProcessor);
        this.modelPool.dlCustInitCustomerUpdateButton.setButtonListener(this);
        this.modelPool.skinList.setListListener(this);
        this.modelPool.loggingActiveChoice.setChoiceListener(this);
        this.modelPool.androidAutoChoice.setChoiceListener(this);
        this.modelPool.androidAutoChoice.setValue(AndroidAutoLink.enabled() ? 1 : 0);
        this.modelPool.navMapsChoice.setChoiceListener(this);
        this.modelPool.navMapsChoice.setValue(this.bootNavMapsOff ? 0 : 1);
        this.modelPool.aacChoice.setChoiceListener(this);
        this.modelPool.aacChoice.setValue(this.bootA2dpSbc ? 0 : 1);
        this.modelPool.restartPendingChoice.setValue(0);
        this.modelPool.volumePopupChoice.setChoiceListener(this);
        this.modelPool.volumePopupChoice.setValue(VolumePopup.isEnabled() ? 1 : 0);
        this.modelPool.clusterLatinChoice.setChoiceListener(this);
        this.modelPool.clusterLatinChoice.setValue(LatinText.isEnabled() ? 1 : 0);
        this.modelPool.keylessStartChoice.setChoiceListener(this);
        this.modelPool.keylessStartChoice.setValue(new File(KEYLESS_START_FILE).exists() ? 1 : 0);
        this.modelPool.keylessStayChoice.setChoiceListener(this);
        this.modelPool.keylessStayChoice.setValue(new File(KEYLESS_STAY_FILE).exists() ? 1 : 0);
        this.modelPool.settingsTimeMetrics.setMetricsListener(this);
        this.modelPool.settingsDateMetrics.setMetricsListener(this);
        this.modelPool.settingsTimeTimeSourceChoice.setChoiceListener(this);
        this.modelPool.settingsTimeDateFormatChoice.setChoiceListener(this);
        this.modelPool.settingsTimeTimeFormatChoice.setChoiceListener(this);
        if (Framework.getStartupManager().getLastmodeDistance() == 1) {
            this.modelPool.settingsUnitsDistanceChoice.setValue(0);
            Distance.setSystemUnit(1);
        } else {
            this.modelPool.settingsUnitsDistanceChoice.setValue(1);
            Distance.setSystemUnit(2);
        }
        if (Framework.getStartupManager().getLastmodePressure() == 1) {
            this.modelPool.settingsUnitsPressureChoice.setValue(0);
            Pressure.setSystemUnit(1);
        } else {
            this.modelPool.settingsUnitsPressureChoice.setValue(1);
            Pressure.setSystemUnit(2);
        }
        if (Framework.getStartupManager().getLastmodeSpeed() == 1) {
            this.modelPool.settingsUnitsSpeedChoice.setValue(0);
            Speed.setSystemUnit(1);
        } else {
            this.modelPool.settingsUnitsSpeedChoice.setValue(1);
            Speed.setSystemUnit(2);
        }
        if (Framework.getStartupManager().getLastmodeTemperature() == 1) {
            this.modelPool.settingsUnitsTemperatureChoice.setValue(0);
            Temperature.setSystemUnit(1);
        } else {
            this.modelPool.settingsUnitsTemperatureChoice.setValue(1);
            Temperature.setSystemUnit(2);
        }
        int n = Framework.getStartupManager().getLastmodeConsumption();
        switch (n) {
            case 2: {
                this.modelPool.settingsUnitsConsumptionChoice.setValue(0);
                Consumption.setSystemUnit(2);
                break;
            }
            case 3: {
                this.modelPool.settingsUnitsVolumeChoice.setValue(1);
                Consumption.setSystemUnit(3);
                break;
            }
            case 1: {
                this.modelPool.settingsUnitsVolumeChoice.setValue(2);
                Consumption.setSystemUnit(1);
                break;
            }
            case 4: {
                this.modelPool.settingsUnitsVolumeChoice.setValue(3);
                Consumption.setSystemUnit(4);
                break;
            }
            default:
        }
        int n2 = Framework.getStartupManager().getLastmodeVolume();
        switch (n2) {
            case 1: {
                this.modelPool.settingsUnitsVolumeChoice.setValue(0);
                Volume.setSystemUnit(1);
                break;
            }
            case 2: {
                this.modelPool.settingsUnitsVolumeChoice.setValue(1);
                Volume.setSystemUnit(2);
                break;
            }
            case 3: {
                this.modelPool.settingsUnitsVolumeChoice.setValue(2);
                Volume.setSystemUnit(3);
                break;
            }
            default:
        }
        this.modelPool.settingsUnitsDistanceChoice.setChoiceListener(this);
        this.modelPool.settingsUnitsPressureChoice.setChoiceListener(this);
        this.modelPool.settingsUnitsSpeedChoice.setChoiceListener(this);
        this.modelPool.settingsUnitsTemperatureChoice.setChoiceListener(this);
        this.modelPool.settingsUnitsConsumptionChoice.setChoiceListener(this);
        this.modelPool.settingsUnitsVolumeChoice.setChoiceListener(this);
        this.setCurrentModelValues();
        this.languageProcessor.setCurrentModelValues();
        this.modelPool.defaultSettingsConfirmButton.setButtonListener(this);
        this.modelPool.settingsResetAllChoice.setChoiceListener(this);
        this.modelPool.settingsResetAdrChoice.setChoiceListener(this);
        this.modelPool.settingsResetBluetoothChoice.setChoiceListener(this);
        this.modelPool.settingsResetCDChoice.setChoiceListener(this);
        this.modelPool.settingsResetMediaChoice.setButtonListener(this);
        this.modelPool.settingsResetMediathekChoice.setButtonListener(this);
        this.modelPool.settingsResetMMIChoice.setChoiceListener(this);
        this.modelPool.settingsResetNavMemoryChoice.setChoiceListener(this);
        this.modelPool.settingsResetNavSettingsChoice.setChoiceListener(this);
        this.modelPool.settingsResetSDSChoice.setChoiceListener(this);
        this.modelPool.settingsResetSoundChoice.setChoiceListener(this);
        this.modelPool.settingsResetTVAVChoice.setChoiceListener(this);
        this.modelPool.settingsResetTelephoneChoice.setChoiceListener(this);
        this.modelPool.settingsResetTunerChoice.setChoiceListener(this);
        this.modelPool.settingsResetSelectionButton.setButtonListener(this);
        this.gpsClock = new GpsClock(this);
        this.modelPool.timeZoneChoice.setChoiceListener(this);
        this.showTimeZone();
        this.modelPool.summerTimeChoice.setChoiceListener(this);
        this.modelPool.summerTimeChoice.setValue(this.gpsClock.getSummer() ? 0 : 1);
        this.combiProcessor = new CombiProcessor(this);
        this.modelPool.displayBrightnessRange.setLimits(0, 10, 1, 5);
        this.modelPool.displayBrightnessRange.setRangeListener(this);
        this.modelPool.displayBrightnessRange.setValue(Framework.getStartupManager().getLastmodeBrightness() / 10);
        this.modelPool.displayBrightnessRange.setButtonListener(this);
        this.modelPool.displaySetupMainShutoffButton.setButtonListener(this);
        new DiagnosisHandler(this);
        new ExportPasswordHandler(this);
        if (SIMULATION) {
            System.out.println("############################################################");
            System.out.println("##########  AppSettings: Simulation mode ...      ##########");
            System.out.println("############################################################");
        }
    }

    private void fillModels() {
        String[] stringArray = new String[]{"Audi Classic", "Audi Evolution"};
        for (int i = 0; i < stringArray.length; ++i) {
            this.modelPool.skinList.addRow(new TextListCell(stringArray[i]));
        }
    }

    private void setCurrentModelValues() {
        this.setSkinModelValue(this.getSkinIndex());
        this.setLoggingModelValue(this.getLoggingIndex());
        Framework.getSysApp();
        long l = SysApp.getCurrentTime();
        ((DateMetric)this.modelPool.settingsTimeMetrics.getMetric()).setDate(l);
        ((DateMetric)this.modelPool.settingsDateMetrics.getMetric()).setDate(l);
        this.modelPool.settingsUnitsDistanceChoice.setValue(this.getUnitsDistanceIndex());
        this.modelPool.settingsUnitsSpeedChoice.setValue(this.getUnitsSpeedIndex());
        this.modelPool.settingsUnitsTemperatureChoice.setValue(this.getUnitsTemperatureIndex());
        this.modelPool.settingsUnitsPressureChoice.setValue(this.getUnitsPressureIndex());
    }

    private void setSkinModelValue(int n) {
        if (n >= 0 && n < this.modelPool.skinList.getLength()) {
            this.modelPool.skinList.setSelected(n);
        }
    }

    private void setLoggingModelValue(int n) {
        this.modelPool.loggingActiveChoice.setValue(n);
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

    public static AppSettings getInstance(Activator activator) {
        if (instance == null) {
            instance = new AppSettings(activator);
        }
        return instance;
    }

    public static AppSettings getInstance() {
        return instance;
    }

    public void deinit(LogChannelFactory logChannelFactory) {
        logChannelFactory.deleteChannel("AppSettings.HMI");
        logChannelFactory.deleteChannel("AppSettings.Main");
        instance = null;
    }

    public int getId() {
        return 11;
    }

    public HMIModel[] getModels() {
        return null;
    }

    public HMIModel getModel(int n) {
        return this.modelPool.getModel(n);
    }

    public void itemSelected(int n, int n2, int n3) {
        this.logSettingsHMI.log(10000000, 720974, (long)n, (long)n2);
        block0 : switch (n) {
            case 110141: {
                switch (n2) {
                    case 0: {
                        this.setSkin("Classic");
                        break;
                    }
                    case 1: {
                        this.setSkin("Evolution");
                        break;
                    }
                    default:
                }
                this.setSkinModelValue(n2);
                break;
            }
            case 110080: {
                switch (n2) {
                    case 0: {
                        this.setLogging(false);
                        break;
                    }
                    case 1: {
                        this.setLogging(true);
                        break;
                    }
                    default:
                }
                this.setLoggingModelValue(n2);
                break;
            }
            case 110199: {
                AndroidAutoLink.setEnabled(n2 == 1);
                this.modelPool.androidAutoChoice.setValue(n2);
                break;
            }
            case 110200: {
                AppSettings.setFlag(NAVMAPS_OFF_FILE, n2 != 1);
                this.modelPool.navMapsChoice.setValue(n2);
                this.updateRestartPending();
                break;
            }
            case 110201: {
                AppSettings.setFlag(A2DP_SBC_FILE, n2 != 1);
                this.modelPool.aacChoice.setValue(n2);
                this.updateRestartPending();
                break;
            }
            case 110203: {
                this.gpsClock.setZoneIndex(n2);
                this.showTimeZone();
                break;
            }
            case 110204: {
                this.gpsClock.setSummer(n2 == 0);
                this.modelPool.summerTimeChoice.setValue(n2);
                break;
            }
            case 110207: {
                LatinText.setEnabled(n2 == 1);
                this.modelPool.clusterLatinChoice.setValue(n2);
                break;
            }
            case 110206: {
                VolumePopup.setEnabled(n2 == 1);
                this.modelPool.volumePopupChoice.setValue(n2);
                break;
            }
            case 110208: {
                AppSettings.setFlag(KEYLESS_START_FILE, n2 == 1);
                this.modelPool.keylessStartChoice.setValue(n2);
                break;
            }
            case 110209: {
                AppSettings.setFlag(KEYLESS_STAY_FILE, n2 == 1);
                this.modelPool.keylessStayChoice.setValue(n2);
                break;
            }
            case 110131: {
                this.combiProcessor.setDistanceUnit(n2);
                if (SIMULATION) {
                    this.modelPool.settingsUnitsDistanceChoice.setValue(n2);
                }
                break;
            }
            case 110135: {
                this.combiProcessor.setDistanceSpeedUnit(n2);
                if (SIMULATION) {
                    this.modelPool.settingsUnitsSpeedChoice.setValue(n2);
                }
                break;
            }
            case 110137: {
                this.combiProcessor.setTemperatureUnit(n2);
                if (SIMULATION) {
                    this.modelPool.settingsUnitsTemperatureChoice.setValue(n2);
                }
                break;
            }
            case 110133: {
                this.combiProcessor.setPressureUnit(n2);
                if (SIMULATION) {
                    this.modelPool.settingsUnitsPressureChoice.setValue(n2);
                }
                break;
            }
            case 110129: {
                this.combiProcessor.setConsumptionUnit(n2);
                if (SIMULATION) {
                    this.modelPool.settingsUnitsConsumptionChoice.setValue(n2);
                }
                break;
            }
            case 110139: {
                this.combiProcessor.setVolumeUnit(n2);
                if (SIMULATION) {
                    this.modelPool.settingsUnitsVolumeChoice.setValue(n2);
                }
                break;
            }
            case 110128: {
                switch (n2) {
                    case 0: {
                        break;
                    }
                    case 1: {
                        break;
                    }
                    default:
                }
                this.combiProcessor.selectClockSource(n2);
                if (SIMULATION) {
                    this.modelPool.settingsTimeTimeSourceChoice.setValue(n2);
                }
                if (SIMULATION) {
                    switch (n2) {
                        case 0: {
                            this.modelPool.settingsTimeMetrics.setStatus(0);
                            this.modelPool.settingsDateMetrics.setStatus(0);
                            break block0;
                        }
                        case 2: {
                            break block0;
                        }
                        case 1: {
                            this.modelPool.settingsTimeMetrics.setStatus(1);
                            this.modelPool.settingsDateMetrics.setStatus(1);
                            break block0;
                        }
                    }
                }
                break;
            }
            case 110126: {
                this.combiProcessor.setDateFormat(n2);
                if (SIMULATION) {
                    this.modelPool.settingsTimeDateFormatChoice.setValue(n2);
                }
                break;
            }
            case 110127: {
                this.combiProcessor.setClockFormat(n2);
                if (SIMULATION) {
                    this.modelPool.settingsTimeTimeFormatChoice.setValue(n2);
                }
                break;
            }
            case 110110: {
                switch (n2) {
                    case 0: {
                        this.modelPool.settingsResetAdrChoice.setValue(0);
                        this.modelPool.settingsResetBluetoothChoice.setValue(0);
                        this.modelPool.settingsResetCDChoice.setValue(0);
                        this.modelPool.settingsResetMediaChoice.setValue(0);
                        this.modelPool.settingsResetMediathekChoice.setValue(0);
                        this.modelPool.settingsResetMMIChoice.setValue(0);
                        this.modelPool.settingsResetNavMemoryChoice.setValue(0);
                        this.modelPool.settingsResetNavSettingsChoice.setValue(0);
                        this.modelPool.settingsResetSDSChoice.setValue(0);
                        this.modelPool.settingsResetSoundChoice.setValue(0);
                        this.modelPool.settingsResetTVAVChoice.setValue(0);
                        this.modelPool.settingsResetTelephoneChoice.setValue(0);
                        this.modelPool.settingsResetTunerChoice.setValue(0);
                        this.setCapabilityState(this.modelPool.settingsResetSelectionAvailableChoice, 1);
                        break;
                    }
                    case 1: {
                        this.modelPool.settingsResetAdrChoice.setValue(1);
                        this.modelPool.settingsResetBluetoothChoice.setValue(1);
                        this.modelPool.settingsResetCDChoice.setValue(1);
                        this.modelPool.settingsResetMediaChoice.setValue(1);
                        this.modelPool.settingsResetMediathekChoice.setValue(1);
                        this.modelPool.settingsResetMMIChoice.setValue(1);
                        this.modelPool.settingsResetNavMemoryChoice.setValue(1);
                        this.modelPool.settingsResetNavSettingsChoice.setValue(1);
                        this.modelPool.settingsResetSDSChoice.setValue(1);
                        this.modelPool.settingsResetSoundChoice.setValue(1);
                        this.modelPool.settingsResetTVAVChoice.setValue(1);
                        this.modelPool.settingsResetTelephoneChoice.setValue(1);
                        this.modelPool.settingsResetTunerChoice.setValue(1);
                        this.setCapabilityState(this.modelPool.settingsResetSelectionAvailableChoice, 2);
                        break;
                    }
                    default:
                }
                this.modelPool.settingsResetAllChoice.setValue(n2);
                break;
            }
            case 110109: {
                this.modelPool.settingsResetAdrChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110111: {
                this.modelPool.settingsResetBluetoothChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110112: {
                this.modelPool.settingsResetCDChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110179: {
                this.modelPool.settingsResetMediathekChoice.setValue(n2);
                if (n2 == 1) {
                    this.modelPool.settingsResetMediaChoice.setValue(n2);
                }
                this.checkResetAll(n2);
                break;
            }
            case 110180: {
                this.modelPool.settingsResetMediaChoice.setValue(n2);
                if (n2 == 0) {
                    this.modelPool.settingsResetMediathekChoice.setValue(n2);
                }
                this.checkResetAll(n2);
                break;
            }
            case 110113: {
                this.modelPool.settingsResetMMIChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110114: {
                this.modelPool.settingsResetNavMemoryChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110115: {
                this.modelPool.settingsResetNavSettingsChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110116: {
                this.modelPool.settingsResetSDSChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110119: {
                this.modelPool.settingsResetSoundChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110120: {
                this.modelPool.settingsResetTVAVChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110121: {
                this.modelPool.settingsResetTelephoneChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            case 110122: {
                this.modelPool.settingsResetTunerChoice.setValue(n2);
                this.checkResetAll(n2);
                break;
            }
            default: {
                this.logSettingsMain.log(100000, 720975, (long)n);
            }
        }
    }

    private void checkResetAll(int n) {
        if (n == 0) {
            this.modelPool.settingsResetAllChoice.setValue(0);
        } else if (this.modelPool.settingsResetAdrChoice.getValue() == 1 && this.modelPool.settingsResetBluetoothChoice.getValue() == 1 && this.modelPool.settingsResetCDChoice.getValue() == 1 && this.modelPool.settingsResetMediaChoice.getValue() == 1 && this.modelPool.settingsResetMediathekChoice.getValue() == 1 && this.modelPool.settingsResetMMIChoice.getValue() == 1 && this.modelPool.settingsResetNavMemoryChoice.getValue() == 1 && this.modelPool.settingsResetNavSettingsChoice.getValue() == 1 && this.modelPool.settingsResetSDSChoice.getValue() == 1 && this.modelPool.settingsResetSoundChoice.getValue() == 1 && this.modelPool.settingsResetTVAVChoice.getValue() == 1 && this.modelPool.settingsResetTelephoneChoice.getValue() == 1 && this.modelPool.settingsResetTunerChoice.getValue() == 1) {
            this.modelPool.settingsResetAllChoice.setValue(1);
        }
        if (this.modelPool.settingsResetAdrChoice.getValue() == 1 || this.modelPool.settingsResetBluetoothChoice.getValue() == 1 || this.modelPool.settingsResetCDChoice.getValue() == 1 || this.modelPool.settingsResetMediaChoice.getValue() == 1 || this.modelPool.settingsResetMediathekChoice.getValue() == 1 || this.modelPool.settingsResetMMIChoice.getValue() == 1 || this.modelPool.settingsResetNavMemoryChoice.getValue() == 1 || this.modelPool.settingsResetNavSettingsChoice.getValue() == 1 || this.modelPool.settingsResetSDSChoice.getValue() == 1 || this.modelPool.settingsResetSoundChoice.getValue() == 1 || this.modelPool.settingsResetTVAVChoice.getValue() == 1 || this.modelPool.settingsResetTelephoneChoice.getValue() == 1 || this.modelPool.settingsResetTunerChoice.getValue() == 1) {
            this.setCapabilityState(this.modelPool.settingsResetSelectionAvailableChoice, 2);
        } else {
            this.setCapabilityState(this.modelPool.settingsResetSelectionAvailableChoice, 1);
        }
    }

    private void deselectAllResets() {
        this.modelPool.settingsResetAdrChoice.setValue(0);
        this.modelPool.settingsResetBluetoothChoice.setValue(0);
        this.modelPool.settingsResetCDChoice.setValue(0);
        this.modelPool.settingsResetMediaChoice.setValue(0);
        this.modelPool.settingsResetMediathekChoice.setValue(0);
        this.modelPool.settingsResetMMIChoice.setValue(0);
        this.modelPool.settingsResetNavMemoryChoice.setValue(0);
        this.modelPool.settingsResetNavSettingsChoice.setValue(0);
        this.modelPool.settingsResetSDSChoice.setValue(0);
        this.modelPool.settingsResetSoundChoice.setValue(0);
        this.modelPool.settingsResetTVAVChoice.setValue(0);
        this.modelPool.settingsResetTelephoneChoice.setValue(0);
        this.modelPool.settingsResetTunerChoice.setValue(0);
        this.setCapabilityState(this.modelPool.settingsResetSelectionAvailableChoice, 1);
        this.modelPool.settingsResetAllChoice.setValue(0);
    }

    public void decrement(int n, int n2) {
        this.logSettingsHMI.log(10000000, 720976, (long)n, (long)n2);
        switch (n) {
            case 110077: {
                int n3 = this.modelPool.displayBrightnessRange.getValue() - n2;
                if (n3 < 0) {
                    n3 = 0;
                }
                HMIService hMIService;
                if ((hMIService = Activator.hmiService) != null) {
                    IDisplayManager iDisplayManager = hMIService.getDisplayManager();
                    this.logSettingsHMI.log(1000000, 720977, (long)n3);
                    iDisplayManager.setDisplayBrightness(0, n3 * 10);
                    this.lastmodeBrightness = n3 * 10;
                }
                this.modelPool.displayBrightnessRange.setValue(n3);
                break;
            }
            default: {
                this.logSettingsHMI.log(10000, 720978, (long)n, (long)n2);
            }
        }
    }

    public void increment(int n, int n2) {
        this.logSettingsHMI.log(10000000, 720979, (long)n, (long)n2);
        switch (n) {
            case 110077: {
                int n3 = this.modelPool.displayBrightnessRange.getValue() + n2;
                if (n3 > 10) {
                    n3 = 10;
                }
                HMIService hMIService;
                if ((hMIService = Activator.hmiService) != null) {
                    IDisplayManager iDisplayManager = hMIService.getDisplayManager();
                    this.logSettingsHMI.log(1000000, 720980, (long)n3);
                    iDisplayManager.setDisplayBrightness(0, n3 * 10);
                    this.lastmodeBrightness = n3 * 10;
                }
                this.modelPool.displayBrightnessRange.setValue(n3);
                break;
            }
            default: {
                this.logSettingsHMI.log(10000, 720981, (long)n, (long)n2);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void keyPressed(int n) {
        this.logSettingsHMI.log(10000000, 720982, (long)n);
        switch (n) {
            case 110117: {
                this.logSettingsHMI.log(10000000, 720983);
                this.modelPool.settingsResetSelectionButton.fireEvent(0);
                break;
            }
            case 110077: {
                this.logSettingsHMI.log(10000000, 720984);
                this.modelPool.displayBrightnessRange.fireEvent(0);
                break;
            }
            case 110078: {
                this.logSettingsHMI.log(10000000, 720985);
                Framework.getPowerManager().displayButtonTyped();
                this.modelPool.displaySetupMainShutoffButton.fireEvent(0);
                break;
            }
            default: {
                this.logSettingsHMI.log(100000, 720986, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        this.logSettingsHMI.log(10000000, 720987, (long)n);
        switch (n) {
            case 110151: {
                Framework.getCustomerUpdateManager().startCustomerUpdate(false);
                this.modelPool.dlCustInitCustomerUpdateButton.fireEvent(0);
                break;
            }
            case 110076: {
                if (this.modelPool.settingsResetAdrChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(33);
                }
                if (this.modelPool.settingsResetBluetoothChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(23);
                }
                if (this.modelPool.settingsResetCDChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(24);
                }
                if (this.modelPool.settingsResetMediathekChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(39);
                } else if (this.modelPool.settingsResetMediaChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(40);
                }
                if (this.modelPool.settingsResetMMIChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(25);
                }
                if (this.modelPool.settingsResetNavMemoryChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(26);
                }
                if (this.modelPool.settingsResetNavSettingsChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(27);
                }
                if (this.modelPool.settingsResetSDSChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(28);
                }
                if (this.modelPool.settingsResetSoundChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(29);
                }
                if (this.modelPool.settingsResetTVAVChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(30);
                }
                if (this.modelPool.settingsResetTelephoneChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(31);
                }
                if (this.modelPool.settingsResetTunerChoice.getValue() == 1) {
                    Framework.getMessageDistributor().sendMessage(32);
                }
                this.deselectAllResets();
                this.modelPool.defaultSettingsConfirmButton.fireEvent(0);
                break;
            }
            default:
        }
    }

    public ButtonModelGUI getVirtualButton(int n) {
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void popupVisible(int n) {
        this.logSettingsHMI.log(10000000, 720988, (long)n);
    }

    public void popupHidden(int n) {
        this.logSettingsHMI.log(10000000, 720989, (long)n);
    }

    public void popupRemoved(int n) {
        this.logSettingsHMI.log(10000000, 720990, (long)n);
    }

    public void screenVisible(int n) {
    }

    public void screenHidden(int n) {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    private static void setFlag(String string, boolean bl) {
        try {
            File file = new File(string);
            if (bl) {
                file.createNewFile();
            } else {
                file.delete();
            }
        }
        catch (Throwable throwable) {
        }
    }

    private void updateRestartPending() {
        boolean bl = this.modelPool.navMapsChoice.getValue() != (this.bootNavMapsOff ? 0 : 1) || this.modelPool.aacChoice.getValue() != (this.bootA2dpSbc ? 0 : 1);
        this.modelPool.restartPendingChoice.setValue(bl ? 1 : 0);
    }

    private void setSkin(String string) {
        this.logSettingsHMI.log(10000000, 720991, (Object)string);
        HMIService hMIService = Activator.hmiService;
        if (hMIService != null && string.equals(hMIService.getSkin())) {
            return;
        }
        this.logSettingsHMI.log(10000000, 720992);
        this.modelPool.skinList.fireEvent(0);
        if (this.skinChangeTimer == null) {
            this.skinChangeTimer = new Timer(this.skinChangeTimerName, 5, null, new TimerSyncer(this), 100L, true);
        }
        this.newSkin = string;
        this.skinChangeTimer.start();
    }

    private void setLogging(boolean bl) {
        this.logSettingsHMI.log(10000000, 720993, bl);
        HMIService hMIService = Activator.hmiService;
        if (hMIService != null) {
            hMIService.setLogging(bl);
        }
        if (this.msgDis != null) {
            this.msgDis.sendMessage(1);
        }
    }

    private int getSkinIndex() {
        this.logSettingsHMI.log(10000000, 720994);
        int n = -1;
        HMIService hMIService = Activator.hmiService;
        if (hMIService != null) {
            String string = hMIService.getSkin();
            this.logSettingsHMI.log(10000000, 720995, (Object)string);
            if (string.equals("Classic")) {
                n = 0;
            } else if (string.equals("Evolution")) {
                n = 1;
            }
        }
        this.logSettingsHMI.log(10000000, 720996, (long)n);
        return n;
    }

    private int getLoggingIndex() {
        this.logSettingsHMI.log(10000000, 720997);
        int n = -1;
        final HMIService hmiService = Activator.hmiService;
        if (hmiService != null) {
            final boolean logging = hmiService.getLogging();
            this.logSettingsHMI.log(10000000, 720998, logging);
            if (logging) {
                n = 1;
            }
            else {
                n = 0;
            }
        }
        this.logSettingsHMI.log(10000000, 720999, n);
        return n;
    }

    private int getUnitsDistanceIndex() {
        switch (Distance.getSystemUnit()) {
            case 1: {
                return 0;
            }
            case 2: {
                return 1;
            }
            case 4: {
                return 2;
            }
        }
        return 0;
    }

    private int getUnitsSpeedIndex() {
        switch (Speed.getSystemUnit()) {
            case 1: {
                return 0;
            }
            case 2: {
                return 1;
            }
        }
        return 0;
    }

    private int getUnitsTemperatureIndex() {
        switch (Temperature.getSystemUnit()) {
            case 1: {
                return 0;
            }
            case 2: {
                return 1;
            }
            case 3: {
                return 2;
            }
        }
        return 0;
    }

    private int getUnitsPressureIndex() {
        switch (Pressure.getSystemUnit()) {
            case 1: {
                return 0;
            }
            case 2: {
                return 1;
            }
        }
        return 0;
    }

    public void fireTimer(Timer timer) {
        HMIService hMIService;
        if (timer == this.skinChangeTimer && (hMIService = Activator.hmiService) != null) {
            this.logSettingsHMI.log(10000000, 721000);
            hMIService.setSkin(this.newSkin);
            this.modelPool.skinList.fireEvent(0);
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
        this.msgDis = messageDistributor;
    }

    public void processMessage(int n) {
        if (n == 2 && this.languageProcessor != null) {
            this.languageProcessor.processMessagelanguageChanged();
        }
    }

    void showTimeZone() {
        this.modelPool.summerTimeChoice.setStatus(this.gpsClock.hasSummer() ? 1 : 0);
        this.modelPool.timeZoneChoice.setValue(this.gpsClock.getZoneIndex());
    }

    void applyClock(Date date, boolean bl) {
        Framework.getSysApp().adjustClock(date);
        if (bl) {
            this.combiProcessor.setDate(date);
        }
        this.combiProcessor.setTime(date);
        if (this.msgDis != null) {
            this.msgDis.sendMessage(37);
        }
    }

    void setSystemClock(DateMetric dateMetric) {
        this.logSettingsHMI.log(10000000, 721001, (Object)dateMetric);
        Framework.getSysApp().adjustClock(dateMetric.getDate());
    }

    private void dateMetricSetDateAndTime(DateMetric dateMetric, DateMetric dateMetric2, DateMetric dateMetric3) {
        this.dateCalendar.setTime(dateMetric2.getDate());
        this.timeCalendar.setTime(dateMetric3.getDate());
        this.resultCalendar.set(this.dateCalendar.get(1), this.dateCalendar.get(2), this.dateCalendar.get(5), this.timeCalendar.get(11), this.timeCalendar.get(12), this.timeCalendar.get(13));
        dateMetric.setDate(this.resultCalendar.getTime());
    }

    public void metricsUpdated(int n) {
        this.logSettingsHMI.log(10000000, "AppSettings.metricsUpdated: %1", (long)n);
        switch (n) {
            case 110125: {
                this.dateMetricSetDateAndTime((DateMetric)this.modelPool.settingsDateMetrics.getMetric(), (DateMetric)this.modelPool.settingsDateMetrics.getMetric(), (DateMetric)this.modelPool.settingsTimeMetrics.getMetric());
                this.modelPool.settingsDateMetrics.setMetric((DateMetric)this.modelPool.settingsDateMetrics.getMetric());
                this.setSystemClock((DateMetric)this.modelPool.settingsTimeMetrics.getMetric());
                this.combiProcessor.setTime(((DateMetric)this.modelPool.settingsTimeMetrics.getMetric()).getDate());
                if (this.msgDis != null) {
                    this.msgDis.sendMessage(37);
                }
                break;
            }
            case 110103: {
                this.dateMetricSetDateAndTime((DateMetric)this.modelPool.settingsTimeMetrics.getMetric(), (DateMetric)this.modelPool.settingsDateMetrics.getMetric(), (DateMetric)this.modelPool.settingsTimeMetrics.getMetric());
                this.modelPool.settingsTimeMetrics.setMetric((DateMetric)this.modelPool.settingsTimeMetrics.getMetric());
                this.setSystemClock((DateMetric)this.modelPool.settingsTimeMetrics.getMetric());
                this.combiProcessor.setDate(((DateMetric)this.modelPool.settingsDateMetrics.getMetric()).getDate());
                if (this.msgDis != null) {
                    this.msgDis.sendMessage(37);
                }
                break;
            }
            default: {
                this.logSettingsMain.log(100000, 721003, (long)n);
            }
        }
    }

    public void setDSICarKombi(DSICarKombi dSICarKombi) {
        this.dsiCarKombi = dSICarKombi;
    }

    public DSICarKombi getDSICarKombi() {
        return this.dsiCarKombi;
    }

    public void processPowerEvent(int n) {
        this.logSettingsHMI.log(10000000, 721004, (long)n);
        if (n == 3 && this.lastmodeBrightness != -1) {
            this.logSettingsHMI.log(10000000, 721005, (long)this.lastmodeBrightness);
            Framework.getStartupManager().setLastmodeBrightness(this.lastmodeBrightness, true);
        }
    }
}

