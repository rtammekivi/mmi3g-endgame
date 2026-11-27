// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.app;

import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.hmi.HMIApplication;
import org.dsi.ifc.base.DSIBase;
import de.audi.tghu.development.manager.LogMan;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.persistence.DSIPersistence;
import de.audi.tghu.development.eis.EngineeringInfoService;
import de.audi.tghu.sim.persistence.FakePersistence;
import org.osgi.framework.BundleContext;
import org.dsi.ifc.admin.JDSIAdmin;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import de.audi.atip.base.AbstractActivator;

public class AppActivator extends AbstractActivator implements ServiceTrackerCustomizer
{
    private static final String PROPERTY_KEY_DSI_REGMODE = "de.audi.tghu.engineering.dsi_regmode";
    static final int DSIREGMODE_CLASSIC = 0;
    static final int DSIREGMODE_NEW = 1;
    private static final String[] DEVELOPMENT_SVC = new String[] { HMIApplication.class.getName(), ActionProxy.class.getName() };
    private DevelopmentApp developmentApp;
    private ServiceRegistration developmentSvcReg;
    private ServiceTracker dsiServiceTracker;
    private ServiceTracker dsiAdminTracker;
    private ServiceReference dsiAdminRef;
    private ServiceReference dsiPersistenceRef;
    private JDSIAdmin dsiAdmin;
    
    public AppActivator() {
        this.dsiAdmin = null;
    }
    
    public void start(final BundleContext bundleContext) throws Exception {
        try {
            super.start(bundleContext);
            this.logTimestamp("before Activator");
            String string = System.getProperty("de.audi.tghu.engineering.dsi_regmode", "new");
            final int n = string.equalsIgnoreCase("classic") ? 0 : 1;
            Logger.getInstance().main.log(1000000, "AppDevelopment Activator: dsi registration mode = " + n);
            final FakePersistence fakePersistence = new FakePersistence();
            EngineeringInfoService.getInstance().setFakePersistence(fakePersistence);
            fakePersistence.initialize(bundleContext);
            this.developmentApp = new DevelopmentApp(bundleContext, n);
            Hashtable hashtable = new Hashtable();
            hashtable.put("moduleID", new Integer(this.developmentApp.getId()));
            hashtable.put("applicationName", "Development");
            this.developmentSvcReg = super.bundleContext.registerService(AppActivator.DEVELOPMENT_SVC, this.developmentApp, hashtable);
            if (n == 0) {
                this.dsiServiceTracker = new ServiceTracker(bundleContext, DSIBase.class.getName(), this);
            }
            else {
                this.dsiServiceTracker = new ServiceTracker(bundleContext, DSIPersistence.class.getName(), this);
            }
            this.dsiServiceTracker.open();
            this.dsiAdminTracker = new ServiceTracker(bundleContext, JDSIAdmin.class.getName(), new ServiceTrackerCustomizer() {
                public Object addingService(final ServiceReference serviceReference) {
                    AppActivator.this.dsiAdminRef = serviceReference;
                    if (serviceReference != null) {
                        AppActivator.this.dsiAdmin = (JDSIAdmin)AppActivator.this.bundleContext.getService(serviceReference);
                        try {
                            AppActivator.this.dsiAdmin.startService(DSIPersistence.class.getName(), 0);
                        }
                        catch (final Throwable t) {
                            Logger.getInstance().main.log(100000, "AppDevelopment Activator: failed to start persistence service, reason: " + t.getMessage());
                        }
                        return AppActivator.this.dsiAdmin;
                    }
                    return null;
                }
                
                public void modifiedService(final ServiceReference serviceReference, final Object o) {
                    if (serviceReference == AppActivator.this.dsiAdminRef) {
                        AppActivator.this.dsiAdmin = null;
                    }
                }
                
                public void removedService(final ServiceReference serviceReference, final Object o) {
                    if (serviceReference == AppActivator.this.dsiAdminRef) {
                        AppActivator.this.dsiAdmin = null;
                    }
                }
            });
            this.dsiAdminTracker.open();
            LogMan.log("AppDevelopment initialized.");
            this.logTimestamp("after Activator");
        }
        catch (final Exception ex) {
            ex.printStackTrace();
            throw ex;
        }
    }
    
    public void stop(final BundleContext bundleContext) throws Exception {
        this.dsiAdminTracker.close();
        this.dsiServiceTracker.close();
        this.dsiAdminTracker = null;
        this.dsiServiceTracker = null;
        if (this.dsiAdminRef != null) {
            bundleContext.ungetService(this.dsiAdminRef);
            this.dsiAdminRef = null;
        }
        this.dsiAdmin = null;
        EngineeringInfoService.getInstance().setPersistence(null);
        EngineeringInfoService.getInstance().setFakePersistence(null);
        if (this.dsiPersistenceRef != null) {
            bundleContext.ungetService(this.dsiPersistenceRef);
            this.dsiPersistenceRef = null;
        }
        this.developmentSvcReg.unregister();
        this.developmentSvcReg = null;
        this.developmentApp = null;
        super.stop(bundleContext);
    }
    
    public Object addingService(final ServiceReference dsiPersistenceRef) {
        final String s = (String)dsiPersistenceRef.getProperty("DEVICE_NAME");
        if (s == null) {
            this.developmentApp.getLogger().dsi.log(10000000, "no deviceName specified for DSI Service");
            return null;
        }
        if (s.equals(DSIPersistence.class.getName() + "[FakePer]")) {
            try {
                final DSIBase dsiBase = (DSIBase)super.bundleContext.getService(dsiPersistenceRef);
                EngineeringInfoService.getInstance().setFakePersistence((DSIPersistence)dsiBase);
                return dsiBase;
            }
            catch (final ClassCastException ex) {
                super.bundleContext.ungetService(dsiPersistenceRef);
                this.developmentApp.getLogger().dsi.log(10000000, "deviceName does not match DSI Service");
                return null;
            }
        }
        if (s.equals(DSIPersistence.class.getName())) {
            Logger.getInstance().main.log(1000000, "AppDevelopment Activator: H/B DSIPersistence found!");
            try {
                this.dsiPersistenceRef = dsiPersistenceRef;
                final DSIBase dsiBase2 = (DSIBase)super.bundleContext.getService(dsiPersistenceRef);
                EngineeringInfoService.getInstance().setPersistence((DSIPersistence)dsiBase2);
                return dsiBase2;
            }
            catch (final ClassCastException ex2) {
                super.bundleContext.ungetService(dsiPersistenceRef);
                this.developmentApp.getLogger().dsi.log(10000000, "deviceName does not match DSI Service");
                return null;
            }
        }
        return null;
    }
    
    public void modifiedService(final ServiceReference serviceReference, final Object o) {
        final String s = (String)serviceReference.getProperty("DEVICE_NAME");
        if (s == null) {
            this.developmentApp.getLogger().dsi.log(10000000, "no deviceName specified for DSI Service");
            return;
        }
        if (s.equals(DSIPersistence.class.getName() + "[FakePer]")) {
            EngineeringInfoService.getInstance().setFakePersistence((DSIPersistence)o);
            super.bundleContext.ungetService(serviceReference);
        }
        else if (s.equals(DSIPersistence.class.getName())) {
            EngineeringInfoService.getInstance().setPersistence((DSIPersistence)o);
            super.bundleContext.ungetService(serviceReference);
        }
        else {
            super.bundleContext.ungetService(serviceReference);
        }
    }
    
    public void removedService(final ServiceReference serviceReference, final Object o) {
        final String s = (String)serviceReference.getProperty("DEVICE_NAME");
        if (s == null) {
            this.developmentApp.getLogger().dsi.log(10000000, "no deviceName specified for DSI Service");
            return;
        }
        if (s.equals(DSIPersistence.class.getName() + "[FakePer]")) {
            EngineeringInfoService.getInstance().setFakePersistence(null);
            super.bundleContext.ungetService(serviceReference);
        }
        else if (s.equals(DSIPersistence.class.getName())) {
            EngineeringInfoService.getInstance().setPersistence(null);
            this.dsiPersistenceRef = null;
            super.bundleContext.ungetService(serviceReference);
        }
        else {
            super.bundleContext.ungetService(serviceReference);
        }
    }
}
