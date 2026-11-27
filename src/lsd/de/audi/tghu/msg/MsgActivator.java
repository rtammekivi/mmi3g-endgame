/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.msg;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.msg.MessageListener;
import de.audi.tghu.msg.MessageDistributorImpl;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class MsgActivator
extends AbstractFrameworkActivator {
    private static MessageDistributorImpl distributor;
    private static MsgActivator activator;
    ServiceTracker tracker;

    public MsgActivator() {
        super("FwMsg");
    }

    public static synchronized MsgActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new MsgActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized MessageDistributorImpl getService() throws Exception {
        return (MessageDistributorImpl)MsgActivator.getActivator().getServiceInstance();
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        distributor = MessageDistributorImpl.getInstance();
        this.initTracker();
        this.logTimestamp("After LastMode-Activator");
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("After Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.tracker.close();
        this.tracker = null;
        distributor.deinit();
        distributor = null;
        super.stop(bundleContext);
    }

    private void initTracker() {
        this.tracker = new ServiceTracker(this.bc, (de.audi.atip.msg.MessageListener.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                distributor.addListener((MessageListener)MsgActivator.this.bc.getService(serviceReference));
                return serviceReference;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                distributor.removeListener((MessageListener)MsgActivator.this.bc.getService(serviceReference));
            }
        });
        this.tracker.open();
    }

    public Object getServiceInstance() {
        return distributor;
    }

    static {
        activator = null;
    }
}

