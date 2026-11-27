/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.jdsi;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.jdsi.JDSIManager;
import org.dsi.ifc.admin.JDSIAdmin;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;

public class JDSIActivator
extends AbstractFrameworkActivator {
    private static final String LOG_CH_JDSIACTIVATOR = "Fw.JDSI.DSI";
    private static JDSIActivator activator = null;
    private static JDSIManager service = null;
    private LogChannel logJDSIManager = null;
    private JDSIAdmin jdsiAdmin = null;
    private ServiceReference jdsiAdminReference = null;

    private JDSIActivator() {
        super("JDSIAdmin");
        this.logJDSIManager = Framework.getLogChannel("Fw.JDSI.DSI");
    }

    public static synchronized JDSIActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new JDSIActivator();
            activator.startLastMode(Framework.getBundleContext());
            service = JDSIManager.getInstance();
        }
        return activator;
    }

    public static synchronized JDSIManager getService() throws Exception {
        JDSIActivator.getActivator();
        return service;
    }

    public Object getServiceInstance() {
        return service;
    }

    public synchronized void initDSI() {
        if (this.jdsiAdmin == null) {
            this.jdsiAdminReference = this.bc.getServiceReference((org.dsi.ifc.admin.JDSIAdmin.class).getName());
            if (this.jdsiAdminReference != null) {
                this.jdsiAdmin = (JDSIAdmin)this.bc.getService(this.jdsiAdminReference);
                service.setJDSIAdmin(this.jdsiAdmin);
            } else {
                this.logJDSIManager.log(100000, 2032591);
            }
        }
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("After Activator");
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        this.logTimestamp("After LastMode-Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.logTimestamp("Shutdown started ... ");
        if (this.jdsiAdmin != null) {
            this.jdsiAdmin = null;
        }
        if (this.jdsiAdminReference != null) {
            this.bc.ungetService(this.jdsiAdminReference);
            this.jdsiAdminReference = null;
        }
        super.stop(bundleContext);
    }

}

