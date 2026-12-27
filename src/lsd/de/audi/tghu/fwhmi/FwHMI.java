// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.fwhmi;

import de.audi.atip.power.PowerEventListener;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.keypanel.DSIKeyPanelListener;
import java.io.PrintStream;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.hmi.view.PopinListener;
import de.audi.atip.hmi.view.PopinScreen;
import de.audi.tghu.hmi.view.ScreenWidgetPopin;
import de.audi.atip.hmi.view.IDisplayManager;
import java.io.InputStream;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.SDSEvent;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.StateMachineEvent;
import java.util.Enumeration;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.error.ErrorManager;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.event.ATIPEventListener;
import java.util.Dictionary;
import org.osgi.framework.BundleContext;
import de.audi.atip.hmi.HMITerminal;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.view.HMIView;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import de.audi.atip.hmi.view.IAnimationController;
import de.audi.atip.hmi.view.AnimationListener;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.hmi.model.AbstractModelBank;
import de.audi.atip.base.Framework;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder;
import de.audi.atip.hmi.view.IAnimation;
import java.util.ArrayList;
import java.util.List;
import java.util.Hashtable;
import de.audi.atip.hmi.HMIBundle;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.ILegalDisclaimer;
import de.audi.atip.hmi.IRootWindow;
import de.audi.atip.log.LogChannel;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.framework.ServiceRegistration;
import de.audi.atip.hmi.HMIServicePopin;
import de.audi.atip.hmi.HMIServiceSM;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.tghu.fwhmi.ApplicationManagerGUI;
import de.audi.tghu.fwhmi.AudioAmplifierGUI;
import de.audi.tghu.fwhmi.DisplayManager;
import de.audi.tghu.fwhmi.EventFactory;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.tghu.fwhmi.HMIDiagGateway;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.fwhmi.IRootWindowImpl;
import de.audi.tghu.fwhmi.KbdHandlerDSI;
import de.audi.tghu.fwhmi.LegalDisclaimer;
import de.audi.tghu.fwhmi.LogManager;
import de.audi.tghu.fwhmi.SDSManagerGUI;
import de.audi.tghu.fwhmi.SharedHardkeysGUI;
import de.audi.tghu.fwhmi.TghuEventQueue2;
import de.audi.tghu.fwhmi.VirtualButtonMultiModelImpl;
import de.audi.tghu.fwhmi.VirtualGUI;

public class FwHMI extends AbstractFrameworkActivator implements HMIService, I18NTarget, HMIServiceSM, HMIServicePopin
{
    private static final boolean DEBUG = false;
    private static final boolean DEBUG_CONNECT = true;
    private static final boolean TEST_VERSION = false;
    private static final boolean LOAD_FROM_FILE;
    private static final boolean FADE_IN = true;
    private static final boolean FADE_OUT = false;
    private static final boolean NOTIFY = true;
    private static final boolean DONT_NOTIFY = false;
    private static FwHMI instance;
    private ServiceRegistration registration;
    private ServiceRegistration sRegSwDiagProxy;
    private ServiceRegistration serviceRegistrationPwr;
    private ServiceTracker hmiBundleTracker;
    private ServiceTracker hmiApplicationTracker;
    String currentSkin;
    int currentLanguage;
    protected static LogChannel logHMIServiceHMI;
    protected static LogChannel logHMIServiceMain;
    protected static LogChannel logATIPEvent;
    protected static LogChannel logBenchmark;
    protected static LogChannel logDisclaimer;
    private IRootWindow[] rootWindows;
    private boolean rootWindowsSetOnRegistry;
    private EventFactory eventFactory;
    EventQueue eventQueue;
    private KbdHandlerDSI kbdHandlerDSI;
    private DisplayManager displayManager;
    private ILegalDisclaimer legalDisclaimer;
    private HMIApplication[] hmiApps;
    private HMIBundle[] hmiBundles;
    private Hashtable allHmiBundles;
    private ScreenData[] currentScreens;
    private ScreenData[] currentConnectedScreens;
    private ScreenData[] nextScreens;
    private ArrayList[] popups;
    private boolean[] ignorePopups;
    private static MyAnimationListener[] animationListeners;
    private IAnimation[] screenChangeAnimations;
    private static final int[] modelledScreenAnimationTypesNone;
    private static final int[] modelledScreenAnimationTypesFishCanMove;
    int[] screenChangeAnimationTypes;
    private static final int SCREENCHANGE_STATE_INIT = 0;
    private static final int SCREENCHANGE_STATE_FADEOUT = 1;
    private static final int SCREENCHANGE_STATE_FADEIN = 2;
    private int[] screenChangeStates;
    private static final int FADE_SCREEN = 1;
    private static final int FADE_POPUP = 2;
    private int fadeOutType;
    private int fadeInType;
    private static final String AUDIOAMPLIFIER_NAME = "AudioAmplifier";
    private AudioAmplifierGUI audioAmplifierGUI;
    private HMIApplication audioAmplifierHMIApplication;
    private static final String APPLICATIONMANAGER_NAME = "ApplicationManager";
    private ApplicationManagerGUI applicationManagerGUI;
    private HMIApplication applicationManagerHMIApplication;
    private static final String SDSMANAGER_NAME = "SDSManager";
    private SDSManagerGUI sdsManagerGUI;
    private HMIApplication sdsManagerHMIApplication;
    private SharedHardkeysGUI sharedHardkeysGUI;
    private DSIInfotainmentRecorder infRecorder;
    private ServiceTracker infotainmentRecorderTracker;
    private HMIInfoProvider hmiInfoDumper;
    private static boolean skinSet;
    private static int tryIt;
    private static final int MAX_TERMINALS = 6;
    private Object unconnectedMonitor;
    private ArrayList[] unconnectedViews;
    private ArrayList[] unconnectedIDs;
    private static final int POPUPRUNNABLE_SHOWPOPUP = 1;
    private static final int POPUPRUNNABLE_REMOVEPOPUP = 2;
    private static final int POPUPRUNNABLE_SHOWPOPIN = 3;
    private static final int POPUPRUNNABLE_REMOVEPOPIN = 4;
    private static final int POPUPRUNNABLE_REPLACEPOPIN = 5;
    private static final int POPUPRUNNABLE_REMOVEALLPOPINS = 6;
    static FwHMI thisHMIServiceImpl;
    private String newSkin;
    static boolean lastModeAlreadyCalled;
    ArrayList popins;
    private static MyPopinListener[] popinListeners;
    
    private static class ScreenData
    {
        int id;
        boolean reinit;
        boolean animated;
        int[] states;
        boolean locked;
        Screen screen;
        int popupId;
        int popupPriority;
        boolean notify;
        
        public ScreenData() {
            this.notify = true;
        }
        
        public ScreenData(final int id, final boolean reinit, final boolean animated, final int[] states, final boolean locked) {
            this.id = id;
            this.reinit = reinit;
            this.animated = animated;
            this.states = states;
            this.locked = locked;
            this.notify = true;
        }
        
        public void set(final int id, final boolean reinit, final boolean animated, final int[] states, final boolean locked) {
            this.id = id;
            this.reinit = reinit;
            this.animated = animated;
            this.states = states;
            this.locked = locked;
        }
        
        public void set(final int id, final boolean reinit, final boolean animated, final int[] states, final boolean locked, final Screen screen) {
            this.id = id;
            this.reinit = reinit;
            this.animated = animated;
            this.states = states;
            this.locked = locked;
            this.screen = screen;
        }
        
        private String IntArrayToString(final int[] array) {
            if (array == null) {
                return "null";
            }
            if (array.length == 0) {
                return "[]";
            }
            final StringBuffer sb = new StringBuffer();
            String s = "[";
            for (int i = 0; i < array.length; ++i) {
                sb.append(s);
                sb.append(array[i]);
                s = ", ";
            }
            sb.append("]");
            return sb.toString();
        }
        
        public String toString() {
            if (this.id == 0) {
                return "--";
            }
            return "ScreenData( id:" + this.id + (this.reinit ? " reinit" : "") + (this.animated ? " animated" : "") + ((this.states != null) ? (" states: " + this.IntArrayToString(this.states)) : "") + (this.locked ? " locked" : "") + ((this.popupId != 0) ? (" popupId: " + this.popupId + " popupPriority: " + this.popupPriority + (this.notify ? " notify" : "")) : "") + " )";
        }
    }

    
    private class HMIInfoProvider implements DumpInfoProvider
    {
        public void dump(final PrintStream printStream, final String s) {
            for (int i = 0; i < 4; ++i) {
                printStream.println();
                printStream.print("Terminal: ");
                printStream.println(i);
                printStream.print("Current Screen: ");
                printStream.println(FwHMI.this.currentScreens[i].toString());
                printStream.print("Current Connected Screen: ");
                printStream.println(FwHMI.this.currentConnectedScreens[i].toString());
                printStream.print("Next Screen: ");
                printStream.println(FwHMI.this.nextScreens[i].toString());
                final List list = FwHMI.this.popups[i];
                for (int j = 0; j < list.size(); ++j) {
                    printStream.print("Popup: ");
                    printStream.println(((ScreenData)list.get(j)).toString());
                }
                if (FwHMI.this.ignorePopups[i]) {
                    printStream.println("ignore popus");
                }
                printStream.print("ScreenChangeState: ");
                printStream.println(FwHMI.this.screenChangeStates[i]);
            }
        }
        
        public String getName() {
            return "HMIState";
        }
    }

    
    private static class MyAnimationListener implements AnimationListener
    {
        FwHMI fwhmi;
        int terminal;
        
        public MyAnimationListener(final FwHMI fwhmi, final int terminal) {
            this.fwhmi = fwhmi;
            this.terminal = terminal;
        }
        
        public void animate(final int n, final float n2) {
        }
        
        public void animationFinished(final int n) {
            this.fwhmi.animationFinished(n, this.terminal);
        }
    }

    
    private class PopupRunnable implements Runnable
    {
        int type;
        FwHMI fwHMI;
        int terminal;
        int popupId;
        int popupId2;
        
        public PopupRunnable(final int type, final FwHMI fwHMI, final int n, final int terminal, final int popupId) {
            this.type = type;
            this.fwHMI = fwHMI;
            this.terminal = terminal;
            this.popupId = popupId;
        }
        
        public PopupRunnable(final int type, final FwHMI fwHMI, final int n, final int terminal, final int popupId, final int popupId2) {
            this.type = type;
            this.fwHMI = fwHMI;
            this.terminal = terminal;
            this.popupId = popupId;
            this.popupId2 = popupId2;
        }
        
        public PopupRunnable(final int type, final FwHMI fwHMI, final int terminal) {
            this.type = type;
            this.fwHMI = fwHMI;
            this.terminal = terminal;
        }
        
        public void run() {
            switch (this.type) {
                case 1: {
                    this.fwHMI.showPopupImpl(this.popupId, this.terminal);
                    break;
                }
                case 2: {
                    this.fwHMI.removePopupImpl(this.popupId, this.terminal);
                    break;
                }
                case 3: {
                    this.fwHMI.showPopinImpl(this.terminal, this.popupId);
                    break;
                }
                case 4: {
                    this.fwHMI.removePopinImpl(this.terminal, this.popupId);
                    break;
                }
                case 5: {
                    this.fwHMI.replacePopinImpl(this.terminal, this.popupId, this.popupId2);
                    break;
                }
                case 6: {
                    this.fwHMI.removeAllPopins(this.terminal);
                    break;
                }
                default: {
                    FwHMI.logHMIServiceMain.log(10000000, 2032172, this.popupId, this.type);
                    break;
                }
            }
        }
        
        public String toString() {
            return "PopupRunnable type: " + this.type + " terminal: " + this.terminal + " popupId: " + this.popupId + ((this.type == 5) ? (" popupId2: " + this.popupId2) : "");
        }
    }

    
    private static class MyPopinListener implements PopinListener
    {
        FwHMI fwhmi;
        int terminal;
        
        public MyPopinListener(final FwHMI fwhmi, final int terminal) {
            this.fwhmi = fwhmi;
            this.terminal = terminal;
        }
        
        public void showAnimationFinished(final int n) {
            this.fwhmi.popinShowAnimationFinished(this.terminal, n);
        }
        
        public void hideAnimationFinished(final int n) {
            this.fwhmi.popinHideAnimationFinished(this.terminal, n);
        }
    }

    
    public static synchronized FwHMI getInstance() throws Exception {
        if (instance == null) {
            instance = new FwHMI();
            instance.startLastMode(Framework.getBundleContext());
            AbstractModelBank.setHMIservice(instance);
        }
        return instance;
    }
    
    private FwHMI() {
        super("FwHMI");
        this.currentSkin = null;
        this.currentLanguage = 0;
        this.rootWindows = new IRootWindow[4];
        this.rootWindowsSetOnRegistry = false;
        this.currentScreens = new ScreenData[4];
        this.currentConnectedScreens = new ScreenData[4];
        this.nextScreens = new ScreenData[4];
        this.popups = new ArrayList[4];
        this.ignorePopups = new boolean[4];
        this.screenChangeAnimations = new IAnimation[4];
        this.screenChangeAnimationTypes = new int[] { 25, 25 };
        this.screenChangeStates = new int[4];
        this.infRecorder = null;
        this.hmiInfoDumper = null;
        this.unconnectedMonitor = new Object();
        this.unconnectedViews = new ArrayList[6];
        this.unconnectedIDs = new ArrayList[6];
        this.popins = new ArrayList();
        for (int i = 0; i < 4; ++i) {
            this.popups[i] = new ArrayList();
            this.currentScreens[i] = new ScreenData();
            this.currentConnectedScreens[i] = new ScreenData();
            this.nextScreens[i] = new ScreenData();
            FwHMI.animationListeners[i] = new MyAnimationListener(this, i);
            FwHMI.popinListeners[i] = new MyPopinListener(this, i);
        }
        this.currentLanguage = this.getSystemLanguageCode();
    }
    
    void ensureHMIAppsCapacity(final int n) {
        if (n <= 0) {
            return;
        }
        if (this.hmiApps == null) {
            this.hmiApps = new HMIApplication[n + 31 & 0xFFFFFFE0];
        }
        else if (this.hmiApps.length < n) {
            final HMIApplication[] hmiApps = new HMIApplication[n + 31 & 0xFFFFFFE0];
            System.arraycopy(this.hmiApps, 0, (Object)hmiApps, 0, this.hmiApps.length);
            this.hmiApps = hmiApps;
        }
    }
    
    private void registerHMIApp(final HMIApplication hmiApplication) {
        this.ensureHMIAppsCapacity(hmiApplication.getId() + 1);
        this.hmiApps[hmiApplication.getId()] = hmiApplication;
    }
    
    private void unregisterHMIApp(final HMIApplication hmiApplication) {
        this.ensureHMIAppsCapacity(hmiApplication.getId() + 1);
        this.hmiApps[hmiApplication.getId()] = null;
    }
    
    private HMIApplication getHMIApplication(final int n) {
        final int n2 = n / 10000;
        FwHMI.logHMIServiceMain.log(10000000, 2032087, n2, n);
        if (this.hmiApps == null) {
            return null;
        }
        if (n2 < 0 || this.hmiApps.length <= n2) {
            return null;
        }
        return this.hmiApps[n2];
    }
    
    private HMIBundle[] getHMIBundleList(final String s) {
        if (s != null) {
            return (HMIBundle[])(Object)this.allHmiBundles.get(s);
        }
        return null;
    }
    
    private void setHMIBundleList(final String s, final HMIBundle[] hmiBundles) {
        if (s != null) {
            this.allHmiBundles.put(s, hmiBundles);
            if (s.equals(this.currentSkin)) {
                this.hmiBundles = hmiBundles;
            }
        }
    }
    
    void ensureHMIBundlesCapacity(String string, int n) {
        if (n <= 0 && string != null) {
            return;
        }
        HMIBundle[] hMIBundleArray = this.getHMIBundleList(string);
        if (hMIBundleArray == null) {
            hMIBundleArray = new HMIBundle[n + 31 & 0xFFFFFFE0];
            this.setHMIBundleList(string, hMIBundleArray);
        } else if (hMIBundleArray.length < n) {
            HMIBundle[] hMIBundleArray2 = new HMIBundle[n + 31 & 0xFFFFFFE0];
            System.arraycopy((Object)hMIBundleArray, 0, (Object)hMIBundleArray2, 0, hMIBundleArray.length);
            hMIBundleArray = hMIBundleArray2;
            this.setHMIBundleList(string, hMIBundleArray);
        }
    }
    
    private void registerHMIBundle(final String s, final HMIBundle hmiBundle) {
        this.ensureHMIBundlesCapacity(s, hmiBundle.getId() + 1);
        this.getHMIBundleList(s)[hmiBundle.getId()] = hmiBundle;
        FwHMI.logHMIServiceMain.log(10000000, 2032088, hmiBundle, s, hmiBundle.getId());
    }
    
    private void unregisterHMIBundle(final String s, final HMIBundle hmiBundle) {
        this.ensureHMIBundlesCapacity(s, hmiBundle.getId() + 1);
        this.getHMIBundleList(s)[hmiBundle.getId()] = null;
        FwHMI.logHMIServiceMain.log(10000000, 2032089, hmiBundle, s, hmiBundle.getId());
    }
    
    private HMIBundle getHMIBundle(final int n) {
        final int n2 = n / 10000;
        FwHMI.logHMIServiceMain.log(10000000, 2032090, n2, n);
        if (this.hmiBundles == null) {
            this.hmiBundles = this.getHMIBundleList(this.currentSkin);
        }
        if (this.hmiBundles == null) {
            FwHMI.logHMIServiceMain.log(10000000, 2032091);
            return null;
        }
        if (n2 < 0 || n2 >= this.hmiBundles.length) {
            return null;
        }
        final HMIBundle hmiBundle = this.hmiBundles[n2];
        FwHMI.logHMIServiceMain.log(10000000, 2032092, hmiBundle);
        return hmiBundle;
    }
    
    private void registerRootWindows() {
        if (HMITerminalRegistry.getTerminal(0) != null) {
            HMITerminalRegistry.getTerminal(0).setRootWindow(this.rootWindows[0]);
        }
        if (HMITerminalRegistry.getTerminal(1) != null) {
            HMITerminalRegistry.getTerminal(1).setRootWindow(this.rootWindows[1]);
        }
        this.rootWindowsSetOnRegistry = true;
    }
    
    public void showScreen(final int n, final int n2, final boolean b, final boolean b2, final int[] array) {
        if (!this.rootWindowsSetOnRegistry) {
            this.registerRootWindows();
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032093, n);
        FwHMI.logHMIServiceHMI.log(10000000, 2032094, n2);
        FwHMI.logHMIServiceHMI.log(10000000, 2032095, b);
        FwHMI.logHMIServiceHMI.log(10000000, 2032096, b2);
        this.doShowScreen(n, n2, b, b2, array);
    }
    
    public void showScreen(final int n, final int n2, final boolean b, final boolean b2, final int[] array, final boolean b3) {
        if (!this.rootWindowsSetOnRegistry) {
            this.registerRootWindows();
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032093, n);
        FwHMI.logHMIServiceHMI.log(10000000, 2032094, n2);
        FwHMI.logHMIServiceHMI.log(10000000, 2032095, b);
        FwHMI.logHMIServiceHMI.log(10000000, 2032096, b2);
        FwHMI.logHMIServiceHMI.log(10000000, 2032097, b3);
        this.doShowScreen(n, n2, b, b2, array, b3);
    }
    
    void animationFinished(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032098, n);
        switch (this.screenChangeStates[n2]) {
            case 0: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032099);
                break;
            }
            case 1: {
                FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.animationFinished(): SCREENCHANGE_STATE_FADEOUT");
                this.ckeckSkinChange();
                FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.animationFinished(): blockHardkeys");
                ((TghuEventQueue2)this.eventQueue).blockHardkeys();
                if (this.fadeOutType == 2) {
                    final Screen screen = this.currentConnectedScreens[n2].screen;
                    this.hideCurrentPopup(n2);
                    if (this.popupAvailable(0)) {
                        this.fadeInType = 2;
                    }
                    else {
                        this.fadeInType = 1;
                    }
                    final IAnimationController iAnimationController1 = HMITerminalRegistry.getTerminal(n2).getIAnimationController();
                    final int[] screenChangeTypes = iAnimationController1.getScreenChangeTypes(this.screenChangeAnimationTypes, screen, this.currentConnectedScreens[n2].screen, this.screenChangeAnimationTypes[0]);
                    if (this.screenChangeAnimationTypes[0] != screenChangeTypes[0] || this.screenChangeAnimationTypes[1] != screenChangeTypes[1]) {
                        FwHMI.logHMIServiceHMI.log(10000000, 2032100, this.screenChangeAnimationTypes[0], screenChangeTypes[0]);
                        FwHMI.logHMIServiceHMI.log(10000000, 2032100, this.screenChangeAnimationTypes[1], screenChangeTypes[1]);
                    }
                    this.screenChangeAnimationTypes[0] = screenChangeTypes[0];
                    this.screenChangeAnimationTypes[1] = screenChangeTypes[1];
                }
                else if (this.popupAvailable(n2)) {
                    final Screen popupScreen340 = ((ScreenData)this.popups[n2].get(0)).screen;
                    final IAnimationController iAnimationController2 = HMITerminalRegistry.getTerminal(n2).getIAnimationController();
                    final int[] screenChangeTypes2 = iAnimationController2.getScreenChangeTypes(this.screenChangeAnimationTypes, this.currentConnectedScreens[n2].screen, popupScreen340, this.screenChangeAnimationTypes[0]);
                    if (this.screenChangeAnimationTypes[0] != screenChangeTypes2[0] || this.screenChangeAnimationTypes[1] != screenChangeTypes2[1]) {
                        FwHMI.logHMIServiceHMI.log(10000000, "#####  HMIServiceImpl.animationFinished(FADE_OUT_SCREEN-->Popup): changing fadeout animation from %1 to %2", this.screenChangeAnimationTypes[0], screenChangeTypes2[0]);
                        FwHMI.logHMIServiceHMI.log(10000000, "#####  HMIServiceImpl.animationFinished(FADE_OUT_SCREEN-->Popup): changing fadein animation from %1 to %2", this.screenChangeAnimationTypes[1], screenChangeTypes2[1]);
                        this.screenChangeAnimationTypes[0] = screenChangeTypes2[0];
                        this.screenChangeAnimationTypes[1] = screenChangeTypes2[1];
                    }
                    this.changeToPopup(n2);
                    this.fadeInType = 2;
                }
                else {
                    if (this.nextScreens[n2].id != 0) {
                        if (this.currentConnectedScreens[n2].id == this.nextScreens[n2].id) {
                            final IAnimationController iAnimationController3 = HMITerminalRegistry.getTerminal(0).getIAnimationController();
                            final int[] screenChangeTypes3 = iAnimationController3.getScreenChangeTypes(this.screenChangeAnimationTypes, this.currentConnectedScreens[n2].screen, this.currentConnectedScreens[n2].screen, this.screenChangeAnimationTypes[0]);
                            this.screenChangeAnimationTypes[0] = screenChangeTypes3[0];
                            this.screenChangeAnimationTypes[1] = screenChangeTypes3[1];
                        }
                        this.changeToScreen(n2, this.nextScreens[n2].id, this.nextScreens[n2].reinit, true, this.nextScreens[n2].states, this.nextScreens[n2].locked);
                        this.nextScreens[n2].id = 0;
                    }
                    else {
                        if (this.currentConnectedScreens[n2].id == this.currentScreens[n2].id) {
                            final IAnimationController iAnimationController4 = HMITerminalRegistry.getTerminal(0).getIAnimationController();
                            final int[] screenChangeTypes4 = iAnimationController4.getScreenChangeTypes(this.screenChangeAnimationTypes, this.currentConnectedScreens[n2].screen, this.currentScreens[n2].screen, this.screenChangeAnimationTypes[0]);
                            this.screenChangeAnimationTypes[0] = screenChangeTypes4[0];
                            this.screenChangeAnimationTypes[1] = screenChangeTypes4[1];
                        }
                        this.changeToScreen(n2, this.currentScreens[n2].id, true, true, this.currentScreens[n2].states, this.currentScreens[n2].locked);
                    }
                    this.fadeInType = 1;
                }
                this.screenChangeStates[n2] = 2;
                this.screenChangeAnimations[n2].startScreenChangeAnimation(this.screenChangeAnimationTypes[1], true);
                break;
            }
            case 2: {
                FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.animationFinished(): SCREENCHANGE_STATE_FADEIN");
                final Screen screen2 = this.currentConnectedScreens[n2].screen;
                final int id = this.currentConnectedScreens[n2].id;
                final HMIApplication hmiApplication = this.getHMIApplication(id);
                if (this.fadeInType == 2) {
                    if (hmiApplication != null) {
                        FwHMI.logHMIServiceHMI.log(10000000, 2032101, this.currentConnectedScreens[n2].popupId);
                        if (this.currentConnectedScreens[n2].notify) {
                            hmiApplication.popupVisible(this.currentConnectedScreens[n2].popupId);
                        }
                        else {
                            FwHMI.logHMIServiceHMI.log(10000000, 2032102, id);
                        }
                    }
                }
                else if (this.fadeOutType == 2 && hmiApplication != null) {
                    hmiApplication.screenVisible(id);
                }
                if (!this.popupAvailable(0)) {
                    if (this.fadeInType == 1) {
                        if (this.nextScreens[n2].id != 0) {
                            if (this.nextScreens[n2].id == this.currentConnectedScreens[n2].id) {
                                this.nextScreens[n2].id = 0;
                                this.screenChangeStates[n2] = 0;
                                HMITerminalRegistry.getTerminal(0).getIAnimationController().releaseAnimation(this.screenChangeAnimations[n2]);
                                FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.animationFinished(): next == current --> unblock keys");
                                ((TghuEventQueue2)this.eventQueue).unBlockHardkeys();
                                ((TghuEventQueue2)this.eventQueue).unBlockScreenChangeDisturbingKeys();
                            }
                            else {
                                this.fadeOutType = 1;
                                this.screenChangeStates[n2] = 1;
                                final Screen nextScreen415 = this.getScreen(this.nextScreens[n2].id);
                                final IAnimationController iAnimationController5 = HMITerminalRegistry.getTerminal(0).getIAnimationController();
                                final int[] array5 = new int[] { 20, 20 };
                                final int[] screenChangeTypes5 = iAnimationController5.getScreenChangeTypes(array5, screen2, nextScreen415, 25);
                                this.screenChangeAnimationTypes[0] = screenChangeTypes5[0];
                                this.screenChangeAnimationTypes[1] = screenChangeTypes5[1];
                                this.screenChangeAnimations[n2].startScreenChangeAnimation(screenChangeTypes5[0], false);
                            }
                        }
                        else {
                            this.screenChangeStates[n2] = 0;
                            HMITerminalRegistry.getTerminal(0).getIAnimationController().releaseAnimation(this.screenChangeAnimations[n2]);
                            FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.animationFinished(): unblock keys");
                            ((TghuEventQueue2)this.eventQueue).unBlockHardkeys();
                            ((TghuEventQueue2)this.eventQueue).unBlockScreenChangeDisturbingKeys();
                        }
                    }
                    else {
                        this.fadeOutType = 2;
                        this.screenChangeStates[n2] = 1;
                        if (this.nextScreens[n2].id != 0) {
                            final Screen nextScreen425 = this.getScreen(this.nextScreens[n2].id);
                            final IAnimationController iAnimationController6 = HMITerminalRegistry.getTerminal(0).getIAnimationController();
                            final int[] array6 = new int[] { 20, 20 };
                            final int[] screenChangeTypes6 = iAnimationController6.getScreenChangeTypes(array6, screen2, nextScreen425, 25);
                            this.screenChangeAnimationTypes[0] = screenChangeTypes6[0];
                            this.screenChangeAnimationTypes[1] = screenChangeTypes6[1];
                            this.screenChangeAnimations[n2].startScreenChangeAnimation(screenChangeTypes6[0], false);
                        }
                        else {
                            final Screen currentScreen2 = this.currentScreens[n2].screen;
                            final IAnimationController iAnimationController7 = HMITerminalRegistry.getTerminal(0).getIAnimationController();
                            final int[] array7 = new int[] { 20, 20 };
                            final int[] screenChangeTypes7 = iAnimationController7.getScreenChangeTypes(array7, screen2, currentScreen2, 25);
                            this.screenChangeAnimationTypes[0] = screenChangeTypes7[0];
                            this.screenChangeAnimationTypes[1] = screenChangeTypes7[1];
                            this.screenChangeAnimations[n2].startScreenChangeAnimation(screenChangeTypes7[0], false);
                        }
                    }
                }
                else if (this.currentConnectedScreens[n2].screen == ((ScreenData)this.popups[n2].get(0)).screen) {
                    this.screenChangeStates[n2] = 0;
                    HMITerminalRegistry.getTerminal(0).getIAnimationController().releaseAnimation(this.screenChangeAnimations[n2]);
                    FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.animationFinished(): unblock keys");
                    ((TghuEventQueue2)this.eventQueue).unBlockHardkeys();
                    ((TghuEventQueue2)this.eventQueue).unBlockScreenChangeDisturbingKeys();
                }
                else {
                    this.fadeOutType = 2;
                    this.screenChangeStates[n2] = 1;
                    final Screen popupScreen448 = ((ScreenData)this.popups[0].get(0)).screen;
                    final IAnimationController iAnimationController8 = HMITerminalRegistry.getTerminal(0).getIAnimationController();
                    final int[] array8 = new int[] { 20, 20 };
                    final int[] screenChangeTypes8 = iAnimationController8.getScreenChangeTypes(array8, screen2, popupScreen448, 25);
                    this.screenChangeAnimationTypes[0] = screenChangeTypes8[0];
                    this.screenChangeAnimationTypes[1] = screenChangeTypes8[1];
                    this.screenChangeAnimations[n2].startScreenChangeAnimation(screenChangeTypes8[0], false);
                }
                break;
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032103);
    }
    
    private void doShowScreen(final int n, final int n2, final boolean b, final boolean b2, final int[] array) {
        this.doShowScreen(n, n2, b, b2, array, false);
    }
    
    private void doShowScreen(final int n, final int n2, final boolean b, final boolean b2, final int[] array, final boolean b3) {
        if (this.isInPopupList(this.currentConnectedScreens[n].screen, n)) {
            this.nextScreens[n].set(n2, b, b2, array, b3);
            return;
        }
        switch (this.screenChangeStates[n]) {
            case 0: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032104);
                final IAnimationController iAnimationController = HMITerminalRegistry.getTerminal(n).getIAnimationController();
                final int[] screenChangeTypes = iAnimationController.getScreenChangeTypes(b2 ? FwHMI.modelledScreenAnimationTypesFishCanMove : FwHMI.modelledScreenAnimationTypesNone, this.currentConnectedScreens[n].screen, this.getScreen(n2), 25);
                if (screenChangeTypes[0] != 25) {
                    this.screenChangeAnimations[n] = iAnimationController.getIAnimation();
                    this.screenChangeAnimations[n].addListener(FwHMI.animationListeners[n]);
                    FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.doShowScreen(): blockScreenChangeDisturbingKeys");
                    ((TghuEventQueue2)this.eventQueue).blockScreenChangeDisturbingKeys();
                    this.screenChangeStates[n] = 1;
                    this.nextScreens[n].set(n2, b, b2, array, b3);
                    if (this.isInPopupList(this.currentConnectedScreens[n].screen, n)) {
                        this.fadeOutType = 2;
                    }
                    else {
                        this.fadeOutType = 1;
                    }
                    this.screenChangeAnimationTypes[0] = screenChangeTypes[0];
                    this.screenChangeAnimationTypes[1] = screenChangeTypes[1];
                    this.screenChangeAnimations[n].startScreenChangeAnimation(screenChangeTypes[0], false);
                    break;
                }
                this.changeToScreen(n, n2, b, false, array, b3);
                break;
            }
            case 1: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032105);
                this.nextScreens[n].set(n2, b, b2, array, b3);
                final IAnimationController iAnimationController529 = HMITerminalRegistry.getTerminal(n).getIAnimationController();
                final int[] screenChangeTypes2 = iAnimationController529.getScreenChangeTypes(b2 ? FwHMI.modelledScreenAnimationTypesFishCanMove : FwHMI.modelledScreenAnimationTypesNone, this.currentConnectedScreens[n].screen, this.getScreen(n2), this.screenChangeAnimationTypes[0]);
                FwHMI.logHMIServiceHMI.log(10000000, 2032106, this.screenChangeAnimationTypes[0], screenChangeTypes2[0]);
                FwHMI.logHMIServiceHMI.log(10000000, 2032107, this.screenChangeAnimationTypes[1], screenChangeTypes2[1]);
                this.screenChangeAnimationTypes[0] = screenChangeTypes2[0];
                this.screenChangeAnimationTypes[1] = screenChangeTypes2[1];
                this.screenChangeAnimations[n].setScreenChangeType(screenChangeTypes2[0]);
                break;
            }
            case 2: {
                FwHMI.logHMIServiceHMI.log(10000000, 2032108);
                this.nextScreens[n].set(n2, b, b2, array, b3);
                break;
            }
            default:
        }
    }
    
    private Screen getScreen(final int n) {
        final HMIBundle hmiBundle = this.getHMIBundle(n);
        if (hmiBundle != null) {
            FwHMI.logHMIServiceMain.log(10000000, 2032109, hmiBundle);
            final Screen screen = hmiBundle.getScreen(n);
            if (screen != null) {
                FwHMI.logHMIServiceMain.log(10000000, 2032110, screen);
                return screen;
            }
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032111, n);
        return null;
    }
    
    private void changeToScreen(final int n, final int n2, final boolean b, final boolean b2, final int[] state, final boolean b3) {
        this.logTimestamp("FwHMI.changeToScreen() entered.");
        FwHMI.logHMIServiceHMI.log(10000000, 2032112, n2, (long)(b ? 1 : 0));
        if (LogManager.logDebug) {
            System.out.println("LOG: show screen, ID = " + n2);
        }
        final Screen screen = this.currentScreens[n].screen;
        final IRootWindow rootWindow = this.rootWindows[n];
        if (rootWindow == null) {
            FwHMI.logHMIServiceHMI.log(100000, "HMIServiceImpl.changeToScreen(): no root window for terminal %1 --> ignored!", n);
            return;
        }
        if (screen != null && screen.getID() == n2) {
            if (b && n2 == this.currentConnectedScreens[n].id) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032113);
                screen.disconnecting();
                screen.connected(b);
                if (b3) {
                    screen.setLocked(b3);
                }
                rootWindow.repaint();
            }
            else {
                FwHMI.logHMIServiceHMI.log(10000000, 2032114);
            }
            FwHMI.logHMIServiceHMI.log(10000000, 2032115, n2);
            return;
        }
        final HMIBundle hmiBundle = this.getHMIBundle(n2);
        this.logTimestamp("FwHMI.showScreen() getHMIBundle finished");
        if (hmiBundle != null) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032116, hmiBundle);
            final Screen screen2 = hmiBundle.getScreen(n2);
            this.logTimestamp("FwHMI.showScreen() got screen.");
            if (screen2 != null) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032117, screen2);
                screen2.setTerminal(HMITerminalRegistry.getTerminal(n));
                screen2.setState(state);
                if (!popupVisible(n)) {
                    if (screen != null) {
                        rootWindow.remove(screen);
                        this.disConnectScreen(n, screen);
                    }
                    this.connectScreen(n, screen2, b);
                    if (b3) {
                        screen2.setLocked(b3);
                    }
                    rootWindow.add(screen2);
                    if (!b2) {
                        rootWindow.repaint();
                    }
                }
                this.currentScreens[n].set(n2, b, b2, state, b3, screen2);
            }
            else {
                FwHMI.logHMIServiceHMI.log(10000000, 2032118, n2);
            }
        }
        else {
            FwHMI.logHMIServiceHMI.log(10000000, 2032119, n2);
        }
        Framework.getStartupManager().displayedScreen(this.currentScreens[n].id);
        if (this.infRecorder != null) {
            try {
                this.infRecorder.mMIPanel_LogEntry("" + this.currentScreens[n].id);
            }
            catch (final DSINonFatalException ex) {
                FwHMI.logHMIServiceMain.log(10000000, 2032120, ex);
            }
            catch (final DSIFatalException ex2) {
                FwHMI.logHMIServiceMain.log(10000000, 2032121, ex2);
                this.infRecorder = null;
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032115, n2);
        this.logTimestamp("FwHMI.changeScreen() finished.");
    }
    
    private void connectScreen(final int n, final Screen screen, final boolean b) {
        FwHMI.logHMIServiceMain.log(10000000, 2032122, screen, screen.getID(), (long)(b ? 1 : 0));
        try {
            if (n == 1 && screen.getEventProcessing() == 1) {
                if (b) {
                    screen.disconnecting();
                    screen.connected(b);
                }
                return;
            }
            this.clearUnconnectedViewList(n);
            this.clearUnconnectedIDsList(n);
            final HMIView[] views = screen.getViews();
            if (views != null) {
                HMIModel model;
                for (int i = 0; i < views.length; ++i) {
                    if (views[i] != null) {
                        model = this.getModel(views[i].getModelID());
                        if (model != null) {
                            FwHMI.logHMIServiceMain.log(10000000, 2032123, views[i]);
                            FwHMI.logHMIServiceMain.log(10000000, 2032124, model);
                            views[i].setModel(model);
                            model.addReference();
                        }
                        else {
                            this.addToUnconnectedViews(n, views[i]);
                        }
                    }
                }
            }
            final int[] conditionIDs = screen.getConditionIDs();
            if (conditionIDs != null) {
                HMIModel model2;
                for (int j = 0; j < conditionIDs.length; ++j) {
                    if (conditionIDs[j] != 0 && conditionIDs[j] != -1) {
                        model2 = this.getModel(conditionIDs[j]);
                        if (model2 != null) {
                            FwHMI.logHMIServiceMain.log(10000000, 2032125, conditionIDs[j]);
                            FwHMI.logHMIServiceMain.log(10000000, 2032126, model2);
                            model2.addReference();
                        }
                        else {
                            this.addToUnconnectedIDs(n, conditionIDs[j]);
                        }
                    }
                }
            }
            final int[] replacementIDs = screen.getReplacementIDs();
            if (replacementIDs != null) {
                HMIModel model3;
                for (int k = 0; k < replacementIDs.length; ++k) {
                    if (replacementIDs[k] != 0) {
                        model3 = this.getModel(replacementIDs[k]);
                        if (model3 != null) {
                            FwHMI.logHMIServiceMain.log(10000000, 2032127, replacementIDs[k]);
                            FwHMI.logHMIServiceMain.log(10000000, 2032128, model3);
                            model3.addReference();
                        }
                        else {
                            this.addToUnconnectedIDs(n, replacementIDs[k]);
                        }
                    }
                }
            }
            screen.connected(b);
            this.currentConnectedScreens[n].screen = screen;
            this.currentConnectedScreens[n].id = screen.getID();
            if (!(screen instanceof PopinScreen)) {
                for (int l = 0; l < this.popins.size(); ++l) {
                    if (this.popins.get(l) instanceof ScreenWidgetPopin) {
                        ((ScreenWidgetPopin)this.popins.get(l)).screenChanged();
                    }
                }
            }
        }
        catch (final Exception ex) {
            FwHMI.logHMIServiceMain.log(10000000, 2032129, ex);
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032130, screen);
    }
    
    void clearUnconnectedViewList(final int n) {
        synchronized (this.unconnectedMonitor) {
            if (n < 0 || n >= 6) {
                return;
            }
            if (this.unconnectedViews[n] == null) {
                return;
            }
            this.unconnectedViews[n].clear();
        }
    }
    
    void clearUnconnectedIDsList(final int n) {
        synchronized (this.unconnectedMonitor) {
            if (n < 0 || n >= 6) {
                return;
            }
            if (this.unconnectedIDs[n] == null) {
                return;
            }
            this.unconnectedIDs[n].clear();
        }
    }
    
    void addToUnconnectedViews(final int n, final HMIView hmiView) {
        synchronized (this.unconnectedMonitor) {
            FwHMI.logHMIServiceMain.log(10000000, 2032131, hmiView);
            if (n < 0 || n >= 6) {
                return;
            }
            if (this.unconnectedViews[n] == null) {
                this.unconnectedViews[n] = new ArrayList();
            }
            this.unconnectedViews[n].add(hmiView);
        }
    }
    
    void addToUnconnectedIDs(final int n, final int n2) {
        synchronized (this.unconnectedMonitor) {
            FwHMI.logHMIServiceMain.log(10000000, 2032132, n2);
            if (n < 0 || n >= 6) {
                return;
            }
            if (this.unconnectedIDs[n] == null) {
                this.unconnectedIDs[n] = new ArrayList();
            }
            this.unconnectedIDs[n].add(new Integer(n2));
        }
    }
    
    void checkForPostConnecting(final HMIApplication hmiApplication) {
        synchronized (this.unconnectedMonitor) {
            final int id = hmiApplication.getId();
            for (int i = 0; i < this.unconnectedViews.length; ++i) {
                if (this.unconnectedViews[i] == null) {
                    continue;
                }
                for (int size = this.unconnectedViews[i].size(), j = 0; j < size; ++j) {
                    final HMIView hmiView = (HMIView)this.unconnectedViews[i].get(j);
                    final int modelID = hmiView.getModelID();
                    if (modelID / 10000 == id) {
                        final HMIModel model = hmiApplication.getModel(modelID);
                        if (model != null) {
                            FwHMI.logHMIServiceMain.log(10000000, 2032133, hmiView);
                            FwHMI.logHMIServiceMain.log(10000000, 2032134, model);
                            hmiView.setModel(model);
                            model.addReference();
                            model.deferredConnected();
                            this.unconnectedViews[i].remove(j);
                            --size;
                            --j;
                        }
                    }
                }
            }
            for (int k = 0; k < this.unconnectedIDs.length; ++k) {
                if (this.unconnectedIDs[k] == null) {
                    continue;
                }
                for (int size2 = this.unconnectedIDs[k].size(), l = 0; l < size2; ++l) {
                    final int intValue = ((Integer)this.unconnectedIDs[k].get(l)).intValue();
                    if (intValue / 10000 == id) {
                        final HMIModel model2 = hmiApplication.getModel(intValue);
                        if (model2 != null) {
                            FwHMI.logHMIServiceMain.log(10000000, 2032135, intValue);
                            FwHMI.logHMIServiceMain.log(10000000, 2032136, model2);
                            model2.addReference();
                            model2.deferredConnected();
                            this.unconnectedIDs[k].remove(l);
                            --size2;
                            --l;
                        }
                    }
                }
            }
        }
    }
    
    private void disConnectScreen(final int n, final Screen screen) {
        FwHMI.logHMIServiceMain.log(10000000, 2032137, screen, screen.getID());
        if (n == 1 && screen.getEventProcessing() == 1) {
            return;
        }
        try {
            screen.disconnecting();
            final HMIView[] views = screen.getViews();
            if (views != null) {
                HMIModel model;
                for (int i = 0; i < views.length; ++i) {
                    if (views[i] != null) {
                        model = this.getModel(views[i].getModelID());
                        if (model != null) {
                            FwHMI.logHMIServiceMain.log(10000000, 2032138, views[i]);
                            FwHMI.logHMIServiceMain.log(10000000, 2032139, model);
                            views[i].setModel(null);
                            model.removeReference();
                        }
                    }
                }
            }
            final int[] conditionIDs = screen.getConditionIDs();
            if (conditionIDs != null) {
                HMIModel model2;
                for (int j = 0; j < conditionIDs.length; ++j) {
                    if (conditionIDs[j] != 0 && conditionIDs[j] != -1) {
                        model2 = this.getModel(conditionIDs[j]);
                        if (model2 != null) {
                            FwHMI.logHMIServiceMain.log(10000000, 2032140, conditionIDs[j]);
                            FwHMI.logHMIServiceMain.log(10000000, 2032141, model2);
                            model2.removeReference();
                        }
                    }
                }
            }
            final int[] replacementIDs = screen.getReplacementIDs();
            if (replacementIDs != null) {
                HMIModel model3;
                for (int k = 0; k < replacementIDs.length; ++k) {
                    if (replacementIDs[k] != 0) {
                        model3 = this.getModel(replacementIDs[k]);
                        if (model3 != null) {
                            FwHMI.logHMIServiceMain.log(10000000, 2032142, replacementIDs[k]);
                            FwHMI.logHMIServiceMain.log(10000000, 2032143, model3);
                            model3.removeReference();
                        }
                    }
                }
            }
            this.currentConnectedScreens[n].screen = null;
            this.currentConnectedScreens[n].id = 0;
        }
        catch (final Exception ex) {
            FwHMI.logHMIServiceMain.log(10000000, 2032144, ex);
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032145, screen);
    }
    
    public void showPopupScreen(final int n, final int n2, final int n3, final int n4, final boolean b, final boolean b2, final int[] array, final boolean b3) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032146, n, n2, n3);
        FwHMI.logHMIServiceHMI.log(10000000, 2032147, n4);
        if (!this.rootWindowsSetOnRegistry) {
            this.registerRootWindows();
        }
        this.showPopupScreenImpl(n, n2, n3, n4, b, b2, array, b3);
    }
    
    public void removePopupScreen(final int n, final int n2, final int n3, final boolean b) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032148, n, n2);
        this.removePopupScreenImpl(n, n2, b, true);
    }
    
    public void replacePopupScreen(int n, int n2, int n3, int n4, int n5, boolean bl, boolean bl2, int[] nArray, boolean bl3) {
        logHMIServiceHMI.log(10000000, 2032149, (long)n, (long)n2, (long)n3);
        logHMIServiceHMI.log(10000000, 2032150, (long)n4, (long)n5);
        if (n2 == n4) {
            if (bl && n2 == this.currentConnectedScreens[n].id) {
                IRootWindow iRootWindow = this.rootWindows[n];
                Screen screen = this.currentConnectedScreens[n].screen;
                logHMIServiceHMI.log(10000000, 2032151);
                screen.disconnecting();
                screen.connected(bl);
                if (bl3) {
                    screen.setLocked(bl3);
                }
                iRootWindow.repaint();
            } else {
                logHMIServiceHMI.log(10000000, 2032152);
            }
            return;
        }
        Screen screen = this.getScreen(n4);
        if (screen != null) {
            logHMIServiceHMI.log(10000000, 2032153, (Object)screen);
            HMITerminal hMITerminal = HMITerminalRegistry.getTerminal(n);
            screen.setTerminal(hMITerminal);
            screen.setState(nArray);
            this.insertIntoPopupList(screen, n, n3, n5, bl, bl2, nArray, bl3, false);
            this.removePopupScreenImpl(n, n2, bl2, false);
        } else {
            logHMIServiceHMI.log(10000000, 2032154, (long)n4);
        }
        logHMIServiceHMI.log(10000000, 2032155);
    }
    
    private void changeToPopup(final int n) {
        HMIApplication hmiApplication;
        if (!this.popupAvailable(0)) {
            FwHMI.logHMIServiceHMI.log(10000, 2032156);
            return;
        }
        final Screen screen = this.currentScreens[n].screen;
        final int id = this.currentScreens[n].id;
        final IRootWindow rootWindow = this.rootWindows[n];
        if (screen != null) {
            rootWindow.remove(screen);
            this.disConnectScreen(n, screen);
            hmiApplication = this.getHMIApplication(id);
            if (hmiApplication != null) {
                hmiApplication.screenHidden(id);
            }
        }
        final Screen screen2 = ((ScreenData)this.popups[0].get(0)).screen;
        this.connectScreen(0, screen2, ((ScreenData)this.popups[0].get(0)).reinit);
        if (((ScreenData)this.popups[0].get(0)).locked) {
            screen2.setLocked(true);
        }
        this.currentConnectedScreens[0].popupId = ((ScreenData)this.popups[0].get(0)).popupId;
        rootWindow.add(screen2);
    }
    
    private void showPopupImpl(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032157, n);
        Framework.getSMInterpreter().startPopup(n2, n);
    }
    
    public void showPopupScreenImpl(final int n, final int n2, final int n3, final int n4, final boolean b, final boolean b2, final int[] array, final boolean b3) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032158, n2, n2 / 10000);
        IAnimationController iAnimationController;
        int[] screenChangeTypes;
        final HMIBundle hmiBundle = this.getHMIBundle(n2);
        if (hmiBundle != null) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032159, hmiBundle);
            final Screen screen = hmiBundle.getScreen(n2);
            FwHMI.logHMIServiceHMI.log(10000000, 2032160, n4);
            if (screen != null) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032161, screen);
                final HMITerminal terminal = HMITerminalRegistry.getTerminal(n);
                screen.setTerminal(terminal);
                this.insertIntoPopupList(screen, n, n3, n4, b, b2, array, b3, true);
                HMIApplication hmiApplication;
                if (this.hasHighestPriority(screen, n)) {
                    switch (this.screenChangeStates[n]) {
                        case 0: {
                            final Screen popupScreen921 = ((ScreenData)this.popups[n].get(0)).screen;
                            iAnimationController = HMITerminalRegistry.getTerminal(n).getIAnimationController();
                            screenChangeTypes = iAnimationController.getScreenChangeTypes(b2 ? FwHMI.modelledScreenAnimationTypesFishCanMove : FwHMI.modelledScreenAnimationTypesNone, this.currentConnectedScreens[n].screen, popupScreen921, 25);
                            FwHMI.logHMIServiceHMI.log(10000000, 2032162);
                            this.screenChangeAnimations[n] = terminal.getIAnimationController().getIAnimation();
                            this.screenChangeAnimations[n].addListener(FwHMI.animationListeners[n]);
                            FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.showPopupScreenImpl(): blockScreenChangeDisturbingKeys");
                            ((TghuEventQueue2)this.eventQueue).blockScreenChangeDisturbingKeys();
                            this.screenChangeStates[n] = 1;
                            if (this.isInPopupList(this.currentConnectedScreens[n].screen, n)) {
                                this.fadeOutType = 2;
                            }
                            else {
                                this.fadeOutType = 1;
                            }
                            if (this.currentConnectedScreens[n].screen != null) {
                                this.screenChangeAnimationTypes[0] = screenChangeTypes[0];
                                this.screenChangeAnimationTypes[1] = screenChangeTypes[1];
                                this.screenChangeAnimations[n].startScreenChangeAnimation(screenChangeTypes[0], false);
                                break;
                            }
                            FwHMI.animationListeners[n].animationFinished(7);
                            break;
                        }
                        case 1: {
                            FwHMI.logHMIServiceHMI.log(10000000, 2032163);
                            iAnimationController = HMITerminalRegistry.getTerminal(n).getIAnimationController();
                            screenChangeTypes = iAnimationController.getScreenChangeTypes(b2 ? FwHMI.modelledScreenAnimationTypesFishCanMove : FwHMI.modelledScreenAnimationTypesNone, this.currentConnectedScreens[n].screen, this.getScreen(n2), this.screenChangeAnimationTypes[0]);
                            FwHMI.logHMIServiceHMI.log(10000000, 2032164, screenChangeTypes[0]);
                            this.screenChangeAnimationTypes[0] = screenChangeTypes[0];
                            this.screenChangeAnimationTypes[1] = screenChangeTypes[1];
                            this.screenChangeAnimations[n].setScreenChangeType(screenChangeTypes[0]);
                            break;
                        }
                        case 2: {
                            FwHMI.logHMIServiceHMI.log(10000000, 2032165);
                            FwHMI.logHMIServiceHMI.log(10000000, 2032166, screen);
                            break;
                        }
                        default: {
                            break;
                        }
                    }
                }
                else {
                    FwHMI.logHMIServiceHMI.log(10000000, 2032167);
                    hmiApplication = this.getHMIApplication(n2);
                    if (hmiApplication != null) {
                        FwHMI.logHMIServiceHMI.log(10000000, 2032168, n3);
                        hmiApplication.popupHidden(n3);
                    }
                }
            }
            else {
                FwHMI.logHMIServiceHMI.log(10000000, 2032169, n2);
            }
        }
        else {
            FwHMI.logHMIServiceHMI.log(10000000, 2032170, n2);
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032171, n2);
    }
    
    public void showPopup(final int n) {
        this.showPopup(n, 0);
    }
    
    public void showPopup(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032173, n, n / 10000);
        if (this.ignorePopups[n2]) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032174, n);
            return;
        }
        if (EventQueue.isDispatchThread()) {
            this.showPopupImpl(n, n2);
        }
        else {
            try {
                EventQueue.invokeAndWait(new PopupRunnable(1, this, 0, n2, n));
            }
            catch (final Exception ex) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032175, ex);
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032176, n);
    }
    
    private void insertIntoPopupList(final Screen screen, final int n, final int popupId, final int popupPriority, final boolean b, final boolean b2, final int[] array, final boolean b3, final boolean notify) {
        if (screen == null) {
            return;
        }
        int i = 0;
        if (this.popups[n].size() > 0) {
            final int id = screen.getID();
            while (i < this.popups[n].size()) {
                if (id == ((ScreenData)this.popups[n].get(i)).screen.getID()) {
                    return;
                }
                ++i;
            }
        }
        for (i = 0; i < this.popups[n].size() && ((ScreenData)this.popups[n].get(i)).popupPriority > popupPriority; ++i) {}
        final ScreenData screenData = new ScreenData();
        screenData.set(screen.getID(), b, b2, array, b3, screen);
        screenData.popupId = popupId;
        screenData.notify = notify;
        screenData.popupPriority = popupPriority;
        this.popups[n].add(i, screenData);
    }
    
    private ScreenData getFromPopupList(final int n, final int n2) {
        if (this.popups == null) {
            return null;
        }
        int n3;
        for (n3 = 0; n3 < this.popups[n2].size() && ((ScreenData)this.popups[n2].get(n3)).screen.getID() != n; ++n3) {}
        if (n3 < this.popups[n2].size()) {
            return (ScreenData)this.popups[n2].get(n3);
        }
        return null;
    }
    
    private boolean isInPopupList(final Screen screen, final int n) {
        if (this.popups == null) {
            return false;
        }
        for (int i = 0; i < this.popups[n].size(); ++i) {
            if (((ScreenData)this.popups[n].get(i)).screen == screen) {
                return true;
            }
        }
        return false;
    }
    
    private boolean isInPopupList(final int n, final int n2) {
        if (this.popups == null) {
            return false;
        }
        for (int i = 0; i < this.popups[n2].size(); ++i) {
            if (((ScreenData)this.popups[n2].get(i)).popupId == n) {
                return true;
            }
        }
        return false;
    }
    
    private boolean hasHighestPriority(final Screen screen, final int n) {
        if (((ScreenData)this.popups[n].get(0)).screen == screen) {
            return true;
        }
        return false;
    }
    
    private final void dumpPopups() {
        int n = 0;
        System.out.println("dumpPopups(): size = " + (this.popups == null ? 0 : this.popups[n].size()));
        logHMIServiceHMI.log(10000000, 2032177, (long)this.popups[n].size());
        if (this.popups == null) {
            return;
        }
        for (int i = 0; i < this.popups[n].size(); ++i) {
            logHMIServiceHMI.log(10000000, 2032178, (Object)((ScreenData)this.popups[n].get((int)i)).screen, (long)i);
        }
    }
    
    static boolean popupRemoved() {
        int n = 0;
        if (FwHMI.getHMIServiceImpl().popups[n].size() > 0) {
            FwHMI.getHMIServiceImpl().removePopup(((ScreenData)FwHMI.getHMIServiceImpl().popups[n].get((int)0)).popupId);
            return true;
        }
        return false;
    }
    
    static boolean popupVisible(final int n) {
        if (getHMIServiceImpl().popups[n].size() > 0) {
            return true;
        }
        return false;
    }
    
    public int getCurrentPopup() {
        return this.getCurrentPopup(0);
    }
    
    public int getCurrentPopup(final int n) {
        if (this.popupAvailable(n)) {
            return ((ScreenData)this.popups[n].get(0)).popupId;
        }
        return -1;
    }
    
    private boolean popupAvailable(final int n) {
        return this.popups[n] != null && this.popups[n].size() > 0;
    }
    
    private void removePopupImpl(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032179, n);
        Framework.getSMInterpreter().stopPopup(n2, n);
    }
    
    private void removePopupScreenImpl(final int n, final int n2, final boolean b, final boolean notify) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032180, n2, n2 / 10000);
        FwHMI.logHMIServiceHMI.log(10000000, 2032181, b, n2);
        final ScreenData fromPopupList = this.getFromPopupList(n2, n);
        HMIApplication hmiApplication;
        if (fromPopupList != null) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032182, fromPopupList.id);
            if (this.currentConnectedScreens[n].screen == fromPopupList.screen) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032183);
                this.currentConnectedScreens[n].notify = notify;
                switch (this.screenChangeStates[n]) {
                    case 0: {
                        FwHMI.logHMIServiceHMI.log(10000000, 2032184);
                        this.screenChangeAnimations[n] = HMITerminalRegistry.getTerminal(n).getIAnimationController().getIAnimation();
                        this.screenChangeAnimations[n].addListener(FwHMI.animationListeners[n]);
                        FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.removePopupScreenImpl(): blockScreenChangeDisturbingKeys");
                        ((TghuEventQueue2)this.eventQueue).blockScreenChangeDisturbingKeys();
                        this.popups[n].remove(fromPopupList);
                        this.fadeOutType = 2;
                        this.screenChangeStates[n] = 1;
                        Screen screen;
                        if (this.popupAvailable(n)) {
                            screen = ((ScreenData)this.popups[n].get(0)).screen;
                        }
                        else if (this.nextScreens[n].id != 0) {
                            screen = this.getScreen(this.nextScreens[n].id);
                        }
                        else {
                            screen = this.currentScreens[n].screen;
                        }
                        if (screen == null) {
                            FwHMI.logHMIServiceHMI.log(10000000, 2032185);
                        }
                        else {
                            FwHMI.logHMIServiceHMI.log(10000000, 2032186, screen.getID());
                        }
                        final IAnimationController iAnimationController = HMITerminalRegistry.getTerminal(n).getIAnimationController();
                        final int[] screenChangeTypes = iAnimationController.getScreenChangeTypes(b ? FwHMI.modelledScreenAnimationTypesFishCanMove : FwHMI.modelledScreenAnimationTypesNone, this.currentConnectedScreens[n].screen, screen, 25);
                        FwHMI.logHMIServiceHMI.log(10000000, 2032187, screenChangeTypes[0], screenChangeTypes[1]);
                        this.screenChangeAnimationTypes[0] = screenChangeTypes[0];
                        this.screenChangeAnimationTypes[1] = screenChangeTypes[1];
                        this.screenChangeAnimations[n].startScreenChangeAnimation(screenChangeTypes[0], false);
                        break;
                    }
                    case 1: {
                        FwHMI.logHMIServiceHMI.log(10000000, 2032188);
                        this.popups[n].remove(fromPopupList);
                        Screen screen2;
                        if (this.popupAvailable(n)) {
                            screen2 = ((ScreenData)this.popups[n].get(0)).screen;
                        }
                        else if (this.nextScreens[n].id != 0) {
                            screen2 = this.getScreen(this.nextScreens[n].id);
                        }
                        else {
                            screen2 = this.currentScreens[n].screen;
                        }
                        final IAnimationController iAnimationController2 = HMITerminalRegistry.getTerminal(n).getIAnimationController();
                        final int[] screenChangeTypes2 = iAnimationController2.getScreenChangeTypes(b ? FwHMI.modelledScreenAnimationTypesFishCanMove : FwHMI.modelledScreenAnimationTypesNone, this.currentConnectedScreens[n].screen, screen2, this.screenChangeAnimationTypes[0]);
                        FwHMI.logHMIServiceHMI.log(10000000, 2032189, screenChangeTypes2[0]);
                        this.screenChangeAnimationTypes[0] = screenChangeTypes2[0];
                        this.screenChangeAnimationTypes[1] = screenChangeTypes2[1];
                        this.screenChangeAnimations[n].setScreenChangeType(screenChangeTypes2[0]);
                        break;
                    }
                    case 2: {
                        FwHMI.logHMIServiceHMI.log(10000000, 2032190);
                        this.popups[n].remove(fromPopupList);
                        break;
                    }
                    default: {
                        break;
                    }
                }
            }
            else {
                FwHMI.logHMIServiceHMI.log(10000000, 2032191);
                this.popups[n].remove(fromPopupList);
                if (!this.isInPopupList(fromPopupList.popupId, n)) {
                    hmiApplication = this.getHMIApplication(n2);
                    if (hmiApplication != null) {
                        FwHMI.logHMIServiceHMI.log(10000000, 2032192, fromPopupList.popupId);
                        hmiApplication.popupRemoved(fromPopupList.popupId);
                    }
                }
                else {
                    FwHMI.logHMIServiceHMI.log(10000000, 2032193);
                }
            }
        }
        else {
            FwHMI.logHMIServiceHMI.log(10000000, 2032194, n2);
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032195, n2);
    }
    
    private void hideCurrentPopup(final int n) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032196, n);
        final Screen screen = this.currentConnectedScreens[n].screen;
        FwHMI.logHMIServiceHMI.log(10000000, 2032197, screen);
        if (screen != null) {
            final IRootWindow rootWindow = this.rootWindows[n];
            final int id = screen.getID();
            final int popupId = this.currentConnectedScreens[n].popupId;
            FwHMI.logHMIServiceHMI.log(10000000, 2032198, id);
            FwHMI.logHMIServiceHMI.log(10000000, 2032199, popupId);
            rootWindow.remove(screen);
            this.disConnectScreen(n, screen);
            if (this.currentConnectedScreens[n].notify) {
                HMIApplication hmiApplication;
                if (!this.isInPopupList(popupId, n)) {
                    hmiApplication = this.getHMIApplication(id);
                    if (hmiApplication != null) {
                        FwHMI.logHMIServiceHMI.log(10000000, 2032200, popupId);
                        hmiApplication.popupRemoved(popupId);
                    }
                }
                else {
                    FwHMI.logHMIServiceHMI.log(10000000, 2032201);
                }
            }
            else {
                FwHMI.logHMIServiceHMI.log(10000000, 2032202, popupId);
            }
            HMIApplication hmiApplication2;
            if (this.popups[n].size() > 0) {
                final Screen screen2 = ((ScreenData)this.popups[n].get(0)).screen;
                this.connectScreen(n, screen2, ((ScreenData)this.popups[n].get(0)).reinit);
                if (((ScreenData)this.popups[0].get(0)).locked) {
                    screen2.setLocked(true);
                }
                this.currentConnectedScreens[n].popupId = ((ScreenData)this.popups[n].get(0)).popupId;
                rootWindow.add(screen2);
                if (popupId != this.currentConnectedScreens[n].popupId && this.isInPopupList(popupId, n)) {
                    hmiApplication2 = this.getHMIApplication(popupId);
                    if (hmiApplication2 != null) {
                        FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.hideCurrentPopup(): hmiApp.popupHidden(), popup = %1", popupId);
                        hmiApplication2.popupHidden(popupId);
                    }
                }
            }
            else {
                final Screen screen3 = this.currentScreens[n].screen;
                if (this.nextScreens[n].id != 0) {
                    final HMIBundle hmiBundle = this.getHMIBundle(this.nextScreens[n].id);
                    if (hmiBundle != null) {
                        final Screen screen4 = hmiBundle.getScreen(this.nextScreens[n].id);
                        if (screen4 != null) {
                            screen4.setTerminal(HMITerminalRegistry.getTerminal(n));
                            screen4.setState(this.nextScreens[n].states);
                            if (this.nextScreens[n].locked) {
                                screen4.setLocked(this.nextScreens[n].locked);
                            }
                            this.connectScreen(n, screen4, this.nextScreens[n].reinit);
                            if (this.nextScreens[n].locked) {
                                screen4.setLocked(true);
                            }
                            rootWindow.add(screen4);
                            this.currentScreens[n].set(this.nextScreens[n].id, this.nextScreens[n].reinit, this.nextScreens[n].animated, this.nextScreens[n].states, this.nextScreens[n].locked, screen4);
                        }
                    }
                    this.nextScreens[n].id = 0;
                }
                else if (screen3 != null) {
                    if (this.currentScreens[n].locked) {
                        screen3.setLocked(this.currentScreens[n].locked);
                    }
                    this.connectScreen(n, screen3, false);
                    rootWindow.add(screen3);
                }
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032203);
    }
    
    public void removePopup(final int n) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032204, n);
        this.removePopup(n, 0);
    }
    
    public void removePopup(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032205, n, n / 10000);
        if (EventQueue.isDispatchThread()) {
            this.removePopupImpl(n, n2);
        }
        else {
            try {
                EventQueue.invokeAndWait(new PopupRunnable(2, this, 0, n2, n));
            }
            catch (final Exception ex) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032206, ex);
            }
        }
        FwHMI.logHMIServiceHMI.log(10000000, 2032207, n);
    }
    
    public void enablePopups() {
        FwHMI.logHMIServiceMain.log(10000000, 2032208);
        this.ignorePopups[0] = false;
    }
    
    public void disablePopups() {
        FwHMI.logHMIServiceMain.log(10000000, 2032209);
        this.ignorePopups[0] = true;
    }
    
    public void lockCurrentScreen(final int n, final boolean locked) {
        FwHMI.logHMIServiceMain.log(10000000, 2032210);
        final Screen screen = this.currentConnectedScreens[n].screen;
        if (screen != null) {
            screen.setLocked(locked);
        }
    }
    
    public HMIModel getModel(final int n) {
        HMIModel model = null;
        FwHMI.logHMIServiceMain.log(10000000, 2032211, n);
        final HMIApplication hmiApplication = this.getHMIApplication(n);
        if (hmiApplication != null) {
            FwHMI.logHMIServiceMain.log(10000000, 2032212, hmiApplication, n);
            model = hmiApplication.getModel(n);
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032213, n);
        return model;
    }
    
    public static FwHMI getHMIServiceImpl() {
        return FwHMI.thisHMIServiceImpl;
    }
    
    public Object getServiceInstance() {
        return this;
    }
    
    public void setSkin(final String s) {
        this.setSkin(s, true);
    }
    
    private void setSkin(final String s, final boolean b) {
        FwHMI.logHMIServiceMain.log(1000000, 2032214, s);
        Framework.getSysApp().getCurrentSkinChoice().setValue("Evolution".equals(s) ? 0 : 1);
        if (s.equals(this.currentSkin)) {
            return;
        }
        if (!EventQueue.isDispatchThread()) {
            FwHMI.logHMIServiceMain.log(100000, 2032215);
        }
        FwHMI.logHMIServiceMain.log(1000000, 2032216, s);
        Framework.getStartupManager().setLastmodeSkin(s, b);
        switch (this.screenChangeStates[0]) {
            case 0: {
                this.doSetSkin(s);
                break;
            }
            case 1: {
                this.newSkin = s;
                break;
            }
            case 2: {
                this.newSkin = s;
                break;
            }
            default:
        }
    }
    
    private void ckeckSkinChange() {
        if (this.newSkin != null) {
            FwHMI.logHMIServiceMain.log(10000000, 2032217);
            for (int i = 0; i < 4; ++i) {
                if (this.screenChangeAnimations[i] != null) {
                    HMITerminalRegistry.getTerminal(i).getIAnimationController().releaseAnimation(this.screenChangeAnimations[i]);
                }
            }
            this.doSetSkin(this.newSkin);
            this.newSkin = null;
            for (int j = 0; j < 4; ++j) {
                if (this.screenChangeAnimations[j] != null) {
                    this.screenChangeAnimations[j] = HMITerminalRegistry.getTerminal(j).getIAnimationController().getIAnimation();
                    this.screenChangeAnimations[j].addListener(FwHMI.animationListeners[j]);
                }
            }
        }
    }
    
    private void doSetSkin(final String skin) {
        FwHMI.logHMIServiceMain.log(10000000, 2032218, skin);
        final HMIBundle[] hmiBundleList = this.getHMIBundleList(skin);
        if (hmiBundleList != null) {
            this.hmiBundles = hmiBundleList;
        }
        for (int i = 0; i < 4; ++i) {
            if (this.currentScreens[i].screen != null) {
                this.disConnectScreen(0, this.currentScreens[i].screen);
            }
        }
        HMITerminalRegistry.setSkin(skin);
        this.rootWindowsSetOnRegistry = false;
        this.currentSkin = new String(skin);
        FwHMI.logHMIServiceMain.log(10000000, 2032219, skin);
    }
    
    public String getSkin() {
        return this.currentSkin;
    }
    
    public boolean getLogging() {
        return LogManager.logDebug;
    }
    
    public void setLogging(final boolean logDebug) {
        FwHMI.logHMIServiceMain.log(10000000, 2032220, logDebug);
        LogManager.logDebug = logDebug;
    }
    
    public void startLastMode(final BundleContext bundleContext) throws Exception {
        if (FwHMI.lastModeAlreadyCalled) {
            System.err.println("############## FwHMI: call of startLastMode() ignored !!!");
            return;
        }
        FwHMI.lastModeAlreadyCalled = true;
        super.startLastMode(bundleContext);
        FwHMI.thisHMIServiceImpl = this;
        FwHMI.logHMIServiceHMI = Framework.getLogChannel("Fw.HMIService.HMI");
        FwHMI.logHMIServiceMain = Framework.getLogChannel("Fw.HMIService.Main");
        FwHMI.logATIPEvent = Framework.getLogChannel("Fw.ATIPEvent");
        FwHMI.logDisclaimer = Framework.getLogChannel("Fw.Disclaimer");
        FwHMI.logBenchmark = Framework.getLogChannel("Ext.Benchmark");
        FwHMI.logHMIServiceMain.log(10000000, "HMIServiceImpl.startLastMode() - 1.211");
        FwHMI.logHMIServiceHMI.log(10000000, "HMIServiceImpl.startLastMode() - 1.211");
        this.registration = bundleContext.registerService(HMIService.class.getName(), this, null);
        FwHMI.logHMIServiceMain.log(10000000, 2032222, HMIService.class.getName());
        this.registration = bundleContext.registerService(I18NTarget.class.getName(), this, null);
        FwHMI.logHMIServiceMain.log(10000000, 2032222, I18NTarget.class.getName());
        this.logTimestamp("Before GUI init.");
        this.displayManager = new DisplayManager();
        this.displayManager.startLastMode(bundleContext);
        try {
            this.rootWindows[0] = IRootWindowImpl.getInstance();
            this.rootWindows[1] = IRootWindowImpl.getInstance(1);
        }
        catch (final Throwable t) {
            t.printStackTrace();
        }
        IRootWindowImpl.hmiService = this;
        this.logTimestamp("After GUI init.");
        this.eventQueue = TghuEventQueue2.getInstance2();
        final IRootWindow rootWindow = this.rootWindows[0];
        this.eventFactory = new EventFactory(rootWindow);
        FwHMI.logHMIServiceMain.log(10000000, 2032223);
        this.kbdHandlerDSI = new KbdHandlerDSI(rootWindow, bundleContext);
        this.applicationManagerGUI = new ApplicationManagerGUI();
        this.applicationManagerGUI.setRootWindow(rootWindow);
        this.audioAmplifierGUI = new AudioAmplifierGUI();
        this.audioAmplifierGUI.setRootWindow(rootWindow);
        this.sharedHardkeysGUI = new SharedHardkeysGUI();
        this.sharedHardkeysGUI.setRootWindow(rootWindow);
        this.sdsManagerGUI = new SDSManagerGUI();
        this.sdsManagerGUI.setRootWindow(rootWindow);
        FwHMI.logHMIServiceMain.log(10000000, 2032224);
        this.allHmiBundles = new Hashtable();
        this.hmiBundleTracker = new ServiceTracker(bundleContext, HMIBundle.class.getName(), new ServiceTrackerCustomizer() {
            public Object addingService(final ServiceReference serviceReference) {
                Object service = null;
                final Object property = serviceReference.getProperty("Skin");
                FwHMI.logHMIServiceMain.log(10000000, 2032225, property);
                if (property != null) {
                    service = FwHMI.this.bc.getService(serviceReference);
                    FwHMI.this.registerHMIBundle((String)property, (HMIBundle)service);
                }
                else {
                    FwHMI.logHMIServiceMain.log(10000000, 2032226, property);
                }
                return service;
            }
            
            public void modifiedService(final ServiceReference serviceReference, final Object o) {
                FwHMI.logHMIServiceMain.log(10000000, 2032227, o);
            }
            
            public void removedService(final ServiceReference serviceReference, final Object o) {
                FwHMI.logHMIServiceMain.log(10000000, 2032228, o);
                final Object property = serviceReference.getProperty("Skin");
                FwHMI.logHMIServiceMain.log(10000000, 2032229, property);
                if (property != null) {
                    FwHMI.this.unregisterHMIBundle((String)property, (HMIBundle)o);
                    FwHMI.this.bc.ungetService(serviceReference);
                }
                else {
                    FwHMI.logHMIServiceMain.log(10000000, 2032230, property);
                }
            }
        });
        this.hmiBundleTracker.open();
        FwHMI.logHMIServiceMain.log(10000000, 2032231);
        this.hmiApplicationTracker = new ServiceTracker(bundleContext, HMIApplication.class.getName(), new ServiceTrackerCustomizer() {
            public Object addingService(final ServiceReference serviceReference) {
                final Object service = FwHMI.this.bc.getService(serviceReference);
                FwHMI.logHMIServiceMain.log(10000000, 2032232, service);
                final Object property = serviceReference.getProperty("ApplicationName");
                FwHMI.logHMIServiceMain.log(10000000, 2032233, property);
                final Object moduleID = serviceReference.getProperty("ModuleID");
                FwHMI.logHMIServiceMain.log(10000000, 2032234, moduleID);
                if (property != null) {
                    if (((String)property).equals("ApplicationManager")) {
                        FwHMI.this.connectServiceWithVirtualGUI(FwHMI.this.applicationManagerGUI, (HMIApplication)service);
                        FwHMI.this.applicationManagerHMIApplication = (HMIApplication)service;
                    }
                    else if (((String)property).equals("AudioAmplifier")) {
                        FwHMI.this.connectServiceWithVirtualGUINEW(FwHMI.this.audioAmplifierGUI, (HMIApplication)service);
                        FwHMI.this.audioAmplifierHMIApplication = (HMIApplication)service;
                        FwHMI.this.registerHMIApp((HMIApplication)service);
                    }
                    else if (((String)property).equals("SDSManager")) {
                        FwHMI.this.connectServiceWithVirtualGUI(FwHMI.this.sdsManagerGUI, (HMIApplication)service);
                        FwHMI.this.sdsManagerHMIApplication = (HMIApplication)service;
                    }
                    else {
                        FwHMI.this.registerHMIApp((HMIApplication)service);
                        FwHMI.this.connectServiceWithVirtualGUINEW(FwHMI.this.sharedHardkeysGUI, (HMIApplication)service);
                    }
                }
                else {
                    FwHMI.this.registerHMIApp((HMIApplication)service);
                    FwHMI.this.connectServiceWithVirtualGUINEW(FwHMI.this.sharedHardkeysGUI, (HMIApplication)service);
                }
                FwHMI.this.checkForPostConnecting((HMIApplication)service);
                return service;
            }
            
            public void modifiedService(final ServiceReference serviceReference, final Object o) {
                FwHMI.logHMIServiceMain.log(10000000, 2032235, o);
            }
            
            public void removedService(final ServiceReference serviceReference, final Object o) {
                FwHMI.logHMIServiceMain.log(10000000, 2032236, o);
                final Object property = serviceReference.getProperty("ApplicationName");
                FwHMI.logHMIServiceMain.log(10000000, 2032237, property);
                if (property != null) {
                    if (((String)property).equals("ApplicationManager")) {
                        FwHMI.this.disConnectServiceFromVirtualGUI(FwHMI.this.applicationManagerGUI, (HMIApplication)o);
                        FwHMI.this.applicationManagerHMIApplication = null;
                    }
                    else if (((String)property).equals("AudioAmplifier")) {
                        FwHMI.this.disConnectServiceFromVirtualGUI(FwHMI.this.audioAmplifierGUI, (HMIApplication)o);
                        FwHMI.this.audioAmplifierHMIApplication = null;
                        FwHMI.this.unregisterHMIApp((HMIApplication)o);
                        FwHMI.this.bc.ungetService(serviceReference);
                    }
                    else if (((String)property).equals("SDSManager")) {
                        FwHMI.this.disConnectServiceFromVirtualGUI(FwHMI.this.sdsManagerGUI, (HMIApplication)o);
                        FwHMI.this.sdsManagerHMIApplication = null;
                    }
                    else {
                        FwHMI.this.unregisterHMIApp((HMIApplication)o);
                        FwHMI.this.bc.ungetService(serviceReference);
                    }
                }
                else {
                    FwHMI.this.unregisterHMIApp((HMIApplication)o);
                    FwHMI.this.bc.ungetService(serviceReference);
                }
            }
        });
        this.hmiApplicationTracker.open();
        this.infotainmentRecorderTracker = new ServiceTracker(bundleContext, DSIInfotainmentRecorder.class.getName(), new ServiceTrackerCustomizer() {
            public Object addingService(final ServiceReference serviceReference) {
                FwHMI.logHMIServiceMain.log(10000000, 2032238);
                FwHMI.this.infRecorder = (DSIInfotainmentRecorder)FwHMI.this.bc.getService(serviceReference);
                return FwHMI.this.infRecorder;
            }
            
            public void modifiedService(final ServiceReference serviceReference, final Object o) {
                FwHMI.logHMIServiceMain.log(10000000, 2032239, o);
            }
            
            public void removedService(final ServiceReference serviceReference, final Object o) {
                FwHMI.logHMIServiceMain.log(10000000, 2032240, o);
                FwHMI.this.infRecorder = null;
            }
        });
        this.infotainmentRecorderTracker.open();
        if (this.kbdHandlerDSI != null) {
            final Hashtable hashtable = new Hashtable();
            hashtable.put("DEVICE_NAME", DSIKeyPanelListener.class.getName());
            hashtable.put("DEVICE_INSTANCE", new Integer(0));
            this.registration = bundleContext.registerService(DSIListener.class.getName(), this.kbdHandlerDSI, hashtable);
        }
        this.setSkin(Framework.getStartupManager().getLastmodeSkinName(), false);
        this.hmiInfoDumper = new HMIInfoProvider();
        ErrorManager.getInstance().registerDumpInfoProvider(this.hmiInfoDumper);
        this.initializeLegalDisclaimer();
        FwHMI.logHMIServiceMain.log(10000000, 2032241);
        this.logTimestamp("After LastMode-Activator.");
    }
    
    public void start(final BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.displayManager.start(bundleContext);
        this.sRegSwDiagProxy = bundleContext.registerService(SwDiagnosisGateway.class.getName(), new HMIDiagGateway(), null);
        this.serviceRegistrationPwr = bundleContext.registerService(PowerEventListener.class.getName(), this.kbdHandlerDSI, null);
        this.initializeLegalDisclaimer();
        this.logTimestamp("After Activator.");
    }
    
    public void stop(final BundleContext bundleContext) throws Exception {
        FwHMI.logHMIServiceMain.log(10000000, 2032242);
        FwHMI.logHMIServiceMain.log(10000000, 2032243, this.hmiApplicationTracker.getServices());
        FwHMI.logHMIServiceMain.log(10000000, 2032244, this.hmiBundleTracker.getServices());
        this.disConnectServiceFromVirtualGUI(this.applicationManagerGUI, this.applicationManagerHMIApplication);
        this.applicationManagerHMIApplication = null;
        this.disConnectServiceFromVirtualGUI(this.audioAmplifierGUI, this.audioAmplifierHMIApplication);
        this.audioAmplifierHMIApplication = null;
        this.disConnectServiceFromVirtualGUI(this.sdsManagerGUI, this.sdsManagerHMIApplication);
        this.sdsManagerHMIApplication = null;
        this.legalDisclaimer = null;
        if (this.hmiBundleTracker != null) {
            this.hmiBundleTracker.close();
        }
        if (this.hmiApplicationTracker != null) {
            this.hmiApplicationTracker.close();
        }
        if (this.registration != null) {
            this.registration.unregister();
        }
        if (this.sRegSwDiagProxy != null) {
            this.sRegSwDiagProxy.unregister();
        }
        if (this.serviceRegistrationPwr != null) {
            this.serviceRegistrationPwr.unregister();
            this.serviceRegistrationPwr = null;
        }
        super.stop(bundleContext);
    }
    
    private void dumpTables() {
    }
    
    public Screen getConnectedScreen(final int n) {
        return this.currentConnectedScreens[n].screen;
    }
    
    int getCurrentScreen() {
        return this.currentScreens[0].id;
    }
    
    protected void connectServiceWithVirtualGUI(final VirtualGUI virtualGUI, final HMIApplication hmiApplication) {
        FwHMI.logHMIServiceMain.log(10000000, 2032250);
        FwHMI.logHMIServiceMain.log(10000000, 2032251, virtualGUI);
        FwHMI.logHMIServiceMain.log(10000000, 2032252, hmiApplication);
        if (virtualGUI == null || hmiApplication == null) {
            return;
        }
        final HMIView[] views = virtualGUI.getViews();
        final HMIModel[] models = hmiApplication.getModels();
        FwHMI.logHMIServiceMain.log(10000000, 2032253, views);
        FwHMI.logHMIServiceMain.log(10000000, 2032254, models);
        if (views == null || models == null) {
            return;
        }
        FwHMI.logHMIServiceMain.log(10000000, "HMIServiceImpl.connectServiceWithVirtualGUI(): connecting views = " + views + ", with models = " + models);
        FwHMI.logHMIServiceMain.log(10000000, 2032255, views.length);
        for (int i = 0; i < views.length; ++i) {
            if (views[i] != null) {
                FwHMI.logHMIServiceMain.log(10000000, 2032256, views[i], Integer.toHexString(views[i].getModelID()));
            }
            else {
                FwHMI.logHMIServiceMain.log(10000000, 2032257);
            }
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032258, models.length);
        for (int j = 0; j < models.length; ++j) {
            if (models[j] != null) {
                FwHMI.logHMIServiceMain.log(10000000, 2032256, models[j], Integer.toHexString(models[j].getID()));
            }
            else {
                FwHMI.logHMIServiceMain.log(10000000, 2032259);
            }
        }
        int modelID;
        for (int k = 0; k < views.length; ++k) {
            if (views[k] != null) {
                modelID = views[k].getModelID();
                for (int l = 0; l < models.length; ++l) {
                    if (models[l] != null && modelID == models[l].getID()) {
                        FwHMI.logHMIServiceMain.log(10000000, 2032260, Integer.toHexString(modelID));
                        FwHMI.logHMIServiceMain.log(10000000, 2032261, views[k], models[l]);
                        if (views[k] != null) {
                            views[k].setModel(models[l]);
                        }
                        if (models[l] != null) {
                            models[l].addReference();
                        }
                    }
                }
            }
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032262);
    }
    
    protected void disConnectServiceFromVirtualGUI(final VirtualGUI virtualGUI, final HMIApplication hmiApplication) {
        if (virtualGUI == null || hmiApplication == null) {
            return;
        }
        final HMIView[] views = virtualGUI.getViews();
        final HMIModel[] models = hmiApplication.getModels();
        if (views == null || models == null) {
            return;
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032263, views, models);
        FwHMI.logHMIServiceMain.log(10000000, 2032264, views.length);
        for (int i = 0; i < views.length; ++i) {
            if (views[i] != null) {
                FwHMI.logHMIServiceMain.log(10000000, 2032256, views[i], Integer.toHexString(views[i].getModelID()));
            }
            else {
                FwHMI.logHMIServiceMain.log(10000000, 2032257);
            }
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032265, models.length);
        for (int j = 0; j < models.length; ++j) {
            if (models[j] != null) {
                FwHMI.logHMIServiceMain.log(10000000, 2032256, models[j], Integer.toHexString(models[j].getID()));
            }
            else {
                FwHMI.logHMIServiceMain.log(10000000, 2032259);
            }
        }
        int modelID;
        for (int k = 0; k < views.length; ++k) {
            if (views[k] != null) {
                modelID = views[k].getModelID();
                for (int l = 0; l < models.length; ++l) {
                    if (models[l] != null && modelID == models[l].getID()) {
                        FwHMI.logHMIServiceMain.log(10000000, 2032266, Integer.toHexString(modelID));
                        FwHMI.logHMIServiceMain.log(10000000, 2032267, views[k], models[l]);
                        if (views[k] != null) {
                            views[k].setModel(null);
                        }
                        if (models[l] != null) {
                            models[l].removeReference();
                        }
                    }
                }
            }
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032268);
    }
    
    protected void connectServiceWithVirtualGUINEW(final VirtualGUI virtualGUI, final HMIApplication hmiApplication) {
        FwHMI.logHMIServiceMain.log(10000000, 2032269, virtualGUI, hmiApplication);
        if (virtualGUI == null || hmiApplication == null) {
            return;
        }
        final HMIView[] views = virtualGUI.getViews();
        FwHMI.logHMIServiceMain.log(10000000, 2032270, views);
        if (views == null) {
            return;
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032271, views.length);
        for (int i = 0; i < views.length; ++i) {
            if (views[i] != null) {
                FwHMI.logHMIServiceMain.log(10000000, 2032256, views[i], Integer.toHexString(views[i].getModelID()));
            }
            else {
                FwHMI.logHMIServiceMain.log(10000000, 2032257);
            }
            if (views[i] != null) {
                FwHMI.logHMIServiceMain.log(10000000, 2032272, hmiApplication.getVirtualButton(views[i].getModelID()));
            }
        }
        int modelID;
        ButtonModelGUI virtualButton;
        for (int j = 0; j < views.length; ++j) {
            if (views[j] != null) {
                modelID = views[j].getModelID();
                virtualButton = hmiApplication.getVirtualButton(views[j].getModelID());
                if (virtualButton != null) {
                    FwHMI.logHMIServiceMain.log(10000000, 2032273, Integer.toHexString(modelID));
                    FwHMI.logHMIServiceMain.log(10000000, 2032261, views[j], virtualButton);
                    if (views[j] != null) {
                        if (views[j] instanceof VirtualButtonMultiModelImpl) {
                            ((VirtualButtonMultiModelImpl)views[j]).addModel(virtualButton);
                        }
                        else {
                            views[j].setModel(virtualButton);
                        }
                    }
                }
            }
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032274);
    }
    
    public void setLanguage(int n) {
        boolean bl;
        if (n < 0) {
            if ((n = -1 * n) > 1000) {
                n = 0;
            }
            bl = true;
        } else {
            bl = false;
        }
        logHMIServiceMain.log((int)10000000, (int)2032275, (long)((long)n), (long)((long)this.currentLanguage));
        logHMIServiceMain.log((int)10000000, (int)2032276, (boolean)bl);
        if (bl && this.currentLanguage == n) {
            logHMIServiceMain.log((int)10000000, (int)2032277);
            return;
        }
        this.currentLanguage = n;
        Enumeration enumeration = this.allHmiBundles.elements();
        I18NTarget i18NTarget;
        while (enumeration.hasMoreElements()) {
            HMIBundle[] hMIBundleArray = (HMIBundle[])(Object)enumeration.nextElement();
            for (int i = 0; i < this.hmiBundles.length; ++i) {
                HMIBundle hMIBundle = this.hmiBundles[i];
                if (hMIBundle != null && hMIBundle instanceof I18NTarget) {
                    i18NTarget = (I18NTarget)((Object)hMIBundle);
                    logHMIServiceMain.log((int)10000000, (int)2032278, (Object)i18NTarget);
                    i18NTarget.setLanguage((int)n);
                }
            }
        }
        if (bl) {
            Framework.getMessageDistributor().sendMessage((int)47);
        }
        if (!bl) {
            for (int i = 0; i < this.hmiApps.length; ++i) {
                HMIApplication hMIApplication = this.hmiApps[i];
                if (hMIApplication != null && hMIApplication instanceof I18NTarget) {
                    i18NTarget = (I18NTarget)((Object)hMIApplication);
                    logHMIServiceMain.log((int)10000000, (int)2032279, (Object)i18NTarget);
                    try {
                        i18NTarget.setLanguage((int)n);
                    }
                    catch (Exception exception) {
                        logHMIServiceMain.log((int)10000000, (int)2032280, (Object)exception.toString(), (Object)i18NTarget);
                    }
                }
            }
            if (this.sdsManagerHMIApplication instanceof I18NTarget) {
                ((I18NTarget)((Object)this.sdsManagerHMIApplication)).setLanguage((int)n);
            }
            Screen screen = this.currentConnectedScreens[1].screen;
            IRootWindow iRootWindow = this.rootWindows[1];
            if (screen != null) {
                logHMIServiceMain.log((int)10000000, (int)2032281);
                screen.disconnecting();
                screen.connected((boolean)false);
                if (iRootWindow != null) {
                    iRootWindow.repaint();
                }
            }
        }
    }
    
    private int getSystemLanguageCode() {
        return this.getLocaleIndex(Framework.getLanguageManager().getHMILanguage());
    }
    
    private int getLocaleIndex(final String s) {
        int n = 0;
        for (int i = 0; i < I18NTarget.LANGUAGES.length; ++i) {
            if (I18NTarget.LANGUAGES[i].getCode().equals(s)) {
                n = i;
                break;
            }
        }
        return n;
    }
    
    public void fireSMEvent(final int n, final int n2) {
        FwHMI.logATIPEvent.log(10000000, 2032282, n, n2);
        EventQueue.getEventSink().postEvent(new StateMachineEvent(this.rootWindows[0], 10201, n, n2));
    }
    
    public void fireSDSEvent(final int n, final int n2, final int n3) {
        FwHMI.logATIPEvent.log(10000000, 2032283, n, n2, n3);
        EventQueue.getEventSink().postEvent(new SDSEvent(this.rootWindows[0], 10701, n, n2, n3));
    }
    
    public void postModelUpdateEvent(final ModelUpdateEvent modelUpdateEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032284, modelUpdateEvent.getID());
        EventQueue.getEventSink().postEvent(modelUpdateEvent);
    }
    
    public ModelUpdateEvent getModelUpdateEvent() {
        FwHMI.logATIPEvent.log(10000000, 2032285);
        return this.eventFactory.getModelUpdateEvent();
    }
    
    public Object getImage(final String s, final int n, final int n2) {
        FwHMI.logHMIServiceMain.log(10000000, 2032286, s, n2);
        final Object loadHybridImage = HMITerminalRegistry.getTerminal(n).getImageLoader().loadHybridImage(s, true, n2);
        FwHMI.logHMIServiceMain.log(10000000, 2032287, loadHybridImage);
        return loadHybridImage;
    }
    
    public Object getImage(final int n, final int n2, final int n3) {
        return this.getImageImpl(n, n2, true, n3);
    }
    
    public Object getUncachedImage(final int n, final int n2, final int n3) {
        return this.getImageImpl(n, n2, false, n3);
    }
    
    private Object getImageImpl(final int n, final int n2, final boolean b, final int n3) {
        FwHMI.logHMIServiceMain.log(10000000, 2032288, n, n3, n / 10000);
        if (LogManager.logDebug) {
            System.out.println("LOG: getImage, ID = " + n + " Format = " + n3);
        }
        Object o = null;
        if (b) {
            o = HMITerminalRegistry.getTerminal(n2).getImageLoader().getHybridImageFromCache(n, n3);
        }
        if (o == null) {
            final HMIBundle hmiBundle = this.getHMIBundle(n);
            if (hmiBundle != null) {
                FwHMI.logHMIServiceMain.log(10000000, 2032289, hmiBundle);
                if (FwHMI.LOAD_FROM_FILE) {
                    final String imagePath = hmiBundle.getImagePath(n, n2);
                    if (imagePath != null) {
                        o = HMITerminalRegistry.getTerminal(n2).getImageLoader().loadHybridImage(n, imagePath, b, n3);
                    }
                    else {
                        o = HMITerminalRegistry.getTerminal(n2).getImageLoader().getHybridErrorImage();
                    }
                }
                else {
                    final InputStream imageInputStream = hmiBundle.getImageInputStream(n);
                    if (imageInputStream != null) {
                        o = HMITerminalRegistry.getTerminal(n2).getImageLoader().loadHybridImage(n, imageInputStream, b, n3);
                    }
                    else {
                        o = HMITerminalRegistry.getTerminal(n2).getImageLoader().getHybridErrorImage();
                    }
                }
            }
            else {
                FwHMI.logHMIServiceMain.log(10000000, 2032290, n);
                o = HMITerminalRegistry.getTerminal(n2).getImageLoader().getHybridErrorImage();
            }
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032287, o);
        return o;
    }
    
    public String getText(final int n) {
        FwHMI.logHMIServiceMain.log(10000000, 2032291, n, n / 10000);
        if (LogManager.logDebug) {
            System.out.println("LOG: getText, ID = " + n);
        }
        final HMIBundle hmiBundle = this.getHMIBundle(n);
        String text;
        if (hmiBundle != null) {
            FwHMI.logHMIServiceMain.log(10000000, 2032292, hmiBundle);
            text = hmiBundle.getText(n);
        }
        else {
            FwHMI.logHMIServiceMain.log(10000000, 2032293, n);
            text = "<ERROR>";
        }
        FwHMI.logHMIServiceMain.log(10000000, 2032294, n);
        FwHMI.logHMIServiceMain.log(10000000, 2032295, text);
        return text;
    }
    
    public void switchToDisplayContext(final int n, final int n2, final int n3, final int n4) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032296, n);
    }
    
    public IDisplayManager getDisplayManager() {
        return this.displayManager;
    }
    
    public void takeScreenshot(final int n, final String s) {
        this.displayManager.takeScreenshot(n, s);
    }
    
    public void showPopin(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032297, n2);
        if (EventQueue.isDispatchThread()) {
            this.showPopinImpl(n, n2);
        }
        else {
            try {
                EventQueue.invokeLater(new PopupRunnable(3, this, 0, n, n2));
            }
            catch (final Exception ex) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032298, ex);
            }
        }
    }
    
    private void showPopinImpl(final int n, final int n2) {
        final Screen screen = this.getScreen(n2);
        FwHMI.logHMIServiceHMI.log(10000000, 2032299, screen);
        if (screen != null) {
            if (!this.popins.contains(screen)) {
                this.popins.add(screen);
            }
            else {
                FwHMI.logHMIServiceHMI.log(100000, 2032300, screen);
            }
            if (!((PopinScreen)screen).isConnected()) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032301);
                screen.setTerminal(HMITerminalRegistry.getTerminal(n));
                final Screen screen2 = this.currentConnectedScreens[n].screen;
                final int id = this.currentConnectedScreens[n].id;
                this.connectScreen(0, screen, true);
                this.currentConnectedScreens[n].screen = screen2;
                this.currentConnectedScreens[n].id = id;
            }
            else {
                FwHMI.logHMIServiceHMI.log(10000000, 2032302);
            }
            AndroidAutoScreen.popinsChanged(this.currentConnectedScreens[n].screen);
            ((PopinScreen)screen).showPopin(FwHMI.popinListeners[n], true);
        }
    }
    
    public void removePopin(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032303, n2);
        if (EventQueue.isDispatchThread()) {
            this.removePopinImpl(n, n2);
        }
        else {
            try {
                EventQueue.invokeLater(new PopupRunnable(4, this, 0, n, n2));
            }
            catch (final Exception ex) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032304, ex);
            }
        }
    }
    
    private void removePopinImpl(final int n, final int n2) {
        final Screen screen = this.getScreen(n2);
        if (screen != null) {
            this.popins.remove(screen);
            ((PopinScreen)screen).hidePopin(FwHMI.popinListeners[n], true);
        }
    }
    
    static void removeAllPopins() {
        int n = 0;
        ArrayList arrayList = FwHMI.getHMIServiceImpl().popins;
        for (int i = arrayList.size() - 1; i >= 0; --i) {
            PopinScreen popinScreen = (PopinScreen)arrayList.get(i);
            if (popinScreen instanceof ScreenWidgetPopin && ((ScreenWidgetPopin)popinScreen).survivesScreenChange()) {
                continue;
            }
            arrayList.remove(i);
            popinScreen.hidePopin(popinListeners[n], true);
        }
    }
    
    public void removeAllPopins(final int n) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032305, n);
        if (EventQueue.isDispatchThread()) {
            removeAllPopins();
        }
        else {
            try {
                EventQueue.invokeLater(new PopupRunnable(6, this, n));
            }
            catch (final Exception ex) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032306, ex);
            }
        }
    }
    
    public void replacePopin(final int n, final int n2, final int n3) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032307, n2, n3);
        if (EventQueue.isDispatchThread()) {
            this.replacePopinImpl(n, n2, n3);
        }
        else {
            try {
                EventQueue.invokeLater(new PopupRunnable(5, this, 0, n, n2, n3));
            }
            catch (final Exception ex) {
                FwHMI.logHMIServiceHMI.log(10000000, 2032308, ex);
            }
        }
    }
    
    private void replacePopinImpl(int n, int n2, int n3) {
        Screen screen = this.getScreen(n2);
        Screen screen2 = this.getScreen(n3);
        if (screen != null && screen2 != null) {
            this.popins.remove(screen);
            ((PopinScreen)screen).hidePopin(popinListeners[n], false);
            Screen screen3 = this.currentConnectedScreens[n].screen;
            int n4 = this.currentConnectedScreens[n].id;
            this.disConnectScreen(n, screen);
            this.currentConnectedScreens[n].screen = screen3;
            this.currentConnectedScreens[n].id = n4;
            screen2.setTerminal(HMITerminalRegistry.getTerminal(n));
            screen3 = this.currentConnectedScreens[n].screen;
            n4 = this.currentConnectedScreens[n].id;
            this.connectScreen(0, screen2, true);
            this.currentConnectedScreens[n].screen = screen3;
            this.currentConnectedScreens[n].id = n4;
            ((PopinScreen)screen2).showPopin(popinListeners[n], false);
            this.popins.add(screen2);
        }
    }
    
    public void popinShowAnimationFinished(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032309, n2);
        final HMIApplication hmiApplication = this.getHMIApplication(n2);
        if (hmiApplication != null) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032310, n2);
            hmiApplication.popupVisible(n2);
        }
    }
    
    public void popinHideAnimationFinished(final int n, final int n2) {
        FwHMI.logHMIServiceHMI.log(10000000, 2032311, n2);
        final Screen screen = this.getScreen(n2);
        if (screen != null && !this.popins.contains(screen)) {
            final Screen screen2 = this.currentConnectedScreens[n].screen;
            final int id = this.currentConnectedScreens[n].id;
            this.disConnectScreen(n, screen);
            this.currentConnectedScreens[n].screen = screen2;
            this.currentConnectedScreens[n].id = id;
        }
        AndroidAutoScreen.popinsChanged(this.currentConnectedScreens[n].screen);
        final HMIApplication hmiApplication = this.getHMIApplication(n2);
        if (hmiApplication != null) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032312, n2);
            hmiApplication.popupRemoved(n2);
        }
    }
    
    public ILegalDisclaimer getLegalDisclaimer() {
        return this.legalDisclaimer;
    }
    
    private void initializeLegalDisclaimer() {
        if (this.legalDisclaimer == null) {
            final int sysConst = SysConst.getSysConst(29);
            if (sysConst == 1) {
                FwHMI.logDisclaimer.log(10000000, "FwHMI#initializeLegalDisclaimer() - initializing legal disclaimer for NAR");
                this.legalDisclaimer = new LegalDisclaimer(FwHMI.logDisclaimer);
            }
            else {
                FwHMI.logDisclaimer.log(10000000, "FwHMI#initializeLegalDisclaimer() - legal disclaimer not initialized for region: %1", sysConst);
            }
        }
        else {
            FwHMI.logDisclaimer.log(10000000, "FwHMI#initializeLegalDisclaimer() - legal disclaimer already active!");
        }
    }
    
    static {
        FwHMI.instance = null;
        FwHMI.animationListeners = new MyAnimationListener[4];
        modelledScreenAnimationTypesNone = new int[] { 25, 25 };
        modelledScreenAnimationTypesFishCanMove = new int[] { 20, 20 };
        final String property = System.getProperty("ImageRoot");
        if (property != null) {
            LOAD_FROM_FILE = true;
        }
        else {
            LOAD_FROM_FILE = false;
        }
        FwHMI.skinSet = false;
        FwHMI.popinListeners = new MyPopinListener[4];
    }





}
