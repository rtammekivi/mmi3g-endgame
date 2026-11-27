/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.diag;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.error.ErrorActivator;
import de.audi.tghu.diag.DiagnosisApp;
import de.audi.tghu.diag.DiagnosisSwDiagGateway;
import java.util.Dictionary;
import java.util.Properties;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribsListener;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class DiagnosisActivator
extends AbstractFrameworkActivator {
    private static DiagnosisActivator activator = null;
    private static BundleContext bundleContext;
    private static ServiceRegistration sRegDiag;
    private static ServiceRegistration sRegSwDiagProxy;
    private ServiceTracker dsiTracker;

    public DiagnosisActivator() {
        super("FwDiag");
    }

    public static synchronized DiagnosisActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new DiagnosisActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized DiagnosisApp getService() throws Exception {
        ErrorActivator.getActivator();
        return DiagnosisApp.getInstance();
    }

    public Object getServiceInstance() {
        return DiagnosisApp.getInstance();
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("After Activator");
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        DiagnosisActivator.bundleContext = bundleContext;
        Properties properties = new Properties();
        properties.put("DEVICE_NAME", (org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribsListener.class).getName());
        properties.put("DEVICE_INSTANCE", new Integer(0));
        sRegDiag = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)DiagnosisApp.getInstance().getDsiHandler(), (Dictionary)properties);
        this.initTracker();
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs.class).getName(), 0);
        sRegSwDiagProxy = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new DiagnosisSwDiagGateway(), null);
        this.logTimestamp("After LastMode-Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (sRegDiag != null) {
            sRegDiag.unregister();
            sRegDiag = null;
        }
        if (sRegSwDiagProxy != null) {
            sRegSwDiagProxy.unregister();
            sRegSwDiagProxy = null;
        }
        super.stop(bundleContext);
    }

    protected void initTracker() {
        this.dsiTracker = new ServiceTracker(bundleContext, (org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                DiagnosisApp.getInstance().setDiagnosisDSI((DSIDiagHMIAttribs)DiagnosisActivator.this.bc.getService(serviceReference));
                return serviceReference;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                DiagnosisApp.getInstance().setDiagnosisDSI(null);
            }
        });
        this.dsiTracker.open();
    }

    static void registerDSIListener(DSIListener dSIListener) {
        if (dSIListener == null) {
            return;
        }
        if (!(dSIListener instanceof DSIDiagHMIAttribsListener)) {
            System.err.println("Diag: wrong listener instance");
            return;
        }
        Properties properties = new Properties();
        properties.put("DEVICE_NAME", (org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribsListener.class).getName());
        properties.put("DEVICE_INSTANCE", new Integer(0));
        sRegDiag = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)dSIListener, (Dictionary)properties);
    }

}

