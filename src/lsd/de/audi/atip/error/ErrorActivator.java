/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.error;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.error.ErrorManager;
import de.audi.atip.error.ErrorManagerDiag;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceRegistration;

public class ErrorActivator
extends AbstractFrameworkActivator {
    private static ErrorActivator activator;
    private ServiceRegistration sregErrorMgr = null;
    private ServiceRegistration errorManagerDiagReg = null;

    public ErrorActivator() {
        super("FwError");
    }

    public static synchronized ErrorActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new ErrorActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized ErrorManager getService() throws Exception {
        ErrorActivator.getActivator();
        return ErrorManager.getInstance();
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.sregErrorMgr = bundleContext.registerService((de.audi.atip.error.ErrorManager.class).getName(), (Object)ErrorManager.getInstance(), null);
        this.errorManagerDiagReg = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new ErrorManagerDiag(), null);
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.sregErrorMgr != null) {
            this.sregErrorMgr.unregister();
        }
        if (this.errorManagerDiagReg != null) {
            this.errorManagerDiagReg.unregister();
        }
        super.stop(bundleContext);
    }

    public Object getServiceInstance() {
        return ErrorManager.getInstance();
    }

}

