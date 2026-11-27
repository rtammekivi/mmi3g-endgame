/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.IDisplayManager;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.fwhmi.DSIDisplayListener;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;
import org.dsi.ifc.displaymanagement.DSIDisplayManagementListener;
import org.dsi.ifc.displaymanagement.DisplayContext;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import org.dsi.ifc.base.DSIListener;

public class DisplayManager
implements ServiceTrackerCustomizer,
BundleActivator,
IDisplayManager {
    private static final int WAIT_FOR_CONTEXT_SWITCH = 500;
    private static int[] currentContexts = new int[4];
    BundleContext bc;
    LogChannel log;
    boolean started;
    boolean initialized;
    private ServiceTracker displayManagerTracker = null;
    private ServiceReference srDisplayManagement = null;
    private DSIDisplayManagement dsiDisplayManagement = null;
    private int bufferedContext = -1;
    private int bufferedTerm = -1;
    private DisplayContext[] dc;
    private DSIDisplayManagementListener dsiDisplayManagementListener;
    private ServiceRegistration srDSIDisplayManagementListener;
    private int activeContext = -1;

    private static void initializeDisplayableMapping() {
        IDisplayManager.displayableMapping[0] = 16;
        IDisplayManager.displayableMapping[1] = 17;
        IDisplayManager.displayableMapping[2] = 18;
        IDisplayManager.displayableMapping[3] = 19;
        IDisplayManager.displayableMapping[4] = 20;
        IDisplayManager.displayableMapping[5] = 21;
        IDisplayManager.displayableMapping[7] = 23;
        IDisplayManager.displayableMapping[8] = 25;
        IDisplayManager.displayableMapping[9] = 26;
        IDisplayManager.displayableMapping[10] = 27;
        IDisplayManager.displayableMapping[11] = 28;
        IDisplayManager.displayableMapping[12] = 22;
        IDisplayManager.displayableMapping[13] = 24;
    }

    private static void initializeCurrentContexts() {
        for (int i = 0; i < currentContexts.length; ++i) {
            DisplayManager.currentContexts[i] = -1;
        }
    }

    public DisplayManager() {
        this.log = Framework.getLogChannel("Fw.Display");
        this.started = false;
        this.initialized = false;
    }

    private final void startDSI() {
        if (!this.started) {
            this.log.log(1000000, 2032453);
            this.started = Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.displaymanagement.DSIDisplayManagement.class).getName(), 0);
            this.log.log(1000000, 2032454, (Object)(this.started ? "" : "not yet "));
        }
    }

    private final void initDSI() {
        if (!this.initialized) {
            if (this.dsiDisplayManagement != null) {
                this.dc = new DisplayContext[17];
                this.dc[0] = new DisplayContext(0, new int[]{16});
                this.dc[1] = new DisplayContext(1, new int[]{16, 19});
                this.dc[2] = new DisplayContext(2, new int[]{19});
                this.dc[3] = new DisplayContext(3, new int[]{16, 26});
                this.dc[4] = new DisplayContext(4, new int[]{26});
                this.dc[5] = new DisplayContext(5, new int[]{16, 25});
                this.dc[6] = new DisplayContext(6, new int[]{25});
                this.dc[7] = new DisplayContext(7, new int[]{16, 21, 19});
                this.dc[8] = new DisplayContext(8, new int[]{16, 22, 19});
                this.dc[9] = new DisplayContext(9, new int[]{16, 23, 19});
                this.dc[10] = new DisplayContext(10, new int[]{16, 20, 19});
                this.dc[15] = new DisplayContext(15, new int[]{16, 23, 20, 19});
                this.dc[11] = new DisplayContext(11, new int[]{16, 17});
                this.dc[12] = new DisplayContext(12, new int[]{16, 18});
                this.dc[13] = new DisplayContext(13, new int[]{16, 24, 19});
                this.dc[14] = new DisplayContext(14, new int[]{16, 0});
                this.dc[16] = new DisplayContext(16, new int[]{16, 21});
                try {
                    this.log.log(1000000, 2032455);
                    this.dsiDisplayManagement.declareContexts(this.dc);
                    this.initialized = true;
                    this.log.log(1000000, 2032456);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    this.log.log(1000, 2032457);
                }
                catch (DSIFatalException dSIFatalException) {
                    this.log.log(1000, 2032458);
                }
            } else {
                this.log.log(1000, 2032459);
            }
        }
    }

    private DisplayContext getContext(int n) {
        if (this.dc != null && this.dc.length > n) {
            return this.dc[n];
        }
        return null;
    }

    public int[] getDisplayables(int n) {
        DisplayContext displayContext = this.getContext(n);
        if (displayContext != null) {
            return displayContext.getDisplayableList();
        }
        this.log.log(10000, 2032460, (long)n);
        return null;
    }

    public synchronized void switchContext(final int bufferedContext, final int bufferedTerm) {
        try {
            if (this.dsiDisplayManagement != null && this.initialized) {
                this.log.log(1000000, 2032461, bufferedContext, bufferedTerm);
                if (bufferedTerm >= 0 && bufferedTerm < 4) {
                    if (DisplayManager.currentContexts[bufferedTerm] != bufferedContext) {
                        if (bufferedContext == 11) {
                            try {
                                this.log.log(10000000, "DisplayManager#switchContext waiting 100 ms before switching to context HMI/RVC");
                                this.wait(100L);
                            }
                            catch (final InterruptedException ex) {
                                this.log.log(10000, "DisplayManager#switchContext exception ocurred while delaying switch to context HMI/RVC");
                                ex.printStackTrace();
                            }
                        }
                        this.dsiDisplayManagement.switchContext(bufferedContext, bufferedTerm);
                        this.bufferedContext = -1;
                        this.bufferedTerm = -1;
                        DisplayManager.currentContexts[bufferedTerm] = bufferedContext;
                        try {
                            this.wait(500L);
                        }
                        catch (final InterruptedException ex2) {
                            this.log.log(1000000, 2032462, bufferedContext, bufferedTerm);
                            ex2.printStackTrace();
                        }
                        if (this.activeContext == DisplayManager.currentContexts[bufferedTerm]) {
                            this.log.log(1000000, 2032463, bufferedContext, bufferedTerm);
                        }
                        else {
                            this.log.log(10000, 2032464, bufferedContext, bufferedTerm, this.activeContext);
                            this.log.log(1000000, "Displaymanager#switchContext trying AGAIN to switch to context %1 on terminal %2 !!!", bufferedContext, bufferedTerm);
                            this.dsiDisplayManagement.switchContext(bufferedContext, bufferedTerm);
                        }
                    }
                    else {
                        this.log.log(1000000, 2032465, bufferedTerm, bufferedContext);
                    }
                }
                else {
                    this.log.log(1000000, 2032466, bufferedTerm);
                }
            }
            else {
                this.log.log(1000, 2032467);
                this.bufferedContext = bufferedContext;
                this.bufferedTerm = bufferedTerm;
            }
        }
        catch (final DSINonFatalException ex3) {
            this.log.log(1000, 2032468);
        }
        catch (final DSIFatalException ex4) {
            this.log.log(1000, 2032469);
        }
    }

    public void lockDisplay(int n) {
        this.log.log(1000000, 2032470, (long)n);
        try {
            if (this.dsiDisplayManagement != null && this.initialized) {
                this.dsiDisplayManagement.lockDisplay(n);
            } else {
                this.log.log(1000, 2032471);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.log.log(10000, 2032472, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.log.log(1000, 2032473, (Throwable)dSIFatalException);
        }
    }

    public void unlockDisplay(int n) {
        this.log.log(1000000, 2032474, (long)n);
        try {
            if (this.dsiDisplayManagement != null && this.initialized) {
                this.dsiDisplayManagement.unlockDisplay(n);
            } else {
                this.log.log(1000, 2032475);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.log.log(10000, 2032476, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.log.log(1000, 2032476, (Throwable)dSIFatalException);
        }
    }

    public int getCurrentContextID(int n) {
        if (n >= 0 && n < 4) {
            return currentContexts[n];
        }
        this.log.log(1000000, 2032477, (long)n);
        return -1;
    }

    public void setOpacity(int n, int n2, int n3) {
        try {
            this.log.log(10000000, 2032478, (long)n, (long)n3);
            this.dsiDisplayManagement.setOpacity(n, n2, n3);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.log.log(1000, 2032479);
        }
        catch (DSIFatalException dSIFatalException) {
            this.log.log(1000, 2032480);
        }
    }

    public void fadeToOpacity(int n, int n2, int n3, int n4) {
        try {
            if (this.dsiDisplayManagement != null && this.initialized) {
                this.log.log(10000000, 2032481, (long)n, (long)n3, (long)n4);
                this.dsiDisplayManagement.fadeToOpacity(n, n2, n3, n4);
            } else {
                this.log.log(1000, 2032467);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.log.log(1000, 2032482);
        }
        catch (DSIFatalException dSIFatalException) {
            this.log.log(1000, 2032483);
        }
    }

    public void takeScreenshot(int n, String string) {
        this.log.log(1000000, 2032484);
        try {
            if (this.dsiDisplayManagement != null && this.initialized) {
                this.dsiDisplayManagement.takeScreenshot(n, string);
            } else {
                this.log.log(1000, 2032467);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.log.log(10000, 2032485, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.log.log(1000, 2032485, (Throwable)dSIFatalException);
        }
    }

    public void setDisplayBrightness(int n, int n2) {
        try {
            if (this.dsiDisplayManagement != null && this.initialized) {
                this.log.log(10000000, 2032486, (long)n, (long)n2);
                this.dsiDisplayManagement.setDisplayBrightness(n, n2);
            } else {
                this.log.log(1000, 2032467);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.log.log(1000, 2032487);
        }
        catch (DSIFatalException dSIFatalException) {
            this.log.log(1000, 2032488);
        }
    }

    public Object addingService(ServiceReference serviceReference) {
        this.log.log(1000000, 2032489);
        this.srDisplayManagement = serviceReference;
        this.dsiDisplayManagement = (DSIDisplayManagement)this.bc.getService(serviceReference);
        this.initDSI();
        if (this.bufferedContext != -1 && this.bufferedTerm != -1) {
            this.switchContext(this.bufferedContext, this.bufferedTerm);
            this.log.log(1000000, 2032490, (long)this.bufferedContext, (long)this.bufferedTerm);
            this.bufferedContext = -1;
            this.bufferedTerm = -1;
        }
        return this.dsiDisplayManagement;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        this.bc.ungetService(serviceReference);
        this.srDisplayManagement = null;
        this.dsiDisplayManagement = null;
        this.initialized = false;
        this.started = false;
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        this.log.log(1000000, 2032491);
        this.bc = bundleContext;
        this.displayManagerTracker = new ServiceTracker(this.bc, (org.dsi.ifc.displaymanagement.DSIDisplayManagement.class).getName(), (ServiceTrackerCustomizer)this);
        this.displayManagerTracker.open();
        if (!this.started) {
            Hashtable hashtable = new Hashtable();
            hashtable.put("DEVICE_NAME", (org.dsi.ifc.displaymanagement.DSIDisplayManagementListener.class).getName());
            hashtable.put("DEVICE_INSTANCE", new Integer(0));
            this.dsiDisplayManagementListener = new DSIDisplayListener(this);
            this.srDSIDisplayManagementListener = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.dsiDisplayManagementListener, (Dictionary)hashtable);
            this.startDSI();
        }
    }

    public void start(BundleContext bundleContext) throws Exception {
        this.log.log(1000000, 2032492);
        if (!this.started) {
            this.startDSI();
            Hashtable hashtable = new Hashtable();
            hashtable.put("DEVICE_NAME", (org.dsi.ifc.displaymanagement.DSIDisplayManagementListener.class).getName());
            hashtable.put("DEVICE_INSTANCE", new Integer(0));
            this.dsiDisplayManagementListener = new DSIDisplayListener(this);
            this.srDSIDisplayManagementListener = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.dsiDisplayManagementListener, (Dictionary)hashtable);
        }
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.started = false;
        this.initialized = false;
        if (this.displayManagerTracker != null) {
            this.log.log(1000000, 2032493);
            this.displayManagerTracker.close();
            this.displayManagerTracker = null;
        }
        if (this.srDisplayManagement != null) {
            bundleContext.ungetService(this.srDisplayManagement);
            this.srDisplayManagement = null;
            this.dsiDisplayManagement = null;
        }
        if (this.srDSIDisplayManagementListener != null) {
            this.srDSIDisplayManagementListener.unregister();
            this.srDSIDisplayManagementListener = null;
        }
    }

    public void setPosition(int n, int n2, int n3, int n4) {
        try {
            if (this.dsiDisplayManagement != null && this.initialized) {
                this.log.log(10000000, 2032494, (long)n, (long)n3, (long)n4);
                this.dsiDisplayManagement.setPosition(n, n2, n3, n4);
            } else {
                this.log.log(1000, 2032495);
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.log.log(1000, 2032496, (long)n);
        }
        catch (DSIFatalException dSIFatalException) {
            this.log.log(1000, 2032497, (long)n);
        }
    }

    public synchronized void setActiveContext(int n) {
        this.activeContext = n;
        this.log.log(10000000, 2032498, (long)n);
        this.notifyAll();
    }

    static {
        DisplayManager.initializeDisplayableMapping();
        DisplayManager.initializeCurrentContexts();
    }
}

