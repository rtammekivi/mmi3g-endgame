// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.base;

import de.audi.atip.timer.WatchDog;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.diag.DiagnosisActivator;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.atip.hmi.event.EventSink;
import java.io.IOException;
import java.io.InputStream;
import java.io.BufferedInputStream;
import java.io.FileInputStream;
import java.util.Properties;
import de.audi.tghu.jdsi.JDSIActivator;
import org.osgi.framework.BundleContext;
import de.audi.atip.log.LogChannel;
import de.audi.atip.statemachine.SMListener;
import de.audi.atip.base.DomainActivator;
import de.audi.atip.base.DomainHandler;
import de.audi.atip.base.Framework;
import de.audi.atip.base.StartupManager;

public class StartupUtils implements SMListener
{
    private static final String RESOURCE_FILE = "resources/lastmode.properties";
    private static final String RESOURCE_PROPERTY = "lastmode.properties";
    private static final String LOG_CH_STARTUP = "Fw.Startup.Main";
    private static final String LOG_CH_STARTUP_EVENT = "Fw.Startup.Event";
    private static final String LOG_CH_BENCHMARK = "Ext.Benchmark";
    private static final int MAX_MODULE_ID = 32;
    private static final long MODULE_TIMEOUT = 2000L;
    private static final int LASTMODE_NAMESPACE = 256;
    private static final int LASTMODE_DIR = 1;
    private static final int[] LASTMODE_ARRAY;
    static final int[] LASTMODE_DEFAULT;
    static final int WRITE_LASTMODE_ALL = 2047;
    static final int WRITE_LASTMODE_APP = 1;
    static final int WRITE_LASTMODE_AUDIO = 2;
    static final int WRITE_LASTMODE_SKIN = 4;
    static final int WRITE_LASTMODE_OVERRIDE = 8;
    static final int WRITE_LASTMODE_BRIGHTNESS = 16;
    static final int WRITE_LASTMODE_DISTANCE = 32;
    static final int WRITE_LASTMODE_SPEED = 64;
    static final int WRITE_LASTMODE_PRESSURE = 128;
    static final int WRITE_LASTMODE_TEMPERATURE = 256;
    static final int WRITE_LASTMODE_VOLUME = 512;
    static final int WRITE_LASTMODE_CONSUMPTION = 1024;
    private static final long START_BUNDLE_TIMEOUT = 10000L;
    private static final long START_HMI_TIMEOUT = 180000L;
    private static DomainActivator domainActivator;
    private Object syncPersistence;
    private boolean persistenceAvailable;
    private int[] persistedLastmode;
    static StartupUtils instance;
    LogChannel logStartup;
    LogChannel logStartupEvent;
    LogChannel logbench;
    private long bundleStartTimeout;
    private long hmiStartTimeout;
    boolean[][] readySMModules;
    
    public StartupUtils() {
        this.syncPersistence = new Object();
        this.persistenceAvailable = false;
        this.persistedLastmode = null;
        this.bundleStartTimeout = 10000L;
        this.hmiStartTimeout = 180000L;
        this.readySMModules = new boolean[4][32];
    }
    
    static StartupUtils getInstance() {
        if (instance == null) {
            instance = new StartupUtils();
            instance.init();
        }
        return instance;
    }
    
    void init() {
        this.logStartup = this.getLogChannel("Fw.Startup.Main");
        this.logStartupEvent = this.getLogChannel("Fw.Startup.Event");
        this.logbench = this.getLogChannel("Ext.Benchmark");
        try {
            this.bundleStartTimeout = Long.parseLong(System.getProperty("BUNDLE_START_TIMEOUT"));
            this.logStartup.log(1000000, 2031771, this.bundleStartTimeout);
        }
        catch (final NumberFormatException ex) {
            this.bundleStartTimeout = 10000L;
            this.logStartup.log(1000000, 2031772, this.bundleStartTimeout);
        }
        try {
            this.hmiStartTimeout = Long.parseLong(System.getProperty("HMI_START_TIMEOUT"));
            this.logStartup.log(1000000, "Changed hmi startup timeout to %1", this.hmiStartTimeout);
        }
        catch (final NumberFormatException ex2) {
            this.hmiStartTimeout = 180000L;
            this.logStartup.log(1000000, "Using default hmi startup timeout %1", this.hmiStartTimeout);
        }
    }
    
    void cleanup() {
        this.logStartup = null;
        this.logStartupEvent = null;
        this.logbench = null;
    }
    
    LogChannel getLogChannel(final String s) {
        return Framework.getLogChannel(s);
    }
    
    BundleContext getBundleContext() {
        return Framework.getBundleContext();
    }
    
    protected ClassLoader getResourceClassLoader() {
        return (this.getClass().getClassLoader() != null) ? this.getClass().getClassLoader() : ClassLoader.getSystemClassLoader();
    }
    
    void initJDSIActivator() {
        try {
            this.logStartup.log(1000000, 2031773);
            JDSIActivator.getActivator().initDSI();
        }
        catch (final Exception ex) {
            this.logStartup.log(10000, 2031774, ex);
        }
    }
    
    boolean startDSIService(final String s, final int n) {
        final boolean startDSIService = Framework.getJDSIAdmin().startDSIService(s, n);
        if (!startDSIService) {
            this.logStartup.log(10000, 2031775, s, n);
        }
        return startDSIService;
    }
    
    Properties getLastmodeProperties() {
        Properties properties = new Properties();
        InputStream inputStream = null;
        String string = System.getProperty(RESOURCE_PROPERTY);
        try {
            if (string != null) {
                System.out.println("[StartupManager] Using: " + string);
                inputStream = new BufferedInputStream(new FileInputStream(string));
            } else {
                inputStream = this.getResourceClassLoader().getResourceAsStream(RESOURCE_FILE);
            }
            properties.load(inputStream);
            inputStream.close();
        }
        catch (IOException iOException) {
            this.logStartup.log(1000, 2031776, (Throwable)iOException);
            this.criticalStartupError(iOException);
        }
        return properties;
    }
    
    void fireInitialEvent() {
        Framework.getPowerManager().setHMIReady();
        Framework.getHMIService().fireSMEvent(0, 99);
        Framework.getHMIService().fireSMEvent(1, 99);
    }
    
    void switchToHMI() {
    }
    
    void registerAsKbdHandler(final EventSink eventSink) {
        this.logStartup.log(1000000, 2031777);
        EventQueue.setEventSink(eventSink);
    }
    
    void unregisterAsKbdHandler() {
        this.logStartup.log(1000000, 2031778);
        EventQueue.setEventSink(EventQueue.getInstance());
    }
    
    void forwardEvent(final ATIPEvent atipEvent) {
        this.logStartupEvent.log(10000000, 2031779, atipEvent);
        EventQueue.getInstance().postEvent(atipEvent);
    }
    
    void fullFrameworkStart() throws Exception {
        this.logbench.log(1000000, 2031780, System.currentTimeMillis());
        Framework.startFull();
        this.logStartup.log(1000000, 2031781);
        this.logbench.log(1000000, 2031782, System.currentTimeMillis());
    }
    
    void sendDoneMessage() {
        Framework.getMessageDistributor().sendMessage(4);
    }
    
    void sendSwdlMessage() {
        Framework.getMessageDistributor().sendMessage(6);
    }
    
    private StorageManager getStorageManager() {
        return Framework.getStorageManager();
    }
    
    public void initPowerManager() {
        Framework.getPowerManager();
    }
    
    void readPersistentLastMode(final StartupManager startupManager) {
        this.logStartup.log(1000000, 2031783);
        this.logbench.log(1000000, 2031784, System.currentTimeMillis());
        int[] persistedLastmode = this.getStorageManager().getIntArray(StartupUtils.LASTMODE_ARRAY, StartupUtils.LASTMODE_DEFAULT);
        if (persistedLastmode.length < StartupUtils.LASTMODE_DEFAULT.length) {
            this.logStartup.log(10000, 2031785);
            persistedLastmode = StartupUtils.LASTMODE_DEFAULT;
        }
        this.persistedLastmode = persistedLastmode;
        startupManager.setLastmodeAudio(persistedLastmode[2], false);
        this.logStartup.log(1000000, 2031786, startupManager.getLastmodeAudio());
        startupManager.setLastmode(persistedLastmode[1], false);
        this.logStartup.log(1000000, 2031787, startupManager.getLastmode());
        startupManager.setLastmodeSkin("Evolution", false);
        this.logStartup.log(1000000, 2031788, startupManager.getLastmodeSkinName());
        startupManager.setLastmodeBrightness(persistedLastmode[5], false);
        startupManager.setLastmodeDistance(persistedLastmode[6], false);
        startupManager.setLastmodeSpeed(persistedLastmode[7], false);
        startupManager.setLastmodePressure(persistedLastmode[8], false);
        startupManager.setLastmodeTemperature(persistedLastmode[9], false);
        startupManager.setLastmodeVolume(persistedLastmode[0], false);
        startupManager.setLastmodeConsumption(persistedLastmode[4], false);
        int sessionId = 1000000;
        if (persistedLastmode.length > 10) {
            sessionId = persistedLastmode[10] + 1;
        }
        Framework.getErrorManager().setSessionId(sessionId);
        this.logbench.log(1000000, 2031789, System.currentTimeMillis());
        this.logStartup.log(1000000, 2031790);
    }
    
    void writePersistentLastMode(final StartupManager startupManager, final int n, final boolean b) {
        this.logStartup.log(1000000, 2031791);
        this.logbench.log(1000000, 2031792, System.currentTimeMillis());
        final int[] persistedLastmode = new int[11];
        persistedLastmode[0] = startupManager.getLastmodeVolume();
        persistedLastmode[1] = startupManager.getLastmode();
        persistedLastmode[2] = startupManager.getLastmodeAudio();
        persistedLastmode[3] = startupManager.getLastmodeSkin();
        persistedLastmode[4] = startupManager.getLastmodeConsumption();
        persistedLastmode[5] = startupManager.getLastmodeBrightness();
        persistedLastmode[6] = startupManager.getLastmodeDistance();
        persistedLastmode[7] = startupManager.getLastmodeSpeed();
        persistedLastmode[8] = startupManager.getLastmodePressure();
        persistedLastmode[9] = startupManager.getLastmodeTemperature();
        persistedLastmode[10] = 0;
        boolean b2 = false;
        if (this.persistedLastmode != null) {
            if (persistedLastmode.length == this.persistedLastmode.length) {
                for (int i = 0; i < persistedLastmode.length; ++i) {
                    if (persistedLastmode[i] != this.persistedLastmode[i]) {
                        b2 = true;
                        this.logStartup.log(10000000, 2031793, i);
                        break;
                    }
                }
            }
            else {
                this.logStartup.log(10000000, 2031794);
                b2 = true;
            }
        }
        if (b2) {
            this.getStorageManager().setIntArray(StartupUtils.LASTMODE_ARRAY, persistedLastmode);
            this.persistedLastmode = persistedLastmode;
            if (b) {
                this.getStorageManager().flush();
            }
        }
        this.logbench.log(1000000, 2031795, System.currentTimeMillis());
        this.logStartup.log(1000000, 2031796);
    }
    
    void allowPersistenceFlushing() {
        this.getStorageManager().allowFlush(true);
    }
    
    public void initLanguageManager() {
        Framework.getLanguageManager().init();
    }
    
    public void persistenceIsAvailable() {
        synchronized (this.syncPersistence) {
            this.persistenceAvailable = true;
            this.syncPersistence.notifyAll();
        }
    }
    
    private void waitForDSIPersistence() {
        this.logStartup.log(1000000, 2031797);
        synchronized (this.syncPersistence) {
            this.logStartup.log(1000000, 2031798);
            if (!this.persistenceAvailable) {
                try {
                    this.syncPersistence.wait(5000L);
                }
                catch (final InterruptedException ex) {
                    Thread.interrupted();
                }
            }
        }
        if (this.persistenceAvailable) {
            this.logStartup.log(1000000, 2031799);
        }
        else {
            this.logStartup.log(1000, 2031800);
            this.criticalStartupError(new Exception("StartupManager.waitForDSIPersistence() failed! DSIPersistence still not available!"));
        }
    }
    
    public void initDSIPersistence() {
        Framework.getStorageManager();
        this.startDSIService("org.dsi.ifc.persistence.DSIPersistence", 0);
        this.logStartup.log(1000000, 2031801);
        this.waitForDSIPersistence();
    }
    
    public void initDiagnosis() throws Exception {
        DiagnosisActivator.getActivator().start(this.getBundleContext());
    }
    
    public void initDomainHandler() {
        StartupUtils.domainActivator = new DomainActivator();
        try {
            StartupUtils.domainActivator.start(this.getBundleContext());
            StartupUtils.domainActivator.waitForDSIStartup();
        }
        catch (final Exception ex) {
            this.logStartup.log(1000000, 2031802);
        }
    }
    
    public DomainHandler getDomainHandler() {
        return StartupUtils.domainActivator.domainHandler;
    }
    
    void setKbdIlluminationForSwdl(final int n) {
        if (Framework.getKeyboardService() != null) {
            Framework.getKeyboardService().setHKIlluminationExclusive(4, true);
        }
    }
    
    void setSkin(final String s) {
        Framework.getSysApp().updateCurrentSkin(s);
    }
    
    void initHMI(final int n) {
        Framework.getHMIService();
        Framework.getSMInterpreter().registersSMListener(this);
        Framework.getHMIService().getDisplayManager().setDisplayBrightness(0, n);
    }
    
    public void smModuleRegistered(final int n, final int n2) {
        if (n >= 0 && n < 4 && n2 >= 0 && n2 < 32) {
            this.logStartup.log(10000000, 2031803, n, n2);
            synchronized (this.readySMModules) {
                this.readySMModules[n][n2] = true;
                this.readySMModules.notifyAll();
            }
        }
    }
    
    public void smModuleUnregistered(final int n, final int n2) {
        if (n >= 0 && n < 4 && n2 >= 0 && n2 < 32) {
            this.logStartup.log(10000000, 2031804, n, n2);
            synchronized (this.readySMModules) {
                this.readySMModules[n][n2] = false;
                this.readySMModules.notifyAll();
            }
        }
    }
    
    boolean isSMModuleRegistered(int n, int n2) {
        if (n >= 0 && n < 4 && n2 >= 0 && n2 < 32) {
            return this.readySMModules[n][n2];
        }
        return true;
    }
    
    boolean waitForSMModule(final int n, final int n2) {
        this.logStartup.log(10000000, 2031805, n, n2);
        if (this.isSMModuleRegistered(n, n2)) {
            return true;
        }
        final long n3 = System.currentTimeMillis() + 2000L;
        synchronized (this.readySMModules) {
            while (!this.isSMModuleRegistered(n, n2) && System.currentTimeMillis() < n3) {
                this.logStartup.log(10000000, 2031806);
                try {
                    this.readySMModules.wait(2000L);
                }
                catch (final InterruptedException ex) {
                    Thread.interrupted();
                }
            }
            return this.isSMModuleRegistered(n, n2);
        }
    }
    
    boolean waitForAppSM(final int n) {
        switch (n) {
            case 1: {
                return this.waitForSMModule(0, 1);
            }
            case 2: {
                return this.waitForSMModule(0, 2);
            }
            case 3: {
                return this.waitForSMModule(0, 7);
            }
            case 4: {
                return this.waitForSMModule(0, 3);
            }
            case 5: {
                return this.waitForSMModule(0, SysConst.getSysConst(53));
            }
            case 6: {
                return this.waitForSMModule(0, 5);
            }
            case 7: {
                return this.waitForSMModule(0, 6);
            }
            case 138: {
                return this.waitForSMModule(0, 11);
            }
            case 139: {
                return this.waitForSMModule(0, 13);
            }
            case 140: {
                return this.waitForSMModule(0, 17);
            }
            default: {
                return true;
            }
        }
    }
    
    boolean waitForCombiSMM() {
        return this.waitForSMModule(1, 0);
    }
    
    boolean waitForSystemSMM() {
        return this.waitForSMModule(0, 0);
    }
    
    void initSysApp(final boolean b) {
        Framework.getSysApp().init(Framework.getStorageManager(), b);
    }
    
    void setInitialApplication(final int value) {
        Framework.getSysApp().getInitialApplication().setValue(value);
    }
    
    void setSwdlActive() {
        Framework.getSysApp().setSwdlActive();
    }
    
    void checkSystemApplications() {
        this.checkSystemBundle();
        if (SysApp.getInstance().getStateToneApp().getValue() != 1) {
            throw new RuntimeException("Startup of AppTone failed!");
        }
    }
    
    void checkUSerSwdlApplications() {
        if (SysApp.getInstance().getStateSwdlApp().getValue() != 1) {
            throw new RuntimeException("Startup of AppSWDL failed!");
        }
        if (SysApp.getInstance().getStateSettingsApp().getValue() != 1) {
            throw new RuntimeException("Startup of AppSettings failed!");
        }
        if (SysApp.getInstance().getStateCarApp().getValue() != 1) {
            throw new RuntimeException("Startup of AppCar failed!");
        }
    }
    
    void checkInitialPowerStateValidity() {
        Framework.getPowerManager().checkInitialPowerStateValidity();
    }
    
    void checkSystemBundle() {
        if (SysApp.getInstance().getStateSystemApp().getValue() != 1) {
            throw new RuntimeException("Startup of System Application failed!");
        }
    }
    
    void applicationFailed(final String s) {
        this.logStartup.log(1000000, 2031807, s);
        final ChoiceModelApp stateApp = SysApp.getInstance().getStateApp(s);
        if (stateApp != null) {
            stateApp.setValue(256);
            stateApp.setStatus(1);
        }
    }
    
    void applicationStarted(final String s) {
        this.logStartup.log(1000000, 2031808, s);
        final ChoiceModelApp stateApp = SysApp.getInstance().getStateApp(s);
        if (stateApp != null && stateApp.getValue() == 0) {
            stateApp.setValue(1);
            stateApp.setStatus(1);
        }
    }
    
    boolean isApplicationEnabled(String string) {
        this.logStartup.log(1000000, 2031809, (Object)string);
        ChoiceModelApp choiceModelApp = SysApp.getInstance().getStateApp(string);
        if (choiceModelApp != null) {
            if ((choiceModelApp.getValue() & 0xFFFFFF00) != 0) {
                this.logStartup.log(1000000, 2031810, (Object)string);
                return false;
            }
            this.logStartup.log(1000000, 2031811, (Object)string);
            return true;
        }
        this.logStartup.log(1000000, 2031812, (Object)string);
        return true;
    }
    
    void criticalStartupError(final Exception ex) {
        this.logStartup.log(1000, 2031813, ex.getMessage(), ex);
        this.logStartup.log(1000, 2031814);
        Framework.getErrorManager().handleError(ex, "Startup failed! HMI is not operable and will terminate!", 0, 3, 0);
    }
    
    WatchDog createBundleStartWatchDog(String string) {
        WatchDog watchDog = Framework.getErrorManager().createWatchDog(this.bundleStartTimeout, null, string, 0, 0, 0);
        return watchDog;
    }
    
    WatchDog createHMIStartWatchDog() {
        WatchDog watchDog = Framework.getErrorManager().createWatchDog(this.hmiStartTimeout, null, "Incomplete HMI startup! System will shut down!", 0, 3, 2);
        return watchDog;
    }
    
    static {
        LASTMODE_ARRAY = new int[] { 256, 1, 0 };
        LASTMODE_DEFAULT = new int[] { 1, 1, 1, 0, 1, 50, 1, 1, 1, 1, 0 };
        StartupUtils.domainActivator = null;
        StartupUtils.instance = null;
    }
}
