// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.app;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.persistence.DSIPersistenceListener;
import java.util.Dictionary;
import java.util.Hashtable;
import de.audi.tghu.development.renderer.ScreenRenderer;
import de.audi.tghu.development.eis.EngineeringInfoService;
import de.audi.parser.ScreenParser;
import de.audi.tghu.development.manager.LogMan;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.model.HMIModel;
import org.osgi.framework.ServiceRegistration;
import org.osgi.framework.BundleContext;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.statemachine.ap.DevelopmentActionProxy;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.development.app.Logger;
import de.audi.tghu.development.app.RepaintThread;

public class DevelopmentApp implements HMIApplication, DevelopmentActionProxy
{
    public static final int DEVELOPMENT_MODULE_ID = 16;
    public static final int REPAINT_MODEL_ID = 161000;
    public static RangeModel repaintModel;
    protected Logger logger;
    private BundleContext eisBundleContext;
    private ServiceRegistration eisPersistenceServiceReg;
    private int osgiRegMode;
    
    public DevelopmentApp(final BundleContext eisBundleContext, final int osgiRegMode) {
        this.eisBundleContext = null;
        this.eisPersistenceServiceReg = null;
        this.osgiRegMode = -1;
        this.eisBundleContext = eisBundleContext;
        this.osgiRegMode = osgiRegMode;
        this.logger = Logger.getInstance();
        DevelopmentApp.repaintModel.setLimits(-1, 65535, 1);
    }
    
    public int getId() {
        return 16;
    }
    
    public Logger getLogger() {
        return this.logger;
    }
    
    public HMIModel getModel(final int n) {
        if (n == 161000) {
            return DevelopmentApp.repaintModel;
        }
        return null;
    }
    
    public HMIModel[] getModels() {
        return null;
    }
    
    public ButtonModelGUI getVirtualButton(final int n) {
        return null;
    }
    
    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }
    
    public void screenVisible(int n) {
        LogChannel logChannel = Framework.getLogChannel("AppDev");
        logChannel.log(1000000, "AppDevelopment visible called.");
        this.hmiActivated();
    }
    
    public void screenHidden(int n) {
        LogChannel logChannel = Framework.getLogChannel("AppDev");
        logChannel.log(1000000, "AppDevelopment hidden called.");
        this.hmiDeactivated();
    }
    
    public void popupVisible(final int n) {
    }
    
    public void popupHidden(final int n) {
    }
    
    public void popupRemoved(final int n) {
    }
    
    public void hmiActivated() {
        this.registerDSIPersistenceListener();
        final RepaintThread instance = RepaintThread.getInstance();
        if (instance != null) {
            if (!instance.isAlive()) {
                try {
                    instance.start();
                    LogMan.log("Repaint thread started.");
                }
                catch (final IllegalThreadStateException ex) {
                    LogMan.log("Repaint thread could not be started!");
                }
            }
            else {
                LogMan.log("Thread already started!");
            }
            LogMan.log("Repaint thread created.");
            LogChannel logChannel;
            (logChannel = Framework.getLogChannel("AppDev")).log(1000000, "AppDevelopment repaint-thread created.");
        }
        else {
            LogMan.log("No repaint thread to start!");
        }
        final Thread thread = new Thread(new Runnable() {
            public void run() {
                try {
                    ScreenParser screenParser = ScreenParser.getInstance();
                    screenParser.init();
                }
                catch (Exception exception) {
                    exception.printStackTrace();
                }
            }
        });
        thread.setDaemon(true);
        thread.setPriority(5);
        thread.start();
        LogMan.log("AppDevelopment parser thread created/started.");
        final LogChannel logChannel2;
        (logChannel2 = Framework.getLogChannel("AppDev")).log(1000000, "AppDevelopment parser-thread created.");
    }
    
    public void hmiDeactivated() {
        RepaintThread repaintThread = RepaintThread.getInstance();
        if (repaintThread != null) {
            repaintThread.killRepaintThread();
            LogChannel logChannel = Framework.getLogChannel("AppDev");
            logChannel.log(1000000, "AppDevelopment repaint-trhead terminated.");
        } else {
            LogMan.log("No repaint thread to kill!");
        }
        EngineeringInfoService.getInstance().clearAllListeners();
        EngineeringInfoService.getInstance().clearAllTimers();
    }
    
    public static void sendRepaintEvent(final int n) {
        ScreenRenderer.getInstance().invalidateLayer(n);
        DevelopmentApp.repaintModel.setValue(-1);
    }
    
    private void registerDSIPersistenceListener() {
        if (this.eisPersistenceServiceReg != null) {
            LogMan.log("Warning: EISPersistenceListener already registered.");
            return;
        }
        final Hashtable hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", DSIPersistenceListener.class.getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        if (this.osgiRegMode == 0) {
            this.eisPersistenceServiceReg = this.eisBundleContext.registerService(DSIPersistenceListener.class.getName(), EngineeringInfoService.getInstance().getPersistenceListener(), hashtable);
        }
        else {
            this.eisPersistenceServiceReg = this.eisBundleContext.registerService(DSIListener.class.getName(), EngineeringInfoService.getInstance().getPersistenceListener(), hashtable);
        }
    }
    
    static {
        DevelopmentApp.repaintModel = new RangeModel(161000);
    }
}
