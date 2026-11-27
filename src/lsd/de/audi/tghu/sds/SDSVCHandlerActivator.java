/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sds;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.sds.SDSManagerActionProxyImpl;
import java.util.Dictionary;
import java.util.Hashtable;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceRegistration;

public class SDSVCHandlerActivator
extends AbstractFrameworkActivator {
    private static SDSVCHandlerActivator instance = null;
    static final String LOG_NAME = "Fw.SDS.VC";
    static final int MODULE_ID = 14;
    private static SDSManagerActionProxyImpl service;
    protected static LogChannel logSDSMain;
    private ServiceRegistration serviceRegistration;

    public static synchronized SDSVCHandlerActivator getActivator() throws Exception {
        if (instance == null) {
            instance = new SDSVCHandlerActivator();
            instance.startLastMode(Framework.getBundleContext());
        }
        return instance;
    }

    public SDSVCHandlerActivator() {
        super("SDSVCHandler");
    }

    public static synchronized SDSManagerActionProxyImpl getService() throws Exception {
        SDSVCHandlerActivator.getActivator();
        return service;
    }

    public Object getServiceInstance() {
        return service;
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        logSDSMain = Framework.getLogChannel(LOG_NAME);
        logSDSMain.log(10000000, 2032736);
        service = SDSManagerActionProxyImpl.getInstance(logSDSMain);
        Hashtable hashtable = new Hashtable();
        hashtable.put("moduleID", new Integer(14));
        this.serviceRegistration = bundleContext.registerService(new String[]{(de.audi.atip.statemachine.ActionProxy.class).getName()}, (Object)service, (Dictionary)hashtable);
        super.logTimestamp("After LastMode-Activator.");
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        logSDSMain.log(10000000, 2032737);
        super.logTimestamp("After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.serviceRegistration != null) {
            this.serviceRegistration.unregister();
            this.serviceRegistration = null;
        }
        super.stop(bundleContext);
    }

}

