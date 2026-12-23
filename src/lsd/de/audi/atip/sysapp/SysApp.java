/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sysapp;

import de.audi.atip.base.Framework;
import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.MetricsModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.MetricsModelApp;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.DateMetric;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.ClampStateListener;
import de.audi.atip.sysapp.FSCHandler;
import de.audi.atip.sysapp.NaviProgressMap;
import de.audi.atip.sysapp.ProgressMonitor;
import de.audi.atip.sysapp.SpeedThresholdListener;
import de.audi.tghu.fwhmi.AndroidAutoLink;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.sysapp.SysConstManager;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import java.io.PrintStream;
import java.util.ArrayList;
import java.util.Calendar;
import java.util.Date;
import java.util.HashMap;
import java.util.Iterator;
import org.dsi.ifc.carkombi.DSICarKombiListener;
import org.dsi.ifc.carkombi.SBCCapabilities;
import org.dsi.ifc.carkombi.SBCMenueDisplayCapabilities;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SClockModus;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SOilInspectionService;
import org.dsi.ifc.carkombi.SSIACapabilities;
import org.dsi.ifc.carkombi.SServiceInformation;
import org.dsi.ifc.carkombi.SSettingsCapabilities;
import org.dsi.ifc.carservice.DSICarServiceListener;
import org.dsi.ifc.carservice.SBrightness;
import org.dsi.ifc.carservice.SClampSignal;
import org.dsi.ifc.carservice.SOilLevelData;
import org.dsi.ifc.carservice.SServiceCapabilities;
import de.audi.atip.metrics.Metrics;
import org.dsi.ifc.swdlselection.DSISwdlSelection;

public class SysApp
implements DSICarServiceListener,
DSICarKombiListener,
HMIApplication {
    private static final int MODULE_ID = 0;
    public static final long CLOCK_TICK = 10000L;
    public static final int THRESHHOLD_TV = 0;
    public static final int THRESHHOLD_CAR = 1;
    public static final int MODULE_STATE_UNINITIALIZED = 0;
    public static final int MODULE_STATE_INITIALIZED = 1;
    public static final int MODULE_STATE_ERROR = 256;
    public static final int MODULE_STATE_NOT_ENABLED = 512;
    public static final int MODULE_STATE_NOT_PRESENT = 1024;
    public static final int MODULE_STATE_MASK = -256;
    public static final int ENTERTAINMENT_CONNECTION_NONE = 0;
    public static final int ENTERTAINMENT_CONNECTION_TUNER = 1;
    public static final int ENTERTAINMENT_CONNECTION_NAVI_HIGH_PRIO = 2;
    public static final int ENTERTAINMENT_CONNECTION_NAVI_LOW_PRIO = 3;
    public static final int ENTERTAINMENT_CONNECTION_CD_DRIVE = 4;
    public static final int ENTERTAINMENT_CONNECTION_CD_CHANGER = 5;
    public static final int ENTERTAINMENT_CONNECTION_DVD_DRIVE_STEREO = 6;
    public static final int ENTERTAINMENT_CONNECTION_DVD_DRIVE_51 = 7;
    public static final int ENTERTAINMENT_CONNECTION_DVD_CHANGER_STEREO = 8;
    public static final int ENTERTAINMENT_CONNECTION_DVD_CHANGER_51 = 9;
    public static final int ENTERTAINMENT_CONNECTION_TV = 10;
    public static final int ENTERTAINMENT_CONNECTION_EXT_AV = 11;
    public static final int ENTERTAINMENT_CONNECTION_EXT_AUDIO = 12;
    public static final int ANNOUNCEMENT_CONNECTION_NONE = 0;
    public static final int ANNOUNCEMENT_CONNECTION_TUNER_TA = 13;
    public static final int ANNOUNCEMENT_CONNECTION_TELEPHONE = 14;
    public static final int ANNOUNCEMENT_CONNECTION_NAVI = 15;
    static final String SYSAPP_LOG_NAME = "Fw.SysApp";
    LogChannel logSysAppMain;
    FSCHandler fscHandler = null;
    private SysConstManager sysConstManager;
    private SystemModelBank modelBank;
    private ArrayList clampStateListeners = null;
    private static SysApp sysAppInstance;
    private ClockHandler clockHandler = null;
    private boolean combiDateSet = false;
    private boolean combiTimeSet = false;
    private boolean clockAdjusted = false;
    private ProgressMonitor navProgressMonitor;
    private Calendar dateCalendar = Calendar.getInstance();
    private Calendar timeCalendar = Calendar.getInstance();

    private SysApp() {
        this.logSysAppMain = Framework.getLogChannel(SYSAPP_LOG_NAME);
        this.setModelBank(new SystemModelBank());
        this.setSysConstManager(new SysConstManager());
        this.resetSysConstants();
        this.clampStateListeners = new ArrayList();
        this.updateClampAll(false, false, false);
        this.getChargeState().setLimits(0, 100, 1);
        this.getChargeState().setValue(50);
        this.getShutdownState().setValue(0);
        this.getStartAbility().setValue(0);
        this.getStateAddressBookApp().setValue(0);
        this.getStateAddressBookApp().setStatus(0);
        this.getStateCarApp().setValue(0);
        this.getStateCarApp().setStatus(0);
        this.getStateInfoApp().setValue(0);
        this.getStateInfoApp().setStatus(0);
        this.getStateMediaApp().setValue(0);
        this.getStateMediaApp().setStatus(0);
        this.getStateNaviApp().setValue(0);
        this.getStateNaviApp().setStatus(0);
        this.getStatePhoneApp().setValue(0);
        this.getStatePhoneApp().setStatus(0);
        this.getStateSDSManagerApp().setValue(0);
        this.getStateSDSManagerApp().setStatus(0);
        this.getStateSettingsApp().setValue(0);
        this.getStateSettingsApp().setStatus(0);
        this.getStateSystemApp().setValue(0);
        this.getStateSystemApp().setStatus(0);
        this.getStateToneApp().setValue(0);
        this.getStateToneApp().setStatus(0);
        this.getStateTunerApp().setValue(0);
        this.getStateTunerApp().setStatus(0);
        this.getStateSwdlApp().setValue(0);
        this.getStateSwdlApp().setStatus(0);
        this.getSwdlActvieChoice().setValue(0);
        this.getActiveAudioConnection().setValue(0);
        this.getActiveEntertainmentConnection().setValue(0);
        this.getPWRSleepContext().setValue(14);
        this.fscHandler = new FSCHandler(this, null);
    }

    public static SysApp getInstance() {
        if (sysAppInstance == null) {
            sysAppInstance = new SysApp();
        }
        return sysAppInstance;
    }

    public void init(StorageManager storageManager, boolean bl) {
        if (storageManager == null) {
            throw new IllegalArgumentException();
        }
        this.getSysConstManager().init(storageManager, bl);
        if (SysConst.getSysConst(34) == 0) {
            this.getStateAddressBookApp().setValue(1024);
            this.getStateAddressBookApp().setStatus(1);
        }
        if (SysConst.getSysConst(48) == 0) {
            this.getStateInfoApp().setValue(1024);
            this.getStateInfoApp().setStatus(1);
        }
        if (SysConst.getSysConst(23) == 0) {
            this.getStateNaviApp().setValue(1024);
            this.getStateNaviApp().setStatus(1);
        }
        if (SysConst.getSysConst(24) == 0) {
            this.getStatePhoneApp().setValue(1024);
            this.getStatePhoneApp().setStatus(1);
        }
        if (SysConst.getSysConst(33) == 0) {
            this.getStateSDSManagerApp().setValue(1024);
            this.getStateSDSManagerApp().setStatus(1);
        }
        try {
            ATIPThreadPool.getDefault().adjust(SysConst.getSysConst(101), SysConst.getSysConst(102), SysConst.getSysConst(203));
        }
        catch (IllegalArgumentException illegalArgumentException) {
            this.logSysAppMain.log(100000, 2031894);
        }
        Framework.getErrorManager().registerDumpInfoProvider(new SysConstInfoProvider());
    }

    private final void setModelBank(SystemModelBank systemModelBank) {
        this.modelBank = systemModelBank;
    }

    public final SystemModelBank getModelBank() {
        return this.modelBank;
    }

    private final void setSysConstManager(SysConstManager sysConstManager) {
        this.sysConstManager = sysConstManager;
    }

    protected final SysConstManager getSysConstManager() {
        return this.sysConstManager;
    }

    public final void storeSysConstants() {
        this.getSysConstManager().storeSysConstants(false);
    }

    public final void readSysConstants() {
        this.getSysConstManager().readSysConstants();
    }

    public final void resetSysConstants() {
        this.getSysConstManager().resetSysConstants();
    }

    public final void registerModel(ChoiceModelApp choiceModelApp, int n, int n2) {
        new SpeedHandler(choiceModelApp, 0);
    }

    public final void registerModel(ChoiceModelApp choiceModelApp, int n) {
        new SpeedHandler(choiceModelApp, n);
    }

    public final void unregisterModel(ChoiceModelApp choiceModelApp) {
        SpeedHandler.remove(choiceModelApp);
    }

    public final void registerCallback(SpeedThresholdListener speedThresholdListener, int n) {
        new SpeedHandler(speedThresholdListener, n);
    }

    public final void unregisterCallback(SpeedThresholdListener speedThresholdListener) {
        SpeedHandler.remove(speedThresholdListener);
    }

    public final float getCurrentSpeed() {
        return SpeedHandler.currentSpeed;
    }

    public final MetricsModelApp getClock() {
        return this.getModelBank().clockMetrics;
    }

    final void initClock() {
        if (this.clockHandler == null) {
            this.clockHandler = new ClockHandler(this.getClock());
        }
    }

    public void startLocalClockUpdate() {
        this.clockHandler.start();
    }

    public void stopLocalClockUpdate() {
        this.clockHandler.shutdown();
    }

    final void shutdownClock() {
        if (this.clockHandler != null) {
            this.clockHandler.shutdown();
            this.clockHandler = null;
        }
    }

    public void adjustClock(Date date) {
        if (this.clockHandler != null && date != null) {
            this.clockHandler.adjustClock(date);
        }
    }

    public static long getCurrentTime() {
        return ClockHandler.getCurrentTime();
    }

    public boolean isClockAdjusted() {
        return this.clockAdjusted;
    }

    private void checkClockAdjusted() {
        if (!this.clockAdjusted && this.combiDateSet && this.combiTimeSet) {
            this.logSysAppMain.log(10000000, "SysApp#checkClockAdjusted() - date and time set. Sending COMBI_TIME_AVAILABLE flag!");
            this.clockAdjusted = true;
            Framework.getMessageDistributor().sendMessage(42);
        }
    }

    public final ChoiceModelApp getClamp15() {
        return this.getModelBank().clamp15Choice;
    }

    public final ChoiceModelApp getClampS() {
        return this.getModelBank().clampSChoice;
    }

    public final ChoiceModelApp getEngineState() {
        return this.getModelBank().engineStateChoice;
    }

    public final ChoiceModelApp getCarIsMoving() {
        return this.getModelBank().carIsMovingChoice;
    }

    public final RangeModelApp getChargeState() {
        return this.getModelBank().chargeStateRange;
    }

    public final ChoiceModelApp getShutdownState() {
        return this.getModelBank().shutdownStateChoice;
    }

    public final ChoiceModelApp getStartAbility() {
        return this.getModelBank().startAbilityChoice;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void registerClampStateListener(ClampStateListener clampStateListener) {
        synchronized (this.clampStateListeners) {
            if (!this.clampStateListeners.contains(clampStateListener)) {
                this.clampStateListeners.add(clampStateListener);
            }
        }
        clampStateListener.updateClampSState(this.getClampS().getValue() == 1);
        clampStateListener.updateClamp15State(this.getClamp15().getValue() == 1);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void unregisterClampStateListener(ClampStateListener clampStateListener) {
        synchronized (this.clampStateListeners) {
            this.clampStateListeners.remove(clampStateListener);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void updateClampAll(boolean bl, boolean bl2, boolean bl3) {
        this.logSysAppMain.log(1000000, 2031895, bl, bl2, bl3);
        this.getClampS().setValue(bl ? 1 : 0);
        this.getClampS().setStatus(bl ? 1 : 0);
        this.getClamp15().setValue(bl2 ? 1 : 0);
        this.getClamp15().setStatus(bl2 ? 1 : 0);
        synchronized (this.clampStateListeners) {
            Iterator iterator = this.clampStateListeners.iterator();
            while (iterator.hasNext()) {
                ClampStateListener clampStateListener = (ClampStateListener)iterator.next();
                clampStateListener.updateClampSState(bl);
                clampStateListener.updateClamp15State(bl2);
            }
        }
    }

    public final ChoiceModelApp getInitialApplication() {
        return this.getModelBank().initialApplicationChoice;
    }

    public final ChoiceModelApp getCurrentSkinChoice() {
        return this.getModelBank().currentSkinChoice;
    }

    public final ChoiceModelApp getStateAddressBookApp() {
        return this.getModelBank().stateAdressBookChoice;
    }

    public final ChoiceModelApp getStateCarApp() {
        return this.getModelBank().stateCarChoice;
    }

    public final ChoiceModelApp getStateEngineeringApp() {
        return this.getModelBank().stateEngineeringChoice;
    }

    public final ChoiceModelApp getStateInfoApp() {
        return this.getModelBank().stateInfoChoice;
    }

    public final ChoiceModelApp getStateMediaApp() {
        return this.getModelBank().stateMediaChoice;
    }

    public final ChoiceModelApp getStateNaviApp() {
        return this.getModelBank().stateNaviChoice;
    }

    public final ChoiceModelApp getStatePhoneApp() {
        return this.getModelBank().statePhoneChoice;
    }

    public final ChoiceModelApp getStateSDSManagerApp() {
        return this.getModelBank().stateSDSManagerChoice;
    }

    public final ChoiceModelApp getStateSwdlApp() {
        return this.getModelBank().stateSwdlChoice;
    }

    public final ChoiceModelApp getStateSettingsApp() {
        return this.getModelBank().stateSettingsChoice;
    }

    public final ChoiceModelApp getStateSystemApp() {
        return this.getModelBank().stateSystemChoice;
    }

    public final ChoiceModelApp getStateToneApp() {
        return this.getModelBank().stateToneChoice;
    }

    public final ChoiceModelApp getStateTunerApp() {
        return this.getModelBank().stateTunerChoice;
    }

    public final ChoiceModelApp getPWRSleepContext() {
        return this.getModelBank().pwrSleepScreenDIsplayChoice;
    }

    public final ChoiceModelApp getStateApp(String string) {
        if (string == null) {
            return null;
        }
        if (string.indexOf("System") >= 0) {
            return this.getStateSystemApp();
        }
        if (string.indexOf("Tone") >= 0) {
            return this.getStateToneApp();
        }
        if (string.indexOf("Settings") >= 0) {
            return this.getStateSettingsApp();
        }
        if (string.indexOf("Settings") >= 0) {
            return this.getStateSettingsApp();
        }
        if (string.indexOf("Tuner") >= 0) {
            return this.getStateTunerApp();
        }
        if (string.indexOf("Media") >= 0) {
            return this.getStateMediaApp();
        }
        if (string.indexOf("AddressBook") >= 0) {
            return this.getStateAddressBookApp();
        }
        if (string.indexOf("Phone") >= 0) {
            return this.getStatePhoneApp();
        }
        if (string.indexOf("Nav") >= 0) {
            return this.getStateNaviApp();
        }
        if (string.indexOf("Info") >= 0) {
            return this.getStateInfoApp();
        }
        if (string.indexOf("Car") >= 0) {
            return this.getStateCarApp();
        }
        if (string.indexOf("SDSManager") >= 0) {
            return this.getStateSDSManagerApp();
        }
        if (string.indexOf("SWDL") >= 0) {
            return this.getStateSwdlApp();
        }
        return null;
    }

    final FSCHandler getFscHandler() {
        return this.fscHandler;
    }

    final ChoiceModelApp getStateModelForFSC(int n) {
        if (n == 0) {
            return this.getStateSystemApp();
        }
        if (n == 65536) {
            return this.getStateTunerApp();
        }
        if (n == 131072) {
            return this.getStateMediaApp();
        }
        if (n == 196608) {
            return this.getStatePhoneApp();
        }
        if (n == 262144) {
            return this.getStateNaviApp();
        }
        if (n == 327680) {
            return this.getStateInfoApp();
        }
        if (n == 393216) {
            return this.getStateCarApp();
        }
        if (n == 458752) {
            return this.getStateAddressBookApp();
        }
        if (n == 655360) {
            return this.getStateToneApp();
        }
        if (n == 720896) {
            return this.getStateSettingsApp();
        }
        if (n == 917504) {
            return this.getStateSDSManagerApp();
        }
        return null;
    }

    final ChoiceModelApp getFlagModelForFSC(int n) {
        if (n == 262144) {
            return this.getModelBank().stateNaviErrorChoice;
        }
        return null;
    }

    private void setFlag(ChoiceModelApp choiceModelApp, int n, int n2) {
        ChoiceModelApp choiceModelApp2 = this.getFlagModelForFSC(n);
        if (choiceModelApp2 != null) {
            if (choiceModelApp != null) {
                choiceModelApp2.setValue((choiceModelApp.getValue() & 0xFFFFFF00) == 0 ? 1 : 0);
                choiceModelApp2.setStatus((choiceModelApp.getValue() & 0xFFFFFF00) == 0 ? 1 : 0);
            } else {
                choiceModelApp2.setValue(n2);
                choiceModelApp2.setStatus(n2);
            }
        }
    }

    void enableFSC(int n, boolean bl) {
        ChoiceModelApp choiceModelApp = this.getStateModelForFSC(n);
        if (choiceModelApp != null) {
            if (bl) {
                choiceModelApp.setValue(choiceModelApp.getValue() & 0xFFFFFDFF);
            } else {
                choiceModelApp.setValue(choiceModelApp.getValue() | 0x200);
            }
        }
        this.setFlag(choiceModelApp, n, bl ? 1 : 0);
    }

    private final ChoiceModelApp getSwdlActvieChoice() {
        return this.getModelBank().swdlActiveChoice;
    }

    public final void setSwdlActive() {
        this.getSwdlActvieChoice().setValue(1);
    }

    public final boolean isSwdlActive() {
        return this.getSwdlActvieChoice().getValue() == 1;
    }

    public final ChoiceModelApp getActiveAudioConnection() {
        return this.getModelBank().activeAudioConnectionChoice;
    }

    public final ChoiceModelApp getActiveEntertainmentConnection() {
        return this.getModelBank().activeEntertainmentConnectionChoice;
    }

    public final void updateCurrentSkin(String string) {
        this.getCurrentSkinChoice().setValue("Evolution".equals(string) ? 0 : 1);
    }

    public final ProgressMonitor getNavProgressMonitor() {
        if (this.navProgressMonitor == null) {
            LogChannel logChannel = Framework.getLogChannel("App.Navi.Main");
            long l = SysConst.getSysConst(28) == 2 ? 2000L : 1000L;
            this.navProgressMonitor = new ProgressMonitor(logChannel, this.getModelBank().navInitProgressChoice, this.getModelBank().navInitProgressLabel, new NaviProgressMap(), l);
        }
        return this.navProgressMonitor;
    }

    public int getId() {
        return 0;
    }

    public HMIModel getModel(int n) {
        return this.getModelBank().getModel(n);
    }

    public HMIModel[] getModels() {
        return new HMIModel[0];
    }

    public ButtonModelGUI getVirtualButton(int n) {
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void popupVisible(int n) {
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
    }

    public void screenVisible(int n) {
    }

    public void screenHidden(int n) {
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateSwitchOffState(int n, int n2) {
    }

    public void updateBatteryChargeState(short s, int n) {
        this.logSysAppMain.log(1000000, "ServiceProcessor.updateBatteryChargeState: %1, validFlag = %2", (long)s, (long)n);
        if (n == 1) {
            if (s < 0) {
                s = 0;
            }
            if (s > 100) {
                s = (short)100;
            }
            this.getChargeState().setValue(s);
        }
    }

    public void updateVIN(short[] sArray, int n) {
    }

    public void updateOilLevelLarge(SOilLevelData sOilLevelData, int n) {
    }

    public void updateOilLevelSmall(int n, int n2) {
    }

    public void updateOilLevelSource(boolean bl, int n) {
    }

    public void updateClampSignal(SClampSignal sClampSignal, int n) {
        this.logSysAppMain.log(1000000, "ServiceProcessor.updateClampSignal: %1, validFlag = %2", (Object)sClampSignal, (long)n);
        if (n == 1) {
            this.updateClampAll(sClampSignal.isClamp_S(), sClampSignal.isClamp_15(), sClampSignal.isClamp_x());
        }
    }

    public void updateBrightness(SBrightness sBrightness, int n) {
    }

    public void updateFuelWarning(boolean bl, int n) {
        if (n == 1) {
            AndroidAutoLink.fuelWarning(bl);
        }
    }

    public void updateMotorDataStopFlag(boolean bl, int n) {
        if (n == 1) {
            this.logSysAppMain.log(10000000, "SysApp.updateMotorDataStopFlag( %1 )", bl);
            this.getCarIsMoving().setValue(bl ? 0 : 1);
            this.getCarIsMoving().setStatus(bl ? 0 : 1);
        } else {
            this.logSysAppMain.log(10000000, "SysApp.updateMotorDataStopFlag( %1 ) invalid!", bl);
        }
    }

    public void updateVelocity(int n, int n2) {
        this.logSysAppMain.log(1000000, "ServiceProcessor.updateVelocity: %1, validFlag = %2", (long)n, (long)n2);
        if (n2 == 1) {
            SpeedHandler.updateSpeed(n);
            AndroidAutoLink.velocity(n);
        }
    }

    public void updateRevolution(int n, int n2) {
        if (n2 == 1) {
            this.logSysAppMain.log(10000000, "SysApp.updateRevolution( %1 )", (long)n);
            this.getEngineState().setValue(n > 0 ? 1 : 0);
            this.getEngineState().setStatus(n > 0 ? 1 : 0);
            AndroidAutoLink.revolution(n);
        }
    }

    public void updateAudioParkingSystemActive(boolean bl, int n) {
        if (n == 1) {
            AndroidAutoLink.parkingAid(bl);
        }
    }

    public void updateServiceCapabilities(SServiceCapabilities sServiceCapabilities, int n) {
    }

    public void updateDisplayTurnMechStatus(int n, int n2) {
    }

    public void updateTVVelocityThreshold(boolean bl, int n) {
        this.logSysAppMain.log(10000000, 2031896, bl, (long)n);
        if (n == 1) {
            AndroidAutoLink.driving(bl);
            SpeedHandler.tvExceeded = bl;
            if (bl) {
                for (int i = 0; i < SpeedHandler.tv.size(); ++i) {
                    ((SpeedHandler)SpeedHandler.tv.get(i)).fireThresholdExceeded();
                }
            } else {
                for (int i = 0; i < SpeedHandler.tv.size(); ++i) {
                    ((SpeedHandler)SpeedHandler.tv.get(i)).fireThresholdOk();
                }
            }
        }
    }

    public void updateCarVelocityThreshold(final boolean b, final int n) {
        this.logSysAppMain.log(10000000, "SysApp.updateTVVelocityThreshold(%1, %2)", b, n);
        if (n == 1) {
            AndroidAutoLink.moving(b);
            SpeedHandler.carExceeded = b;
            if (b) {
                for (int i = 0; i < SpeedHandler.car.size(); ++i) {
                    ((SpeedHandler)SpeedHandler.car.get(i)).fireThresholdExceeded();
                }
            }
            else {
                for (int j = 0; j < SpeedHandler.car.size(); ++j) {
                    ((SpeedHandler)SpeedHandler.car.get(j)).fireThresholdOk();
                }
            }
        }
    }

    public void updateExternLightActive(boolean bl, int n) {
        if (n == 1) {
            AndroidAutoLink.lights(bl);
        }
    }

    public void updateDisplayTurnMechDiagState(boolean bl, int n) {
    }

    public void updateMovingIsActive(boolean bl, int n) {
    }

    public void updateSIAServiceData(SServiceInformation sServiceInformation, int n) {
    }

    public void updateSIAOilInspection(SOilInspectionService sOilInspectionService, int n) {
    }

    public void updateClockDate(SClockDate sClockDate, int n) {
        this.logSysAppMain.log(1000000, 2031897, (Object)sClockDate, (long)n);
        if (n != 1) {
            this.logSysAppMain.log(1000000, 2031898);
            return;
        }
        if (sClockDate.getYear() == 1 && sClockDate.getMonath() == 1 && sClockDate.getDay() == 1) {
            return;
        }
        this.dateCalendar.setTime(((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate());
        this.dateCalendar.set(sClockDate.getYear() + 2000, sClockDate.getMonath() == 0 ? 0 : sClockDate.getMonath() - 1, sClockDate.getDay());
        Date date = this.dateCalendar.getTime();
        this.logSysAppMain.log(10000000, 2031899, (Object)date);
        Framework.getSysApp().adjustClock(date);
        this.combiDateSet = true;
        this.checkClockAdjusted();
    }

    public void updateClockTime(SClockTime sClockTime, int n) {
        this.logSysAppMain.log(1000000, 2031900, (Object)sClockTime, (long)n);
        if (n != 1) {
            this.logSysAppMain.log(1000000, 2031898);
            return;
        }
        if (sClockTime.getHours() == 1 && sClockTime.getMinutes() == 1 && sClockTime.getSecunds() == 1 && sClockTime.getTimeZone() == 1) {
            return;
        }
        this.timeCalendar.setTime(((DateMetric)Framework.getSysApp().getClock().getMetric()).getDate());
        this.timeCalendar.set(this.timeCalendar.get(1), this.timeCalendar.get(2), this.timeCalendar.get(5), sClockTime.getHours(), sClockTime.getMinutes(), sClockTime.getSecunds());
        Date date = this.timeCalendar.getTime();
        this.logSysAppMain.log(10000000, 2031901, (Object)date);
        Framework.getSysApp().adjustClock(date);
        this.combiTimeSet = true;
        this.checkClockAdjusted();
    }

    public void updateClockSource(SClockModus sClockModus, int n) {
    }

    public void updateBCDisplay(SBordComputerDisplayData sBordComputerDisplayData, int n) {
    }

    public void updateBCWarningVelocity(SBCWarningSpeed sBCWarningSpeed, int n) {
    }

    public void updateShiftUpIndicationStatus(boolean bl, int n) {
    }

    public void updateLanguage(int n, int n2) {
    }

    public void updateTemperatureUnit(int n, int n2) {
    }

    public void updateDistanceUnit(int n, int n2) {
    }

    public void updateDistanceSpeedUnit(int n, int n2) {
    }

    public void updatePressureUnit(int n, int n2) {
    }

    public void updateVolumeUnit(int n, int n2) {
    }

    public void updateConsumptionUnit(int n, int n2) {
    }

    public void updateClockFormat(int n, int n2) {
        this.logSysAppMain.log(1000000, "CombiProcessor.updateClockFormat %1 %2", (long)n, (long)n2);
        if (n2 != 1) {
            this.logSysAppMain.log(1000000, "invalid");
            return;
        }
        int n3 = -1;
        switch (n) {
            case 0: {
                if (DateMetric.timeFormat != 10) {
                    n3 = 0;
                    DateMetric.timeFormat = 10;
                    ((MetricsModel)this.getClock()).formatChanged();
                }
                break;
            }
            case 1: {
                if (DateMetric.timeFormat != 11) {
                    n3 = 1;
                    DateMetric.timeFormat = 11;
                    ((MetricsModel)this.getClock()).formatChanged();
                }
                break;
            }
            default:
        }
        if (n3 != -1) {
            Framework.getMessageDistributor().sendMessage(34);
        }
    }

    public void updateDateFormat(int n, int n2) {
    }

    public void updateBCCapabilities(SBCCapabilities sBCCapabilities, int n) {
    }

    public void updateSIACapabilities(SSIACapabilities sSIACapabilities, int n) {
    }

    public void updateSettingsCapabilites(SSettingsCapabilities sSettingsCapabilities, int n) {
    }

    public void updateBrowseWebVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserBordBookShowVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserSlidesShowVelocityThreshold(boolean bl, int n) {
    }

    public void updateBrowserTravelAgentVelocityThreshold(boolean bl, int n) {
    }

    public void updateHDDVelocityThreshold(boolean bl, int n) {
    }

    public void updateBCDisplayMenueCapabilities(SBCMenueDisplayCapabilities sBCMenueDisplayCapabilities, int n) {
    }

    public void updateBCLangauge(String string, int n) {
    }

    public void updateClockDateByUserIsChanged(boolean bl, int n) {
    }

    private static class SpeedHandler {
        private static ArrayList tv = new ArrayList();
        private static ArrayList car = new ArrayList();
        private static boolean tvExceeded = false;
        private static boolean carExceeded = false;
        private static float currentSpeed = 0.0f;
        private final ChoiceModelApp model;
        private final SpeedThresholdListener listener;

        private static void removeFrom(ArrayList arrayList, ChoiceModelApp choiceModelApp, SpeedThresholdListener speedThresholdListener) {
            SpeedHandler speedHandler = null;
            for (int i = 0; i < arrayList.size(); ++i) {
                SpeedHandler speedHandler2 = (SpeedHandler)arrayList.get(i);
                if (!((speedThresholdListener == null || speedHandler2.listener != speedThresholdListener) && (choiceModelApp == null || speedHandler2.model != choiceModelApp))) {
                    speedHandler = speedHandler2;
                    break;
                }
            }
            if (speedHandler != null) {
                arrayList.remove(speedHandler);
            }
        }

        private static final void remove(ChoiceModelApp choiceModelApp) {
            SpeedHandler.removeFrom(tv, choiceModelApp, null);
            SpeedHandler.removeFrom(car, choiceModelApp, null);
        }

        private static final void remove(SpeedThresholdListener speedThresholdListener) {
            SpeedHandler.removeFrom(tv, null, speedThresholdListener);
            SpeedHandler.removeFrom(car, null, speedThresholdListener);
        }

        private static final void updateSpeed(int n) {
            currentSpeed = n;
        }

        SpeedHandler(ChoiceModelApp choiceModelApp, int n) {
            this.model = choiceModelApp;
            this.listener = null;
            if (choiceModelApp == null) {
                throw new IllegalArgumentException();
            }
            this.insert(n);
        }

        SpeedHandler(SpeedThresholdListener speedThresholdListener, int n) {
            this.model = null;
            this.listener = speedThresholdListener;
            if (speedThresholdListener == null) {
                throw new IllegalArgumentException();
            }
            this.insert(n);
        }

        private void insert(int n) {
            SpeedHandler.removeFrom(tv, this.model, this.listener);
            SpeedHandler.removeFrom(car, this.model, this.listener);
            if (n == 0) {
                if (tvExceeded) {
                    this.fireThresholdExceeded();
                } else {
                    this.fireThresholdOk();
                }
                tv.add(this);
            } else {
                if (carExceeded) {
                    this.fireThresholdExceeded();
                } else {
                    this.fireThresholdOk();
                }
                car.add(this);
            }
        }

        private final void fireThresholdExceeded() {
            if (this.model != null) {
                this.model.setValue(1);
            }
            if (this.listener != null) {
                this.listener.exceedsUpperThreshold();
            }
        }

        private final void fireThresholdOk() {
            if (this.model != null) {
                this.model.setValue(0);
            }
            if (this.listener != null) {
                this.listener.belowLowerThreshold();
            }
        }
    }

    public static class SysConstInfoProvider
    implements DumpInfoProvider {
        public String getName() {
            return "SysConst";
        }

        public void dump(PrintStream printStream, String string) {
            int[] nArray = SysConst.getSysConstData();
            HashMap hashMap = Framework.getSysApp().getSysConstManager().readNameIdMap();
            String[] stringArray = new String[nArray.length];
            for (Iterator iterator = hashMap.keySet().iterator(); iterator.hasNext(); ) {
                String string2 = "";
                try {
                    string2 = (String)iterator.next();
                    stringArray[((Integer)hashMap.get((Object)string2)).intValue()] = string2;
                }
                catch (RuntimeException runtimeException) {
                    printStream.print("Cannot resolve ");
                    printStream.print(string2);
                    printStream.println(" to Id, list will be incomplete!");
                }
            }
            printStream.println("\nEOL Flags:");
            int n;
            for (n = 1; n <= 62; ++n) {
                printStream.print(stringArray[n]);
                printStream.print("[");
                printStream.print(n);
                printStream.print("]= ");
                printStream.println(nArray[n]);
            }
            printStream.println("\nConstants:");
            for (n = 101; n <= 104; ++n) {
                printStream.print(stringArray[n]);
                printStream.print("[");
                printStream.print(n);
                printStream.print("]= ");
                printStream.println(nArray[n]);
            }
            printStream.println("\nTimer values:");
            for (n = 201; n <= 210; ++n) {
                printStream.print(stringArray[n]);
                printStream.print("[");
                printStream.print(n);
                printStream.print("]= ");
                printStream.println(nArray[n]);
            }
            printStream.print("\nSpeed Thresholds:");
            for (n = 301; n <= 302; ++n) {
                printStream.print(stringArray[n]);
                printStream.print("[");
                printStream.print(n);
                printStream.print("]= ");
                printStream.println(nArray[n]);
            }
        }
    }

    private static class ClockHandler
    implements TimerListener {
        Timer clock;
        MetricsModelApp clockModel;
        Date date;
        DateMetric time;
        static long adjust = 0L;

        ClockHandler(MetricsModelApp metricsModelApp) {
            this.clockModel = metricsModelApp;
            this.clock = new Timer("Clock Tick", 10000L, false, this);
            this.date = new Date(ClockHandler.getCurrentTime());
            this.time = new DateMetric(this.date, 1);
            DateMetric.timeFormat = 10;
            metricsModelApp.setMetric(this.time);
            metricsModelApp.setStatus(3);
        }

        void start() {
            this.clock.restart();
        }

        void shutdown() {
            this.clock.cancel();
        }

        public void cancelTimer(Timer timer) {
            this.clock.restart();
        }

        public static long getCurrentTime() {
            return System.currentTimeMillis() + adjust;
        }

        public void fireTimer(Timer timer) {
            String string = this.time.format();
            this.date.setTime(System.currentTimeMillis() + adjust);
            this.time.setDate(this.date);
            if (this.clockModel.getStatus() != 1) {
                this.clockModel.setMetric(this.time);
                this.clockModel.setStatus(1);
            } else if (!string.equals(this.time.format())) {
                this.clockModel.setMetric(this.time);
            }
        }

        public void adjustClock(Date date) {
            adjust = date.getTime() - System.currentTimeMillis();
            this.fireTimer(this.clock);
        }
    }
}

