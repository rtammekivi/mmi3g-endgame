/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwkbd;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.fwkbd.FwKbdDSI;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.keypanel.DSIKeyPanel;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class KbdActivator
extends AbstractFrameworkActivator
implements HMIApplication {
    private static final int MODULE_ID = 12;
    private static KbdActivator activator = null;
    private ServiceRegistration serviceRegistration;
    private ServiceRegistration serviceRegistrationPwr;
    protected static LogChannel logFwKbdHmi;
    protected static LogChannel logFwKbdMain;
    protected static LogChannel logdefault;
    private ServiceTracker dsiKeyPanelTracker;
    private DSIKeyPanel dsiKeyPanel;
    private FwKbdDSI fwKbdDSI;

    public static synchronized KbdActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new KbdActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized KbdService getService() throws Exception {
        return (KbdService)KbdActivator.getActivator().getServiceInstance();
    }

    private KbdActivator() {
        super("FwKbd");
    }

    public Object getServiceInstance() {
        return this.fwKbdDSI;
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        logFwKbdHmi = Framework.getLogChannel("Fw.Kbd.HMI");
        logFwKbdMain = Framework.getLogChannel("Fw.Kbd.Main");
        logdefault = Framework.getLogChannel("Fw.default");
        logFwKbdMain.log(10000000, 2032519);
        this.fwKbdDSI = FwKbdDSI.getInstance();
        this.logTimestamp("After LastMode-Activator.");
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.serviceRegistrationPwr = bundleContext.registerService((de.audi.atip.power.PowerEventListener.class).getName(), (Object)this.fwKbdDSI, null);
        this.dsiKeyPanelTracker = new ServiceTracker(bundleContext, (org.dsi.ifc.keypanel.DSIKeyPanel.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                Object object = null;
                logFwKbdMain.log(10000000, 2032520, object);
                Object object2 = serviceReference.getProperty("DEVICE_NAME");
                logFwKbdMain.log(10000000, 2032521, object2);
                Object object3 = serviceReference.getProperty("DEVICE_INSTANCE");
                logFwKbdMain.log(10000000, 2032522, object3);
                if (object2 != null) {
                    if (((String)object2).equals((org.dsi.ifc.keypanel.DSIKeyPanel.class).getName())) {
                        object = KbdActivator.this.bc.getService(serviceReference);
                        KbdActivator.this.dsiKeyPanel = (DSIKeyPanel)object;
                        KbdActivator.this.fwKbdDSI.setDSIKeyPanel(KbdActivator.this.dsiKeyPanel);
                        if (!Framework.getStartupManager().isDownloadActive()) {
                            KbdActivator.this.fwKbdDSI.setHKIlluminationExclusive(Framework.getStartupManager().getLastmode(), true);
                        }
                        return object;
                    }
                } else {
                    logFwKbdMain.log(10000000, 2032523);
                }
                return null;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
                logFwKbdMain.log(10000000, 2032524, object);
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                logFwKbdMain.log(10000000, 2032525, object);
                Object object2 = serviceReference.getProperty("DEVICE_NAME");
                logFwKbdMain.log(10000000, 2032526, object2);
                Object object3 = serviceReference.getProperty("DEVICE_INSTANCE");
                logFwKbdMain.log(10000000, 2032527, object3);
                if (object2 != null) {
                    if (((String)object2).equals((org.dsi.ifc.keypanel.DSIKeyPanel.class).getName())) {
                        KbdActivator.this.dsiKeyPanel = null;
                        KbdActivator.this.fwKbdDSI.setDSIKeyPanel(null);
                    }
                } else {
                    logFwKbdMain.log(10000000, 2032528);
                }
            }
        });
        this.dsiKeyPanelTracker.open();
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", "FwKbd");
        hashtable.put("ModuleID", new Integer(12));
        this.serviceRegistration = bundleContext.registerService((de.audi.atip.hmi.HMIApplication.class).getName(), (Object)this, (Dictionary)hashtable);
        logFwKbdMain.log(10000000, 2032529);
        this.logTimestamp("After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.dsiKeyPanelTracker.close();
        if (this.serviceRegistration != null) {
            this.serviceRegistration.unregister();
            this.serviceRegistration = null;
        }
        if (this.serviceRegistrationPwr != null) {
            this.serviceRegistrationPwr.unregister();
            this.serviceRegistrationPwr = null;
        }
        Framework.getLogChannelFactory().deleteChannel("FwKbd.HMI");
        Framework.getLogChannelFactory().deleteChannel("FwKbd.Main");
        super.stop(bundleContext);
    }

    public int getId() {
        return 12;
    }

    public HMIModel getModel(int n) {
        return null;
    }

    public HMIModel[] getModels() {
        return null;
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

}

