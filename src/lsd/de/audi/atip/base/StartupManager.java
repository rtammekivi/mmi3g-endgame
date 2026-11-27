/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.base;

import de.audi.atip.base.DomainHandler;
import de.audi.atip.base.StartupUtils;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.event.EventSink;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.log.LogChannel;
import de.audi.atip.metrics.Consumption;
import de.audi.atip.metrics.Distance;
import de.audi.atip.metrics.Pressure;
import de.audi.atip.metrics.Speed;
import de.audi.atip.metrics.Temperature;
import de.audi.atip.metrics.Volume;
import de.audi.atip.start.PhasedStartup;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.timer.WatchDog;
import de.audi.tghu.storage.Statistic;
import de.audi.tghu.storage.UpgradeHandler;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.io.Reader;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Iterator;
import java.util.Properties;
import java.util.StringTokenizer;
import org.osgi.framework.Bundle;
import org.osgi.framework.BundleContext;
import org.osgi.framework.BundleException;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.service.startlevel.StartLevel;
import org.dsi.ifc.carkombi.DSICarKombi;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystem;
import java.util.Dictionary;

public class StartupManager
implements EventSink,
Runnable {
    private static final String MNFST_HDR_BUNDLE_NAME = "Bundle-Name";
    private static final String BUNDLES_BEFORE_AUDIO = "BeforeAudio";
    private static final String BUNDLES_BEFORE_APP = "BeforeApp";
    private static final String BUNDLES_FULL_START = "FullStart";
    private static final String BUNDELS_ADD_ON = "Addon";
    private static final String BUNDLES_SWDL_ADDON = "SWDLAddon";
    private static final String BUNDLES_SWDL_LASTMODE = "SWDLV2Lastmode";
    private static final String BUNDLES_SWDL_START = "SWDLV2";
    private static final String BUNDLES_SWDLUSER_LASTMODE = "SWDLUserUpdateLastmode";
    private static final String BUNDLES_SWDLUSER_START = "SWDLUser";
    private static final String APP_PREFIX = "LastmodeApp";
    private static final String INIT_DSI_TOKEN = "InitDSI";
    private static final String INIT_HMI_TOKEN = "InitHMI";
    private static final String POST_STARTUP_TOKEN = "PostStartup";
    private static final String SHOW_SCREEN_TOKEN = "ShowScreen";
    private static final String AppSDSToken = "AppSDSManager";
    private static final int AppSDSId = 13;
    private static final String LOG_CH_STARTUP = "Fw.Startup";
    private static final String LOG_CH_STARTUP_EVENT = "Fw.Startup.Event";
    private static final String LOG_CH_BENCHMARK = "Ext.Benchmark";
    private static final String LASTMODE_PRIO = "StartupManager.Lastmode.Prio";
    private static final String BACKGROUND_PRIO = "StartupManager.Background.Prio";
    private static final String SWDLFLAGFILE = "/HBpersistence/SWDL/update.txt";
    public static final String LANGDLFLAGFILE = "/HBpersistence/SWDL/langChange.txt";
    public static final String USER_DL_DETECT = "UserSwdl = true";
    private static final int STATE_INITIAL = 0;
    private static final int STATE_FRAMEWORK_INIT = 5;
    private static final int STATE_LASTMODE_AUDIO = 10;
    private static final int STATE_LASTMODE_SMRUNNING = 15;
    private static final int STATE_LASTMODE_APP = 20;
    private static final int STATE_FRAMEWORK_COMPLETE = 25;
    private static final int STATE_FINISHED = 30;
    private static final long RVC_START_TIMEOUT = 5000L;
    private static final long FULL_FRAMEWORK_START_DELAY = 10000L;
    public static final int OVERRIDE_OFFSET = 128;
    private static StartupManager instance = null;
    private String[] skins;
    private int nrLastmodeApps;
    private int nrSupportApps;
    private int[] lastmodeOrder;
    private AppInfo[] apps;
    private String[] beforeAudio;
    private String[] beforeApp;
    private String[] fullStart;
    private String[] addon;
    private int swdlLastmode;
    private String[] swdl;
    private String[] swdlAddon;
    private int swdlUserLastmode;
    private String[] swdlUser;
    private int lastmodeApp = 1;
    private int lastmodeAudio = 1;
    private int lastmodeSkin = 0;
    private int lastmodeBrightness = 50;
    private int lastmodeDistance = 1;
    private int lastmodeSpeed = 1;
    private int lastmodePressure = 1;
    private int lastmodeTemperature = 1;
    private int lastmodeConsumption = 1;
    private int lastmodeVolume = 1;
    private boolean swdlActive = false;
    private boolean swdlQueried = false;
    private boolean userDlActive = false;
    private BundleContext bc;
    private ServiceRegistration regStartup = null;
    private boolean active = false;
    private int state = 0;
    private WatchDog hmiWatchDog = null;
    private LogChannel logStartup;
    private LogChannel logStartupEvent;
    private LogChannel logbench;
    private StartLevel startLevel = null;
    private HashMap bundleMap = new HashMap((int)80);
    private HashMap handlerMap = new HashMap((int)20);
    private PhasedStartup nullHdlr = new PhasedStartup(){

        public String getName() {
            return null;
        }

        public int getState() {
            return 0;
        }

        public void startAudio() {
        }

        public void startLastmode() {
        }

        public void startFull() {
        }
    };
    private ArrayList highPrio = new ArrayList((int)20);
    private ArrayList lowPrio = new ArrayList((int)60);
    private ATIPEvent pending = null;
    private ATIPEvent pressedEvent = null;
    private boolean rvcPending = true;
    private boolean RVCActive = false;
    private Object syncFullFrameworkStart;
    private Object syncRVCStart;
    private boolean audioAvailable = false;
    private Object syncAudioAvailable;

    class AppInfo {
        int id;
        String name;
        Bundle app;
        Bundle sm;
        Bundle[] hmi;

        AppInfo(int n, String string) {
            this.id = n;
            StringTokenizer stringTokenizer = new StringTokenizer((String)string, (String)",");
            this.name = stringTokenizer.nextToken();
            this.app = ((StartupManager)StartupManager.this).getBundle((String)((String)this.name));
            this.sm = ((StartupManager)StartupManager.this).getBundle((String)((String)stringTokenizer.nextToken()));
            this.hmi = new Bundle[((StartupManager)StartupManager.this).skins.length];
            for (int i = 0; i < ((StartupManager)StartupManager.this).skins.length && stringTokenizer.hasMoreTokens(); ++i) {
                this.hmi[i] = ((StartupManager)StartupManager.this).getBundle((String)((String)stringTokenizer.nextToken()));
            }
            this.setStartLevelApp((int)5);
        }

        String getAppName() {
            return this.name;
        }

        Bundle getApp() {
            return this.app;
        }

        Bundle getSMModule() {
            return this.sm;
        }

        Bundle getHMI(int n) {
            return this.hmi[n];
        }

        boolean readyForAudio() {
            return this.getApp().getState() == 32;
        }

        boolean ready() {
            return this.getApp().getState() == 32 && this.getSMModule().getState() == 32 && this.getHMI((int)((StartupManager)StartupManager.this).lastmodeSkin).getState() == 32;
        }

        void setStartLevelApp(int n) {
            StartupManager.this.setStartLevel((Bundle)this.app, (int)n);
            StartupManager.this.setStartLevel((Bundle)this.sm, (int)n);
            for (int i = 0; i < ((StartupManager)StartupManager.this).skins.length; ++i) {
                StartupManager.this.setStartLevel((Bundle)this.hmi[i], (int)(i == ((StartupManager)StartupManager.this).lastmodeSkin ? n : n + 2));
            }
        }

        void startAudio(ArrayList arrayList) throws BundleException {
            ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartBundle((Bundle)this.app, (boolean)false)));
        }

        void startLastmode(ArrayList arrayList, boolean bl) throws BundleException {
            if (((StartupManager)StartupManager.this).getStartupUtils().isApplicationEnabled((String)this.getAppName())) {
                ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new ChangeTargetDomain((int)this.id)));
                ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartDomain((int)this.id, (int)3)));
                ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartBundle((Bundle)this.hmi[((StartupManager)StartupManager.this).lastmodeSkin], (boolean)false)));
                ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartBundle((Bundle)this.sm, (boolean)false)));
                ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartBundle((Bundle)this.app, (boolean)false, (boolean)bl)));
            }
        }

        void startFull(ArrayList arrayList) throws BundleException {
            if (((StartupManager)StartupManager.this).getStartupUtils().isApplicationEnabled((String)this.getAppName())) {
                if (this.id != 9 && this.id != 8) {
                    ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new ChangeTargetDomain((int)this.id)));
                    ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartDomain((int)this.id, (int)4)));
                }
                ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartBundle((Bundle)this.hmi[((StartupManager)StartupManager.this).lastmodeSkin], (boolean)true)));
                ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartBundle((Bundle)this.sm, (boolean)true)));
                if (this.app != null) {
                    ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartBundle((Bundle)this.app, (boolean)true)));
                }
                if (this.id != 9 && this.id != 8) {
                    ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new WaitForDomain((int)this.id, (int)4)));
                }
            }
        }

        void startallskins(ArrayList arrayList) throws BundleException {
            if (((StartupManager)StartupManager.this).getStartupUtils().isApplicationEnabled((String)this.getAppName())) {
                for (int i = 0; i < this.hmi.length; ++i) {
                    ((StartupManager)StartupManager.this).enqueue((ArrayList)((ArrayList)arrayList), (Runnable)((Runnable)new StartBundle((Bundle)this.hmi[i], (boolean)true)));
                }
            }
        }
    }

    class StartDomain
    implements Runnable {
        int domain;
        int status;

        StartDomain(int n, int n2) {
            this.domain = DomainHandler.getDomainForApp((int)n);
            this.status = n2;
        }

        public void run() {
            StartupManager.this.getDomainHandler().prepareDomain((int)this.domain, (int)this.status);
        }
    }

    class WaitForDomain
    implements Runnable {
        int domain;
        int status;

        WaitForDomain(int n, int n2) {
            this.domain = DomainHandler.getDomainForApp((int)n);
            this.status = n2;
        }

        public void run() {
            StartupManager.this.getDomainHandler().waitForDomain((int)this.domain, (int)this.status);
        }
    }

    class ShowFirstScreen
    implements Runnable {
        ShowFirstScreen() {
        }

        public void run() {
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: before ShowFirstScreen");
            ((StartupManager)StartupManager.this).setupWaitForRVC();
            ((StartupManager)StartupManager.this).setupWaitForFirstScreen();
            ((StartupManager)StartupManager.this).setupWaitForFirstAudio();
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: checkInitialPowerStateValidity");
            ((StartupManager)StartupManager.this).getStartupUtils().checkInitialPowerStateValidity();
            ((StartupManager)StartupManager.this).setState((int)((int)15));
            if (System.getProperty((String)"SYNC_EARLY_RVC").equalsIgnoreCase((String)"true")) {
                ((StartupManager)StartupManager.this).waitForRVC();
                if (((StartupManager)StartupManager.this).rvcPending) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000, (String)"StartupManager: waiting for RVC failed!");
                }
            }
            ((StartupManager)StartupManager.this).getStartupUtils().setKbdIlluminationForSwdl((int)((StartupManager)StartupManager.this).lastmodeApp);
            if (StartupUtils.getInstance().isApplicationEnabled((String)"AppNavi")) {
                SysApp.getInstance().getNavProgressMonitor().start();
            }
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: wait for system and combi SM modules to be registered");
            ((StartupManager)StartupManager.this).getStartupUtils().waitForSystemSMM();
            ((StartupManager)StartupManager.this).getStartupUtils().waitForCombiSMM();
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: send initial statemachine event");
            ((StartupManager)StartupManager.this).getStartupUtils().fireInitialEvent();
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: before waitForFirstScreen");
            ((StartupManager)StartupManager.this).waitForFirstScreen();
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: after waitForFirstScreen");
            ((StartupManager)StartupManager.this).logbench.log((int)100000, (int)2031636);
            try {
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: switchToHMI");
                if (!((StartupManager)StartupManager.this).RVCActive) {
                    ((StartupManager)StartupManager.this).getStartupUtils().switchToHMI();
                }
            }
            catch (Exception exception) {
                ((StartupManager)StartupManager.this).logStartup.log((int)10000, (int)2031637, (Throwable)exception);
                throw new RuntimeException((String)"ShowFirstScreen failed!");
            }
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: first Screen is displayed, now wait for Audio");
            ((StartupManager)StartupManager.this).waitForAudio();
            if (!((StartupManager)StartupManager.this).audioAvailable) {
                ((StartupManager)StartupManager.this).logStartup.log((int)10000, (String)"StartupManager: waiting for audio failed!");
            }
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: after ShowFirstScreen");
        }
    }

    class ChangeTargetDomain
    implements Runnable {
        int domain;

        ChangeTargetDomain(int n) {
            this.domain = DomainHandler.getDomainForApp((int)n);
        }

        public void run() {
            StartupManager.this.getDomainHandler().setNextToStart((int)this.domain);
        }
    }

    class StartBundle
    implements Runnable {
        Bundle bundle;
        boolean fullStart;
        boolean markAppAsStarted;

        StartBundle(Bundle bundle, boolean bl, boolean bl2) {
            this.bundle = bundle;
            this.fullStart = bl;
            this.markAppAsStarted = bl2;
        }

        StartBundle(Bundle bundle, boolean bl) {
            this((Bundle)bundle, (boolean)bl, (boolean)bl);
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void run() {
            WatchDog watchDog = null;
            try {
                watchDog = ((StartupManager)StartupManager.this).getStartupUtils().createBundleStartWatchDog((String)("Start of bundle " + ((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)) + " timed out!"));
                String string = ((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle));
                if (string != null && string.indexOf((String)"DSI") >= 0) {
                    ((StartupManager)StartupManager.this).logbench.log((int)1000000, (int)0x1F0001, (Object)string, (long)System.currentTimeMillis());
                    StartupManager.this.startBundle((Bundle)this.bundle);
                    ((StartupManager)StartupManager.this).logbench.log((int)1000000, (int)2031618, (Object)string, (long)System.currentTimeMillis());
                } else {
                    StartupManager.this.startBundle((Bundle)this.bundle);
                }
                if (this.bundle != null && this.fullStart) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000000, (int)2031619, (Object)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)));
                    StartupManager.this.getPhasedStartupHandler(StartupManager.this.getBundleName(this.bundle)).startFull();
                }
                if (this.markAppAsStarted && string != null && (string.startsWith((String)"App") || "SMSystem".equals((Object)string))) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000000, (int)2031620, (Object)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)));
                    ((StartupManager)StartupManager.this).getStartupUtils().applicationStarted((String)string);
                }
            }
            catch (BundleException bundleException) {
                ((StartupManager)StartupManager.this).logStartup.log((int)10000, (int)2031621, (Object)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)), (Throwable)bundleException);
                ((StartupManager)StartupManager.this).getStartupUtils().applicationFailed((String)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)));
                if ("FwAppMgr".equals((Object)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)))) {
                    throw new RuntimeException((String)("Start of Bundle: " + ((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)) + " failed!"));
                }
            }
            catch (RuntimeException runtimeException) {
                ((StartupManager)StartupManager.this).getStartupUtils().applicationFailed((String)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)));
                if (this.fullStart) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000, (int)2031622, (Object)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)), (Throwable)runtimeException);
                } else {
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000, (int)2031621, (Object)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)), (Throwable)runtimeException);
                }
                if ("FwAppMgr".equals((Object)((StartupManager)StartupManager.this).getBundleName((Bundle)((Bundle)this.bundle)))) {
                    throw runtimeException;
                }
            }
            finally {
                if (watchDog != null) {
                    watchDog.cancel();
                }
            }
        }
    }

    class InitDSI
    implements Runnable {
        InitDSI() {
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void run() {
            ((StartupManager)StartupManager.this).logbench.log((int)100000, (int)2031623);
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031624);
            ((StartupManager)StartupManager.this).getStartupUtils().initJDSIActivator();
            ((StartupManager)StartupManager.this).getStartupUtils().initDomainHandler();
            if (!((StartupManager)StartupManager.this).swdlActive) {
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031626);
                ((StartupManager)StartupManager.this).initPersistentData();
                ((StartupManager)StartupManager.this).getStartupUtils().setSkin((String)((StartupManager)StartupManager.this).skins[((StartupManager)StartupManager.this).lastmodeSkin]);
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031627);
                ((StartupManager)StartupManager.this).getStartupUtils().initPowerManager();
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031628);
                ((StartupManager)StartupManager.this).getStartupUtils().startDSIService((String)org.dsi.ifc.carparkingsystem.DSICarParkingSystem.class.getName(), (int)0);
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031629);
                ((StartupManager)StartupManager.this).getStartupUtils().startDSIService((String)org.dsi.ifc.carservice.DSICarService.class.getName(), (int)0);
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (String)"StartupManager: starting CarKombi DSI !");
                ((StartupManager)StartupManager.this).getStartupUtils().startDSIService((String)org.dsi.ifc.carkombi.DSICarKombi.class.getName(), (int)0);
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031630);
                if (!StartupManager.this.isDownloadActive()) {
                    try {
                        synchronized (StartupManager.this) {
                            StartupManager.this.enqueueLastmodeAudio();
                        }
                    }
                    catch (BundleException bundleException) {
                        ((StartupManager)StartupManager.this).logStartup.log((int)10000, (int)0x1F000F, (Throwable)bundleException);
                    }
                }
            } else {
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)0x1F0010);
                ((StartupManager)StartupManager.this).initPersistentDataSwdl();
            }
        }
    }

    class InitHMI
    implements Runnable {
        InitHMI() {
        }

        public void run() {
            ((StartupManager)StartupManager.this).getStartupUtils().initHMI((int)((StartupManager)StartupManager.this).lastmodeBrightness);
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031625);
            ((StartupManager)StartupManager.this).getStartupUtils().startDSIService((String)"org.dsi.ifc.keypanel.DSIKeyPanel", (int)0);
        }
    }

    class LastmodeAudioReached
    implements Runnable {
        int lmAudio;

        LastmodeAudioReached(int n) {
            this.lmAudio = n;
        }

        public void run() {
            ((StartupManager)StartupManager.this).activateLastmodeAudio((int)((int)this.lmAudio));
        }
    }

    class LastmodeAppReached
    implements Runnable {
        int lmApp;

        LastmodeAppReached(int n) {
            this.lmApp = n;
        }

        public void run() {
            ((StartupManager)StartupManager.this).getStartupUtils().checkSystemApplications();
            if (((StartupManager)StartupManager.this).activateLastmodeApp((int)((int)this.lmApp))) {
                ((StartupManager)StartupManager.this).logbench.log((int)100000, (String)"[Startup] Lastmode app reached!");
                try {
                    ((StartupManager)StartupManager.this).getStartupUtils().setKbdIlluminationForSwdl((int)this.lmApp);
                    ((StartupManager)StartupManager.this).getStartupUtils().applicationStarted((String)((StartupManager)StartupManager.this).getAppInfo((int)((int)this.lmApp)).getAppName());
                }
                catch (Exception exception) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)100000, (int)2031634, (Throwable)exception);
                }
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031635);
                Thread.currentThread().setPriority((int)((StartupManager)StartupManager.this).getThreadPriority((String)((String)StartupManager.BACKGROUND_PRIO), (int)((int)5)));
                ((StartupManager)StartupManager.this).logbench.log((int)100000, (int)2031636);
                try {
                    ((StartupManager)StartupManager.this).getStartupUtils().fullFrameworkStart();
                }
                catch (Exception exception) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000, (int)2031637, (Throwable)exception);
                    throw new RuntimeException((String)"Full Framework start failed!");
                }
                ((StartupManager)StartupManager.this).setState((int)((int)25));
                ((StartupManager)StartupManager.this).logStartup.log((int)100000000, (String)"%1", (Object)Statistic.dump());
                ((StartupManager)StartupManager.this).logbench.log((int)100000, (int)2031638);
            }
        }
    }

    class LastmodeSWDLReached
    implements Runnable {
        LastmodeSWDLReached() {
        }

        public void run() {
            ((StartupManager)StartupManager.this).getStartupUtils().checkSystemBundle();
            if (StartupManager.this.activateLastmodeApp((int)((int)StartupManager.this.swdlLastmode))) {
                ((StartupManager)StartupManager.this).getStartupUtils().fireInitialEvent();
                try {
                    ((StartupManager)StartupManager.this).getStartupUtils().setKbdIlluminationForSwdl((int)((StartupManager)StartupManager.this).lastmodeApp);
                }
                catch (Exception exception) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)100000, (int)2031634, (Throwable)exception);
                }
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031635);
                Thread.currentThread().setPriority((int)((StartupManager)StartupManager.this).getThreadPriority((String)((String)StartupManager.BACKGROUND_PRIO), (int)((int)5)));
                ((StartupManager)StartupManager.this).waitForFirstScreen();
                try {
                    ((StartupManager)StartupManager.this).getStartupUtils().sendSwdlMessage();
                    ((StartupManager)StartupManager.this).getStartupUtils().switchToHMI();
                    ((StartupManager)StartupManager.this).getStartupUtils().fullFrameworkStart();
                }
                catch (Exception exception) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000, (int)2031637, (Throwable)exception);
                    throw new RuntimeException((String)"Full Framework start failed!");
                }
                ((StartupManager)StartupManager.this).setState((int)((int)25));
                try {
                    String string = StartupManager.this.getAppInfo((int)((int)StartupManager.this.swdlLastmode)).getAppName();
                    ((StartupManager)StartupManager.this).logbench.log((int)1000000, (int)2031639, (Object)string, (long)System.currentTimeMillis());
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000000, (int)2031619, (Object)string);
                    ((StartupManager)StartupManager.this).getPhasedStartupHandler((String)((String)string)).startFull();
                    ((StartupManager)StartupManager.this).getStartupUtils().applicationStarted((String)string);
                    ((StartupManager)StartupManager.this).logbench.log((int)1000000, (int)2031640, (Object)string, (long)System.currentTimeMillis());
                }
                catch (Exception exception) {
                    StartupManager.this.logStartup.log((int)10000, (String)"StartupManager: startFull of Lastmode App %1 failed!", (Object)StartupManager.this.getAppInfo((int)((int)StartupManager.this.swdlLastmode)).getAppName(), (Throwable)exception);
                }
            }
        }
    }

    class LastmodeUserSWDLReached
    implements Runnable {
        LastmodeUserSWDLReached() {
        }

        public void run() {
            ((StartupManager)StartupManager.this).getStartupUtils().checkUSerSwdlApplications();
            if (StartupManager.this.activateLastmodeApp((int)((int)StartupManager.this.swdlLastmode))) {
                ((StartupManager)StartupManager.this).getStartupUtils().fireInitialEvent();
                try {
                    ((StartupManager)StartupManager.this).getStartupUtils().setKbdIlluminationForSwdl((int)((StartupManager)StartupManager.this).swdlLastmode);
                }
                catch (Exception exception) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)100000, (int)2031634, (Throwable)exception);
                }
                ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031641);
                Thread.currentThread().setPriority((int)((StartupManager)StartupManager.this).getThreadPriority((String)((String)StartupManager.BACKGROUND_PRIO), (int)((int)5)));
                ((StartupManager)StartupManager.this).waitForFirstScreen();
                SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue((int)0);
                SysApp.getInstance().getModelBank().settingsLangInfoDirectJumpChoice.setValue((int)1);
                try {
                    ((StartupManager)StartupManager.this).getStartupUtils().sendSwdlMessage();
                    ((StartupManager)StartupManager.this).getStartupUtils().switchToHMI();
                    ((StartupManager)StartupManager.this).getStartupUtils().fullFrameworkStart();
                }
                catch (Exception exception) {
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000, (int)2031637, (Throwable)exception);
                    throw new RuntimeException((String)"Full Framework start failed!");
                }
                ((StartupManager)StartupManager.this).setState((int)((int)25));
                try {
                    String string = StartupManager.this.getAppInfo((int)((int)StartupManager.this.swdlLastmode)).getAppName();
                    ((StartupManager)StartupManager.this).logbench.log((int)1000000, (int)2031639, (Object)string, (long)System.currentTimeMillis());
                    ((StartupManager)StartupManager.this).logStartup.log((int)10000000, (int)2031619, (Object)string);
                    ((StartupManager)StartupManager.this).getPhasedStartupHandler((String)((String)string)).startFull();
                    ((StartupManager)StartupManager.this).getStartupUtils().applicationStarted((String)string);
                    ((StartupManager)StartupManager.this).logbench.log((int)1000000, (int)2031640, (Object)string, (long)System.currentTimeMillis());
                }
                catch (Exception exception) {
                    StartupManager.this.logStartup.log((int)10000, (String)"StartupManager: startFull of Lastmode App %1 failed!", (Object)StartupManager.this.getAppInfo((int)((int)StartupManager.this.swdlUserLastmode)).getAppName(), (Throwable)exception);
                }
            }
        }
    }

    class PostStartup
    implements Runnable {
        PostStartup() {
        }

        public void run() {
            ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031642);
            StartupManager.this.getDomainHandler().setNextToStart((int)13);
            StartupManager.this.getDomainHandler().prepareDomain((int)13, (int)4);
            ((StartupManager)StartupManager.this).getStartupUtils().allowPersistenceFlushing();
            ((StartupManager)StartupManager.this).logbench.log((int)100000, (int)2031643);
        }
    }

    class SendEvent
    implements Runnable {
        ATIPEvent pressed;
        ATIPEvent released;

        SendEvent(ATIPEvent aTIPEvent, ATIPEvent aTIPEvent2) {
            this.pressed = aTIPEvent;
            this.released = aTIPEvent2;
        }

        SendEvent(ATIPEvent aTIPEvent) {
            this.pressed = aTIPEvent;
            this.released = null;
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void run() {
            if (this.released == null) {
                ((StartupManager)StartupManager.this).getStartupUtils().forwardEvent((ATIPEvent)this.pressed);
            } else {
                synchronized (StartupManager.this) {
                    if (((StartupManager)StartupManager.this).pending == this.released) {
                        if (!((StartupManager)StartupManager.this).isLastmodeAppReached()) {
                            ((StartupManager)StartupManager.this).getStartupUtils().setKbdIlluminationForSwdl((int)((KeyEvent)((StartupManager)StartupManager.this).pending).getKeyCode());
                        }
                        ((StartupManager)StartupManager.this).logStartup.log((int)1000000, (int)2031644);
                        ((StartupManager)StartupManager.this).getStartupUtils().forwardEvent((ATIPEvent)this.pressed);
                        ((StartupManager)StartupManager.this).getStartupUtils().forwardEvent((ATIPEvent)this.released);
                        ((StartupManager)StartupManager.this).pending = null;
                    }
                }
            }
        }
    }

    private void setupWaitForFirstScreen() {
        this.syncFullFrameworkStart = new Object();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void triggerFirstScreenDisplayed() {
        if (this.syncFullFrameworkStart != null) {
            try {
                synchronized (this.syncFullFrameworkStart) {
                    this.syncFullFrameworkStart.notify();
                    this.syncFullFrameworkStart = null;
                }
            }
            catch (NullPointerException nullPointerException) {
                // empty catch block
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void waitForFirstScreen() {
        if (this.syncFullFrameworkStart != null) {
            try {
                synchronized (this.syncFullFrameworkStart) {
                    try {
                        this.syncFullFrameworkStart.wait((long)10000L);
                    }
                    catch (InterruptedException interruptedException) {
                        Thread.interrupted();
                    }
                    this.syncFullFrameworkStart = null;
                }
            }
            catch (NullPointerException nullPointerException) {
                // empty catch block
            }
        }
    }

    private void setupWaitForRVC() {
        this.syncRVCStart = new Object();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void waitForRVC() {
        if (this.syncRVCStart != null) {
            try {
                synchronized (this.syncRVCStart) {
                    if (this.rvcPending) {
                        try {
                            this.syncRVCStart.wait((long)5000L);
                        }
                        catch (InterruptedException interruptedException) {
                            Thread.interrupted();
                        }
                        this.syncRVCStart = null;
                    }
                }
            }
            catch (NullPointerException nullPointerException) {
                // empty catch block
            }
        }
    }

    private void setupWaitForFirstAudio() {
        this.syncAudioAvailable = new Object();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void waitForAudio() {
        if (this.syncAudioAvailable != null) {
            try {
                synchronized (this.syncAudioAvailable) {
                    if (!this.audioAvailable) {
                        try {
                            this.syncAudioAvailable.wait((long)10000L);
                        }
                        catch (InterruptedException interruptedException) {
                            Thread.interrupted();
                        }
                    }
                    this.syncAudioAvailable = null;
                }
            }
            catch (NullPointerException nullPointerException) {
                // empty catch block
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void triggerFirstAudio() {
        this.logStartup.log((int)1000000, (String)"StartupManager: triggerFirstAudio");
        this.audioAvailable = true;
        if (this.syncAudioAvailable != null) {
            try {
                synchronized (this.syncAudioAvailable) {
                    this.syncAudioAvailable.notify();
                    this.syncAudioAvailable = null;
                }
            }
            catch (NullPointerException nullPointerException) {
                // empty catch block
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setRVCActive(boolean bl) {
        this.logStartup.log((int)10000, (String)"StartupManager: setRVCActive (%1)", (Object)(bl ? "active" : "inactive"));
        this.RVCActive = bl;
        this.rvcPending = false;
        if (this.syncRVCStart != null) {
            try {
                synchronized (this.syncRVCStart) {
                    this.syncRVCStart.notify();
                }
            }
            catch (NullPointerException nullPointerException) {
                // empty catch block
            }
        }
    }

    DomainHandler getDomainHandler() {
        return this.getStartupUtils().getDomainHandler();
    }

    private StartupManager() {
        this.bc = this.getStartupUtils().getBundleContext();
        this.bundleMap = new HashMap();
        this.handlerMap = new HashMap();
        this.logStartup = this.getStartupUtils().getLogChannel((String)LOG_CH_STARTUP);
        this.logStartupEvent = this.getStartupUtils().getLogChannel((String)LOG_CH_STARTUP_EVENT);
        this.logbench = this.getStartupUtils().getLogChannel((String)LOG_CH_BENCHMARK);
        this.logbench.log((int)1000000, (int)2031645, (long)System.currentTimeMillis());
        ServiceReference serviceReference = this.bc.getServiceReference((String)org.osgi.service.startlevel.StartLevel.class.getName());
        if (serviceReference != null) {
            this.startLevel = (StartLevel)this.bc.getService((ServiceReference)serviceReference);
        } else {
            this.startLevel = new StartLevel(){

                public int getStartLevel() {
                    return 0;
                }

                public void setStartLevel(int n) {
                }

                public int getBundleStartLevel(Bundle bundle) {
                    return 0;
                }

                public void setBundleStartLevel(Bundle bundle, int n) {
                }

                public int getInitialBundleStartLevel() {
                    return 0;
                }

                public void setInitialBundleStartLevel(int n) {
                }

                public boolean isBundlePersistentlyStarted(Bundle bundle) {
                    return false;
                }
            };
        }
        this.initBundleMap();
        this.readConfigData();
        this.logbench.log((int)1000000, (int)2031646, (long)System.currentTimeMillis());
    }

    public static synchronized StartupManager getInstance() {
        if (instance == null) {
            instance = new StartupManager();
        }
        return instance;
    }

    private StartLevel getStartLevelService() {
        return this.startLevel;
    }

    private AppInfo getAppInfo(int n) {
        if (n > 128) {
            n -= 128;
        }
        return this.apps[n - 1];
    }

    private Bundle getBundle(String string) {
        return (Bundle)this.bundleMap.get((Object)string);
    }

    private String getBundleName(Bundle bundle) {
        return bundle == null ? null : (String)bundle.getHeaders().get((Object)MNFST_HDR_BUNDLE_NAME);
    }

    private synchronized void setState(int n) {
        this.state = n;
        this.logStartup.log((int)1000000, (int)0x1F001F, (long)((long)n));
        this.logbench.log((int)1000000, (int)0x1F001F, (long)((long)n));
        if (n == 30) {
            if (this.hmiWatchDog != null) {
                this.hmiWatchDog.cancel();
            }
            this.getStartupUtils().sendDoneMessage();
            this.logStartup.log((int)100000, (String)"%1", (Object)this.getDomainHandler().getDomainStartupTimerAsString());
            if (this.pressedEvent != null) {
                this.getStartupUtils().forwardEvent((ATIPEvent)this.pressedEvent);
                this.pressedEvent = null;
            }
        }
    }

    public void setLastmodeSkin(final String s, final boolean b) {
        if (s != null) {
            int i = 0;
            while (i < this.skins.length) {
                if (s.equals(this.skins[i])) {
                    this.lastmodeSkin = i;
                    if (b && !this.isDownloadActive()) {
                        this.getStartupUtils().writePersistentLastMode(this, 4, true);
                        break;
                    }
                    break;
                }
                else {
                    ++i;
                }
            }
        }
    }

    public int getState() {
        return this.state;
    }

    public int getLastmode() {
        return this.lastmodeApp;
    }

    public int getLastmodeAudio() {
        return this.lastmodeAudio;
    }

    public int getLastmodeSkin() {
        return this.lastmodeSkin;
    }

    public int getLastmodeBrightness() {
        return this.lastmodeBrightness;
    }

    public int getLastmodeDistance() {
        return this.lastmodeDistance;
    }

    public int getLastmodeSpeed() {
        return this.lastmodeSpeed;
    }

    public int getLastmodePressure() {
        return this.lastmodePressure;
    }

    public int getLastmodeTemperature() {
        return this.lastmodeTemperature;
    }

    public int getLastmodeVolume() {
        return this.lastmodeVolume;
    }

    public int getLastmodeConsumption() {
        return this.lastmodeConsumption;
    }

    public String getLastmodeSkinName() {
        return this.skins[this.getLastmodeSkin()];
    }

    public void setLastmode(int n, boolean bl) {
        this.getStartupUtils().setInitialApplication((int)n);
        if (this.isValidLastmode((int)n)) {
            int n2 = 1;
            if (this.isValidAudioLastmode((int)n)) {
                this.lastmodeAudio = n;
                n2 |= 2;
            }
            this.lastmodeApp = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)n2, (boolean)false);
            }
        }
    }

    void setLastmodeAudio(int n, boolean bl) {
        if (this.isValidAudioLastmode((int)n)) {
            this.lastmodeAudio = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)2, (boolean)false);
            }
        }
    }

    public void setLastmodeBrightness(int n, boolean bl) {
        if (this.isValidBrightnessLastmode((int)n)) {
            this.lastmodeBrightness = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)16, (boolean)false);
            }
        }
    }

    public void setLastmodeDistance(int n, boolean bl) {
        if (Distance.unitIsValid((int)n)) {
            this.lastmodeDistance = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)32, (boolean)false);
            }
        }
    }

    public void setLastmodeSpeed(int n, boolean bl) {
        if (Speed.unitIsValid((int)n)) {
            this.lastmodeSpeed = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)64, (boolean)false);
            }
        }
    }

    public void setLastmodePressure(int n, boolean bl) {
        if (Pressure.unitIsValid((int)n)) {
            this.lastmodePressure = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)128, (boolean)false);
            }
        }
    }

    public void setLastmodeTemperature(int n, boolean bl) {
        if (Temperature.unitIsValid((int)n)) {
            this.lastmodeTemperature = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)256, (boolean)false);
            }
        }
    }

    public void setLastmodeVolume(int n, boolean bl) {
        if (Volume.unitIsValid((int)n)) {
            this.lastmodeVolume = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)512, (boolean)false);
            }
        }
    }

    public void setLastmodeConsumption(int n, boolean bl) {
        if (Consumption.unitIsValid((int)n)) {
            this.lastmodeConsumption = n;
            if (bl && !this.isDownloadActive()) {
                this.getStartupUtils().writePersistentLastMode((StartupManager)this, (int)1024, (boolean)false);
            }
        }
    }

    private boolean isValidBrightnessLastmode(int n) {
        return n >= 0 && n <= 100;
    }

    private boolean isLastmodeAudioReached() {
        return this.getState() >= 10;
    }

    private boolean isSMRunning() {
        return this.getState() >= 15;
    }

    private boolean isLastmodeAppReached() {
        return this.getState() >= 20;
    }

    private StartupUtils getStartupUtils() {
        return StartupUtils.getInstance();
    }

    private boolean isUserUpdate(File file) {
        if (file.exists()) {
            try {
                BufferedReader bufferedReader = new BufferedReader((Reader)new FileReader((File)file));
                for (int i = 0; i < 20; ++i) {
                    String string = bufferedReader.readLine();
                    if (string == null) {
                        bufferedReader.close();
                        return false;
                    }
                    if (string.startsWith((String)USER_DL_DETECT)) {
                        bufferedReader.close();
                        return true;
                    }
                }
            }
            catch (IOException iOException) {
                return false;
            }
        }
        return false;
    }

    public boolean isSwdlActive() {
        boolean bl = false;
        if (!this.swdlQueried) {
            this.logStartup.log((int)1000000, (String)"checking %1 and %2", (Object)SWDLFLAGFILE, (Object)LANGDLFLAGFILE);
            File file = new File((String)LANGDLFLAGFILE);
            File file2 = new File((String)SWDLFLAGFILE);
            this.logStartup.log((int)10000000, (String)"\t%1 %2", (Object)LANGDLFLAGFILE, (Object)(file.exists() ? "exists" : "does not exist"));
            this.logStartup.log((int)10000000, (String)"\t%1 %2", (Object)SWDLFLAGFILE, (Object)(file2.exists() ? "exists" : "does not exist"));
            if (file.exists()) {
                bl = true;
                if (file2.exists()) {
                    bl = this.isUserUpdate((File)file2);
                    this.logStartup.log((int)1000000, (String)"delete %1", (Object)SWDLFLAGFILE);
                    if (!file2.delete()) {
                        this.logStartup.log((int)100000, (String)"Could not delete %1", (Object)SWDLFLAGFILE);
                    }
                }
                if (!file2.exists() || !bl) {
                    this.logStartup.log((int)1000000, (String)"delete %1", (Object)LANGDLFLAGFILE);
                    if (!file.delete()) {
                        this.logStartup.log((int)100000, (String)"Could not delete %1", (Object)LANGDLFLAGFILE);
                    }
                }
            }
            if (file2.exists() && !bl) {
                this.userDlActive = this.isUserUpdate((File)file2);
                this.swdlActive = !this.userDlActive;
            } else {
                this.swdlActive = false;
                this.userDlActive = false;
            }
            this.swdlQueried = true;
        }
        return this.swdlActive;
    }

    public boolean isUserDownloadActive() {
        if (!this.swdlQueried) {
            this.isSwdlActive();
        }
        return this.userDlActive;
    }

    public boolean isDownloadActive() {
        return this.isSwdlActive() || this.isUserDownloadActive();
    }

    public void persistenceIsAvailable() {
        this.getStartupUtils().persistenceIsAvailable();
    }

    private void initPersistentData() {
        this.logStartup.log((int)1000000, (int)2031648);
        this.getStartupUtils().initDSIPersistence();
        UpgradeHandler.checkVersionUpdate();
        this.getStartupUtils().initSysApp((boolean)true);
        this.getStartupUtils().readPersistentLastMode((StartupManager)this);
        this.getStartupUtils().initLanguageManager();
        Distance.setSystemUnit((int)this.lastmodeDistance);
        Speed.setSystemUnit((int)this.lastmodeSpeed);
        Temperature.setSystemUnit((int)this.lastmodeTemperature);
        Pressure.setSystemUnit((int)this.lastmodePressure);
        if (!this.isDownloadActive()) {
            ATIPThreadPool.getDefault().execute((Runnable)new Runnable(){

                /*
                 * WARNING - Removed try catching itself - possible behaviour change.
                 */
                public void run() {
                    Thread.currentThread().setName((String)(Thread.currentThread().getName() + "StartupManager: delayed writeback of lastmode data"));
                    try {
                        synchronized (this) {
                            this.wait((long)90000L);
                        }
                    }
                    catch (InterruptedException interruptedException) {
                        Thread.interrupted();
                    }
                    {
                        ((StartupManager)StartupManager.this).getStartupUtils().writePersistentLastMode((StartupManager)StartupManager.this, (int)2047, (boolean)true);
                        return;
                    }
                }
            });
        }
    }

    private void initPersistentDataSwdl() {
        this.logStartup.log((int)1000000, (int)2031649);
        this.getStartupUtils().initDSIPersistence();
        this.getStartupUtils().initSysApp((boolean)false);
        this.getStartupUtils().initLanguageManager();
    }

    private void initBundleMap() {
        this.logStartup.log((int)1000000, (int)2031650);
        this.logbench.log((int)1000000, (int)2031651, (long)System.currentTimeMillis());
        Bundle[] bundleArray = this.bc.getBundles();
        for (int i = 0; i < bundleArray.length; ++i) {
            Bundle bundle = bundleArray[i];
            String string = this.getBundleName((Bundle)bundle);
            if (string != null) {
                this.bundleMap.put((Object)string, (Object)bundle);
            }
        }
        this.logbench.log((int)1000000, (int)2031652, (long)System.currentTimeMillis());
    }

    private String[] readList(String string) {
        StringTokenizer stringTokenizer = new StringTokenizer((String)string, (String)",");
        String[] stringArray = new String[stringTokenizer.countTokens()];
        for (int i = 0; i < stringArray.length; ++i) {
            stringArray[i] = stringTokenizer.nextToken();
        }
        return stringArray;
    }

    private int[] readIntList(String string) {
        int[] nArray = null;
        try {
            StringTokenizer stringTokenizer = new StringTokenizer((String)string, (String)",");
            nArray = new int[stringTokenizer.countTokens()];
            for (int i = 0; i < nArray.length; ++i) {
                nArray[i] = Integer.parseInt((String)stringTokenizer.nextToken());
            }
        }
        catch (NumberFormatException numberFormatException) {
            int n = this.nrLastmodeApps + this.nrSupportApps;
            nArray = new int[n];
            for (int i = 0; i < n; ++i) {
                nArray[i] = i + 1;
            }
        }
        return nArray;
    }

    private void enqueueList(final ArrayList list, final String[] array, final boolean b) throws BundleException {
        for (int i = 0; i < array.length; ++i) {
            final String s = array[i];
            final Bundle bundle = this.getBundle(s);
            if (bundle != null) {
                if ("AppSDSManager".equals(s)) {
                    if (SysConst.getSysConst(33) == 1) {
                        this.enqueue(list, new ChangeTargetDomain(13));
                        this.enqueue(list, new StartDomain(13, 4));
                        this.enqueue(list, new StartBundle(bundle, true));
                        this.enqueue(list, new WaitForDomain(13, 4));
                    }
                }
                else {
                    this.enqueue(list, new StartBundle(bundle, true));
                }
            }
            else if ("InitDSI".equals(s)) {
                this.enqueue(list, new InitDSI());
            }
            else if ("InitHMI".equals(s)) {
                this.enqueue(list, new InitHMI());
            }
            else if ("PostStartup".equals(s)) {
                this.enqueue(list, new PostStartup());
            }
            else if ("ShowScreen".equals(s)) {
                this.enqueue(list, new ShowFirstScreen());
            }
            else if (s.startsWith("LastmodeApp")) {
                final int int1 = Integer.parseInt(s.substring("LastmodeApp".length()));
                final AppInfo appInfo = this.getAppInfo(int1);
                if (b) {
                    if (int1 == 7 && !this.isLastmodeAppReached() && !this.isUserDownloadActive()) {
                        appInfo.startLastmode(list, false);
                    }
                    else {
                        appInfo.startFull(list);
                    }
                }
                else {
                    appInfo.startAudio(list);
                }
            }
            else {
                this.logStartup.log(100000, 2031653, s);
            }
        }
    }

    void setStartLevel(Bundle bundle, int n) {
        if (bundle != null) {
            this.getStartLevelService().setBundleStartLevel((Bundle)bundle, (int)n);
        }
    }

    private void setStartLevelList(String[] stringArray, int n) {
        for (int i = 0; i < stringArray.length; ++i) {
            this.setStartLevel((Bundle)this.getBundle((String)stringArray[i]), (int)n);
        }
    }

    protected ClassLoader getResourceClassLoader() {
        return this.getClass().getClassLoader() != null ? this.getClass().getClassLoader() : ClassLoader.getSystemClassLoader();
    }

    private void readConfigData() {
        this.logStartup.log((int)1000000, (int)2031650);
        this.logbench.log((int)1000000, (int)2031654, (long)System.currentTimeMillis());
        Properties properties = this.getStartupUtils().getLastmodeProperties();
        this.logStartup.log((int)100000000, (int)2031655, (Object)"Skins", (Object)((String)properties.get((Object)"Skins")));
        this.skins = this.readList((String)((String)properties.get((Object)"Skins")));
        this.logStartup.log((int)100000000, (int)2031655, (Object)"LastmodeApps", (Object)((String)properties.get((Object)"LastmodeApps")));
        this.nrLastmodeApps = Integer.parseInt((String)((String)properties.get((Object)"LastmodeApps")));
        this.logStartup.log((int)100000000, (int)2031655, (Object)"SupportApps", (Object)((String)properties.get((Object)"SupportApps")));
        this.nrSupportApps = Integer.parseInt((String)((String)properties.get((Object)"SupportApps")));
        this.logStartup.log((int)100000000, (int)2031655, (Object)"LastmodeOrder", (Object)((String)properties.get((Object)"LastmodeOrder")));
        this.lastmodeOrder = this.readIntList((String)properties.getProperty((String)"LastmodeOrder"));
        this.apps = new AppInfo[this.nrLastmodeApps + this.nrSupportApps];
        int n;
        for (n = 0; n < this.nrLastmodeApps; ++n) {
            this.logStartup.log((int)100000000, (int)2031655, (Object)(APP_PREFIX + (n + 1)), (Object)((String)properties.get((Object)(APP_PREFIX + (n + 1)))));
            this.apps[n] = this.new AppInfo((int)(n + 1), (String)((String)properties.get((Object)(APP_PREFIX + (n + 1)))));
        }
        for (n = 0; n < this.nrSupportApps; ++n) {
            this.logStartup.log((int)100000000, (int)2031655, (Object)(APP_PREFIX + (n + this.nrLastmodeApps + 1)), (Object)((String)properties.get((Object)(APP_PREFIX + (n + this.nrLastmodeApps + 1)))));
            this.apps[n + this.nrLastmodeApps] = this.new AppInfo((int)(n + this.nrLastmodeApps + 1), (String)((String)properties.get((Object)(APP_PREFIX + (n + this.nrLastmodeApps + 1)))));
        }
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDLES_BEFORE_AUDIO, (Object)((String)properties.get((Object)BUNDLES_BEFORE_AUDIO)));
        this.beforeAudio = this.readList((String)((String)properties.get((Object)BUNDLES_BEFORE_AUDIO)));
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDLES_BEFORE_APP, (Object)((String)properties.get((Object)BUNDLES_BEFORE_APP)));
        this.beforeApp = this.readList((String)((String)properties.get((Object)BUNDLES_BEFORE_APP)));
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDLES_FULL_START, (Object)((String)properties.get((Object)BUNDLES_FULL_START)));
        this.fullStart = this.readList((String)((String)properties.get((Object)BUNDLES_FULL_START)));
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDELS_ADD_ON, (Object)((String)properties.get((Object)BUNDELS_ADD_ON)));
        this.addon = this.readList((String)((String)properties.get((Object)BUNDELS_ADD_ON)));
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDLES_SWDL_LASTMODE, (Object)((String)properties.get((Object)BUNDLES_SWDL_LASTMODE)));
        this.swdlLastmode = Integer.parseInt((String)((String)properties.get((Object)BUNDLES_SWDL_LASTMODE)));
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDLES_SWDL_START, (Object)((String)properties.get((Object)BUNDLES_SWDL_START)));
        this.swdl = this.readList((String)((String)properties.get((Object)BUNDLES_SWDL_START)));
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDLES_SWDL_ADDON, (Object)((String)properties.get((Object)BUNDLES_SWDL_ADDON)));
        this.swdlAddon = this.readList((String)((String)properties.get((Object)BUNDLES_SWDL_ADDON)));
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDLES_SWDLUSER_LASTMODE, (Object)((String)properties.get((Object)BUNDLES_SWDLUSER_LASTMODE)));
        this.swdlUserLastmode = Integer.parseInt((String)((String)properties.get((Object)BUNDLES_SWDLUSER_LASTMODE)));
        this.logStartup.log((int)100000000, (int)2031655, (Object)BUNDLES_SWDLUSER_START, (Object)((String)properties.get((Object)BUNDLES_SWDLUSER_START)));
        this.swdlUser = this.readList((String)((String)properties.get((Object)BUNDLES_SWDLUSER_START)));
        this.setStartLevelList(this.beforeAudio, (int)5);
        this.setStartLevelList(this.beforeApp, (int)5);
        this.setStartLevelList(this.fullStart, (int)5);
        this.setStartLevelList(this.addon, (int)5);
        this.logbench.log((int)1000000, (int)2031656, (long)System.currentTimeMillis());
        this.logStartup.log((int)1000000, (int)2031657);
    }

    void sleep(long l) {
        try {
            Thread.sleep((long)l);
        }
        catch (InterruptedException interruptedException) {
            Thread.interrupted();
        }
    }

    void logBundleState(Bundle bundle) {
        this.logStartup.log((int)10000000, (int)2031658, (long)bundle.getBundleId(), (long)((long)bundle.getState()));
    }

    void logBundleWarning(Bundle bundle, String string) {
        this.logStartup.log((int)100000, (int)2031659, (Object)string, (long)bundle.getBundleId(), (long)((long)bundle.getState()));
    }

    void startBundle(Bundle bundle) throws BundleException {
        int n;
        if (bundle == null) {
            return;
        }
        if (bundle.getState() < 4) {
            throw new BundleException((String)("Bundle " + bundle.getBundleId() + " is not (yet) resolved!"));
        }
        if (bundle.getState() == 8) {
            this.logStartup.log((int)100000, (int)2031660, (long)bundle.getBundleId());
            for (n = 0; n < 200 && bundle.getState() == 8; ++n) {
                this.sleep((long)50L);
            }
        }
        this.logBundleState((Bundle)bundle);
        if (bundle.getState() != 32) {
            this.logStartup.log((int)10000000, (int)2031661, (long)bundle.getBundleId());
            this.setStartLevel((Bundle)bundle, (int)3);
            bundle.start();
            if (bundle.getState() != 32) {
                this.logBundleWarning((Bundle)bundle, (String)"Bundle start is no synchronouos!");
                for (n = 0; n < 40 && bundle.getState() < 8; ++n) {
                    this.sleep((long)50L);
                }
                this.logBundleState((Bundle)bundle);
                for (n = 0; n < 200 && bundle.getState() == 8; ++n) {
                    this.sleep((long)50L);
                }
                if (bundle.getState() != 32) {
                    this.logBundleWarning((Bundle)bundle, (String)(bundle.getState() == 8 ? "Bundle start timed out!" : "Bundle start did not succeed!"));
                }
            }
        }
        this.logBundleState((Bundle)bundle);
    }

    public void registerPhasedStartupHandler(PhasedStartup phasedStartup) {
        this.handlerMap.put((Object)phasedStartup.getName(), (Object)phasedStartup);
    }

    public void unregisterPhasedStartupHandler(PhasedStartup phasedStartup) {
        this.handlerMap.remove((Object)phasedStartup.getName());
    }

    private PhasedStartup getPhasedStartupHandler(String string) {
        PhasedStartup phasedStartup = (PhasedStartup)this.handlerMap.get((Object)string);
        return phasedStartup != null ? phasedStartup : this.nullHdlr;
    }

    public String listPhasedStartupHdlrs() {
        StringBuffer stringBuffer = new StringBuffer();
        String string = "";
        Iterator iterator = this.handlerMap.keySet().iterator();
        while (iterator.hasNext()) {
            stringBuffer.append((String)string).append((String)((String)iterator.next()));
            string = ", ";
        }
        return stringBuffer.toString();
    }

    boolean isValidLastmode(int n) {
        return n == 1 || n == 2 || n == 3 || n == 4 || n == 5 || n == 6 || n == 7 || n >= 128;
    }

    private boolean isValidLastmode(KeyEvent keyEvent) {
        return this.isValidLastmode((int)keyEvent.getKeyCode());
    }

    boolean isValidAudioLastmode(int n) {
        return n == 1 || n == 2;
    }

    public void postEvent(final ATIPEvent atipEvent) {
        this.logStartupEvent.log(10000000, 2031662, atipEvent);
        if (atipEvent instanceof KeyEvent && this.isValidLastmode((KeyEvent)atipEvent)) {
            final KeyEvent pressedEvent = (KeyEvent)atipEvent;
            if (this.getState() < 30) {
                this.logStartupEvent.log(1000000, 2031663, pressedEvent);
                try {
                    if (pressedEvent.getID() == 10402) {
                        if (this.pressedEvent != null) {
                            this.enqueueLastmodeChange(this.pressedEvent, pressedEvent);
                        }
                        else {
                            this.enqueueLastmodeChange(new KeyEvent(pressedEvent.getReceiver(), 10401, pressedEvent.getKeyCode()), pressedEvent);
                        }
                        this.pressedEvent = null;
                    }
                    else {
                        this.pressedEvent = pressedEvent;
                    }
                }
                catch (final BundleException ex) {
                    this.logStartupEvent.log(10000, 2031664, pressedEvent, ex);
                }
            }
            else {
                this.getStartupUtils().forwardEvent(atipEvent);
            }
        }
        else if (this.isSMRunning()) {
            this.getStartupUtils().forwardEvent(atipEvent);
        }
        else if (atipEvent instanceof KeyEvent && ((KeyEvent)atipEvent).getKeyCode() == 16) {
            this.getStartupUtils().forwardEvent(atipEvent);
        }
        else {
            this.logStartupEvent.log(100000, 2031665, atipEvent);
        }
    }

    private void enqueue(ArrayList arrayList, Runnable runnable) {
        arrayList.add((Object)runnable);
        this.notify();
    }

    private synchronized Runnable dequeue(ArrayList arrayList) {
        while (arrayList.isEmpty()) {
            try {
                this.wait((long)10000L);
            }
            catch (InterruptedException interruptedException) {
                Thread.interrupted();
            }
        }
        return (Runnable)arrayList.remove((int)0);
    }

    protected void enqueueLastmodeAudio() throws BundleException {
        this.lowPrio.clear();
        this.enqueue((ArrayList)this.lowPrio, (Runnable)this.new ChangeTargetDomain((int)this.lastmodeAudio));
        this.enqueue((ArrayList)this.lowPrio, (Runnable)this.new StartDomain((int)this.lastmodeAudio, (int)2));
        this.getAppInfo((int)this.lastmodeAudio).startAudio((ArrayList)this.lowPrio);
        this.enqueue((ArrayList)this.lowPrio, (Runnable)this.new LastmodeAudioReached((int)this.lastmodeAudio));
    }

    private synchronized void enqueueLastmodeApp() throws BundleException {
        this.lowPrio.clear();
        this.getAppInfo((int)this.lastmodeApp).startLastmode((ArrayList)this.lowPrio, (boolean)false);
        this.enqueue((ArrayList)this.lowPrio, (Runnable)this.new LastmodeAppReached((int)this.lastmodeApp));
    }

    private synchronized void initQueuesForFullStart() throws BundleException {
        int n;
        this.lowPrio.clear();
        this.highPrio.clear();
        if (this.getStartupUtils().isApplicationEnabled((String)this.getAppInfo((int)this.lastmodeApp).getAppName())) {
            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new ChangeTargetDomain((int)this.lastmodeApp));
            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new StartDomain((int)this.lastmodeApp, (int)4));
            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new StartBundle((Bundle)this.getAppInfo((int)this.lastmodeApp).getApp(), (boolean)true));
            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new WaitForDomain((int)this.lastmodeApp, (int)4));
        } else {
            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new ChangeTargetDomain((int)this.lastmodeAudio));
            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new StartDomain((int)this.lastmodeAudio, (int)4));
            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new StartBundle((Bundle)this.getAppInfo((int)this.lastmodeAudio).getApp(), (boolean)true));
            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new WaitForDomain((int)this.lastmodeAudio, (int)4));
        }
        this.enqueueList((ArrayList)this.highPrio, this.fullStart, (boolean)true);
        this.getAppInfo((int)this.lastmodeAudio).startFull((ArrayList)this.lowPrio);
        for (n = 0; n < this.lastmodeOrder.length; ++n) {
            this.apps[this.lastmodeOrder[n] - 1].startFull((ArrayList)this.lowPrio);
        }
        for (n = 0; n < this.apps.length; ++n) {
            this.apps[n].startallskins((ArrayList)this.lowPrio);
        }
        this.enqueueList((ArrayList)this.lowPrio, this.addon, (boolean)true);
    }

    private synchronized void initQueuesForAudio() throws BundleException {
        this.highPrio.clear();
        this.enqueueList((ArrayList)this.highPrio, this.beforeAudio, (boolean)false);
    }

    private synchronized void initQueuesForLastmode() throws BundleException {
        this.highPrio.clear();
        this.enqueueList((ArrayList)this.highPrio, this.beforeApp, (boolean)true);
        this.enqueueLastmodeApp();
    }

    private synchronized void initQueuesForSWDL() throws BundleException {
        this.lowPrio.clear();
        this.highPrio.clear();
        this.enqueueList((ArrayList)this.highPrio, this.swdl, (boolean)true);
        this.enqueue((ArrayList)this.highPrio, (Runnable)this.new LastmodeSWDLReached());
        this.enqueueList((ArrayList)this.highPrio, this.swdlAddon, (boolean)true);
    }

    private synchronized void initQueuesForUserSWDL() throws BundleException {
        this.lowPrio.clear();
        this.highPrio.clear();
        this.enqueueList((ArrayList)this.highPrio, this.swdlUser, (boolean)true);
        this.enqueue((ArrayList)this.highPrio, (Runnable)this.new LastmodeUserSWDLReached());
        this.swdlLastmode = this.swdlUserLastmode;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private synchronized void enqueueLastmodeChange(ATIPEvent aTIPEvent, KeyEvent keyEvent) throws BundleException {
        synchronized (this.getDomainHandler().getDomainSyncer()) {
            if (this.isDownloadActive()) {
                this.logStartup.log((int)1000000, (int)2031666);
            } else {
                int n = keyEvent.getKeyCode();
                if (!this.isLastmodeAudioReached()) {
                    if (this.isValidAudioLastmode((int)n) && n != this.lastmodeAudio) {
                        this.logStartup.log((int)1000000, (int)2031667, (long)((long)n), (long)((long)this.lastmodeAudio));
                        this.setLastmodeAudio((int)n, (boolean)false);
                        this.getDomainHandler().setNextToStart((int)DomainHandler.getDomainForApp((int)n));
                        this.enqueueLastmodeAudio();
                    }
                    if (this.lastmodeApp != n) {
                        this.setLastmode((int)n, (boolean)true);
                    }
                } else if (!this.isLastmodeAppReached()) {
                    if (n != this.lastmodeApp) {
                        this.logStartup.log((int)1000000, (int)2031668, (long)((long)n), (long)((long)this.lastmodeApp));
                        this.setLastmode((int)n, (boolean)true);
                        this.getDomainHandler().setNextToStart((int)DomainHandler.getDomainForApp((int)n));
                        this.enqueueLastmodeApp();
                        if (this.isSMRunning()) {
                            this.logStartup.log((int)1000000, (String)"$LOG-MSG$ StartupManager: state machine already running! Load FwAppMgr ", (long)((long)n), (long)((long)this.lastmodeApp));
                            this.pending = keyEvent;
                            this.highPrio.clear();
                            this.enqueueList((ArrayList)this.highPrio, this.fullStart, (boolean)true);
                            this.enqueue((ArrayList)this.highPrio, (Runnable)this.new SendEvent((ATIPEvent)aTIPEvent, (ATIPEvent)keyEvent));
                        }
                        this.logStartup.log((int)1000000, (int)2031669);
                    }
                } else {
                    this.logStartup.log((int)1000000, (int)2031670, (long)((long)n), (long)((long)this.lastmodeApp));
                    this.pending = keyEvent;
                    this.highPrio.clear();
                    this.enqueueList((ArrayList)this.highPrio, this.fullStart, (boolean)true);
                    this.enqueue((ArrayList)this.highPrio, (Runnable)this.new SendEvent((ATIPEvent)aTIPEvent, (ATIPEvent)keyEvent));
                    this.getAppInfo((int)keyEvent.getKeyCode()).startFull((ArrayList)this.highPrio);
                    this.getDomainHandler().setNextToStart((int)DomainHandler.getDomainForApp((int)n));
                }
            }
        }
    }

    public void displayedScreen(int n) {
        if (this.logStartup != null) {
            this.logStartup.log((int)10000000, (int)2031671, (long)((long)n));
        }
        if (this.getState() < 25) {
            this.triggerFirstScreenDisplayed();
        }
    }

    private synchronized boolean activateLastmodeAudio(int n) {
        this.logStartup.log((int)100000, (int)2031672, (long)((long)n));
        if (this.isLastmodeAudioReached()) {
            this.logStartup.log((int)100000, (int)2031673);
            return false;
        }
        if (!this.lowPrio.isEmpty()) {
            this.logStartup.log((int)100000, (int)2031674);
            return false;
        }
        this.setLastmodeAudio((int)n, (boolean)false);
        String string = this.getAppInfo((int)n).getAppName();
        this.logbench.log((int)1000000, (int)2031675, (Object)string, (long)System.currentTimeMillis());
        this.logStartup.log((int)10000000, (int)2031676, (Object)"AppTone");
        this.getPhasedStartupHandler((String)"AppTone").startAudio();
        this.logStartup.log((int)10000000, (int)2031676, (Object)string);
        this.getPhasedStartupHandler((String)string).startAudio();
        this.logbench.log((int)1000000, (int)2031677, (Object)string, (long)System.currentTimeMillis());
        try {
            this.initQueuesForLastmode();
        }
        catch (BundleException bundleException) {
            this.logStartup.log((int)10000, (int)2031678, (Throwable)bundleException);
        }
        this.logStartup.log((int)1000000, (int)2031679);
        this.setState((int)10);
        return true;
    }

    private synchronized boolean activateLastmodeApp(int n) {
        this.logStartup.log((int)100000, (int)2031680, (long)((long)n));
        if (this.isLastmodeAppReached()) {
            this.logStartup.log((int)100000, (int)2031681);
            return false;
        }
        if (!this.lowPrio.isEmpty()) {
            this.logStartup.log((int)100000, (int)2031682);
            return false;
        }
        this.setLastmode((int)n, (boolean)false);
        String string = this.getAppInfo((int)n).getAppName();
        this.logbench.log((int)1000000, (int)2031683, (Object)string, (long)System.currentTimeMillis());
        this.logStartup.log((int)10000000, (int)2031684, (Object)string);
        this.getPhasedStartupHandler((String)string).startLastmode();
        this.logbench.log((int)1000000, (int)2031685, (Object)string, (long)System.currentTimeMillis());
        try {
            if (!this.isDownloadActive()) {
                this.initQueuesForFullStart();
            }
        }
        catch (BundleException bundleException) {
            this.logStartup.log((int)10000, (int)2031687, (Throwable)bundleException);
        }
        this.logStartup.log((int)1000000, (int)2031688);
        if (!this.getStartupUtils().waitForAppSM((int)n)) {
            this.logStartup.log((int)10000, (int)2031689);
        }
        this.logStartup.log((int)1000000, (int)2031690);
        this.setState((int)20);
        return true;
    }

    public synchronized void start() {
        if (!this.active) {
            this.active = true;
            this.hmiWatchDog = this.getStartupUtils().createHMIStartWatchDog();
            this.regStartup = this.bc.registerService((String)de.audi.atip.base.StartupManager.class.getName(), (Object)this, null);
            ATIPThreadPool.getDefault().execute((Runnable)this);
        }
    }

    public synchronized void stop() {
        if (this.active) {
            this.active = false;
            this.notifyAll();
            try {
                this.logStartup.log((int)10000000, (int)2031691);
                this.wait((long)5000L);
                this.logStartup.log((int)10000000, (int)2031692);
            }
            catch (InterruptedException interruptedException) {
                Thread.interrupted();
                this.logStartup.log((int)100000, (int)2031693);
            }
        }
        if (this.regStartup != null) {
            this.regStartup.unregister();
            this.regStartup = null;
        }
        this.getStartupUtils().cleanup();
        instance = null;
    }

    private void processQueue(ArrayList arrayList) {
        while (!arrayList.isEmpty()) {
            Runnable runnable = this.dequeue((ArrayList)arrayList);
            runnable.run();
        }
    }

    private void processQueues(final ArrayList list, final ArrayList list2) {
        while (!list.isEmpty() || !list2.isEmpty()) {
            if (!list.isEmpty()) {
                final boolean b = this.pending != null;
                if (b) {
                    Thread.currentThread().setPriority(this.getThreadPriority("StartupManager.Lastmode.Prio", 10));
                }
                this.processQueue(list);
                if (b) {
                    Thread.currentThread().setPriority(this.getThreadPriority("StartupManager.Background.Prio", 5));
                }
            }
            else {
                final Runnable runnable = this.dequeue(list2);
                runnable.run();
            }
        }
    }

    private int getThreadPriority(String string, int n) {
        try {
            return Integer.parseInt((String)System.getProperty((String)string));
        }
        catch (Exception exception) {
            return n;
        }
    }

    public void run() {
        try {
            this.logbench.log((int)1000000, (int)2031694, (long)System.currentTimeMillis());
            this.setState((int)0);
            Thread.currentThread().setName((String)(Thread.currentThread().getName() + this.toString()));
            this.logbench.log((int)1000000, (int)2031695, (long)System.currentTimeMillis());
            Thread.currentThread().setPriority((int)this.getThreadPriority((String)LASTMODE_PRIO, (int)10));
            this.logStartup.log((int)1000000, (int)2031696);
            this.getStartupUtils().registerAsKbdHandler((EventSink)this);
            this.setState((int)5);
            this.logStartup.log((int)1000000, (int)2031697);
            this.getStartLevelService().setStartLevel((int)3);
            if (this.isSwdlActive()) {
                this.logStartup.log((int)100000, (int)2031698);
                this.getStartupUtils().setSwdlActive();
                this.initQueuesForSWDL();
                this.processQueues((ArrayList)this.highPrio, (ArrayList)this.lowPrio);
                this.setState((int)30);
                this.logStartup.log((int)1000000, (int)2031699);
            } else if (this.isUserDownloadActive()) {
                this.logStartup.log((int)100000, (int)2031698);
                this.getStartupUtils().setSwdlActive();
                this.initQueuesForUserSWDL();
                this.processQueues((ArrayList)this.highPrio, (ArrayList)this.lowPrio);
                this.setState((int)30);
                this.logStartup.log((int)1000000, (int)2031699);
            } else {
                this.logStartup.log((int)100000, (int)2031700);
                this.initQueuesForAudio();
                this.processQueues((ArrayList)this.highPrio, (ArrayList)this.lowPrio);
                this.getStartupUtils().initDiagnosis();
                this.setState((int)30);
                this.logStartup.log((int)1000000, (int)2031699);
            }
            while (this.active) {
                synchronized (this) {
                    try {
                        this.wait((long)10000L);
                    }
                    catch (InterruptedException interruptedException) {
                        Thread.interrupted();
                    }
                }
            }
        }
        catch (BundleException bundleException) {
            this.logStartup.log((int)1000, (int)2031701, (Throwable)bundleException);
            this.getStartupUtils().criticalStartupError((Exception)bundleException);
        }
        catch (Exception exception) {
            this.logStartup.log((int)1000, (int)2031702, (Throwable)exception);
            this.getStartupUtils().criticalStartupError((Exception)exception);
        }
        finally {
            this.logStartup.log((int)1000000, (int)2031703);
            this.logbench.log((int)1000000, (int)2031704, (long)System.currentTimeMillis());
            this.getStartupUtils().unregisterAsKbdHandler();
            synchronized (this) {
                this.active = false;
                this.notifyAll();
            }
        }
    }














}

