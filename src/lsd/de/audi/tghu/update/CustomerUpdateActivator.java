/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.update;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.error.ErrorManager;
import de.audi.atip.swdl.CustomerUpdate;
import de.audi.tghu.update.CustomerUpdateDiag;
import de.audi.tghu.update.CustomerUpdateManager;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class CustomerUpdateActivator
extends AbstractFrameworkActivator {
    private static CustomerUpdateActivator activator;
    private ServiceRegistration sregCustUpdateMgr = null;
    private ServiceRegistration sregCustUpdateMgrDiag = null;
    private ServiceTracker tracker = null;

    public CustomerUpdateActivator() {
        super("CustomerUpdate");
    }

    public static synchronized CustomerUpdateActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new CustomerUpdateActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized CustomerUpdateManager getService() throws Exception {
        CustomerUpdateActivator.getActivator();
        return CustomerUpdateManager.getInstance();
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.sregCustUpdateMgr = bundleContext.registerService((de.audi.tghu.update.CustomerUpdateActivator.class).getName(), (Object)ErrorManager.getInstance(), null);
        this.sregCustUpdateMgrDiag = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new CustomerUpdateDiag(), null);
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        this.initTracker();
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.sregCustUpdateMgr != null) {
            this.sregCustUpdateMgr.unregister();
        }
        if (this.sregCustUpdateMgrDiag != null) {
            this.sregCustUpdateMgrDiag.unregister();
        }
        super.stop(bundleContext);
    }

    public Object getServiceInstance() {
        return CustomerUpdateManager.getInstance();
    }

    protected void initTracker() {
        this.tracker = new ServiceTracker(Framework.getBundleContext(), (de.audi.atip.swdl.CustomerUpdate.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                Object object = Framework.getBundleContext().getService(serviceReference);
                CustomerUpdateManager.getInstance().setCustomerUpdate((CustomerUpdate)object);
                return object;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                Framework.getBundleContext().ungetService(serviceReference);
                CustomerUpdateManager.getInstance().setCustomerUpdate(null);
            }
        });
        this.tracker.open();
    }

}

