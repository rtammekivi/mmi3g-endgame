/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.lang;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.swdl.CustomerUpdate;
import de.audi.tghu.lang.LanguageManager;
import de.audi.tghu.lang.LanguageManagerDiag;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class LanguageActivator
extends AbstractFrameworkActivator {
    private static LanguageActivator activator;
    private ServiceRegistration sregLangMgr = null;
    private ServiceRegistration sregLangMgrDiag = null;
    private ServiceTracker tracker = null;

    public LanguageActivator() {
        super("LangChange");
    }

    public static synchronized LanguageActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new LanguageActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized LanguageManager getService() throws Exception {
        LanguageActivator.getActivator();
        return LanguageManager.getInstance();
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.sregLangMgr = bundleContext.registerService((de.audi.tghu.lang.LanguageActivator.class).getName(), (Object)LanguageManager.getInstance(), null);
        this.sregLangMgrDiag = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new LanguageManagerDiag(), null);
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        this.initTracker();
        this.logTimestamp("After LastMode-Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.sregLangMgr != null) {
            this.sregLangMgr.unregister();
        }
        if (this.sregLangMgrDiag != null) {
            this.sregLangMgrDiag.unregister();
        }
        super.stop(bundleContext);
    }

    public Object getServiceInstance() {
        return LanguageManager.getInstance();
    }

    protected void initTracker() {
        this.tracker = new ServiceTracker(Framework.getBundleContext(), (de.audi.atip.swdl.CustomerUpdate.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                Object object = Framework.getBundleContext().getService(serviceReference);
                LanguageManager.getInstance().setCustomerUpdate((CustomerUpdate)object);
                return object;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                Framework.getBundleContext().ungetService(serviceReference);
                LanguageManager.getInstance().setCustomerUpdate(null);
            }
        });
        this.tracker.open();
    }

}

