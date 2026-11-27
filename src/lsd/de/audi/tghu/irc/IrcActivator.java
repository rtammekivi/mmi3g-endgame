/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.irc;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.error.ErrorActivator;
import de.audi.atip.irc.InfotainmentRecorder;
import de.audi.tghu.irc.InfotainmentrecorderImpl;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class IrcActivator
extends AbstractFrameworkActivator {
    private static IrcActivator activator = null;
    private static BundleContext bundleContext;
    private ServiceTracker dsiTracker;

    public IrcActivator() {
        super("IrcActivator");
    }

    public static synchronized IrcActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new IrcActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized InfotainmentRecorder getService() throws Exception {
        ErrorActivator.getActivator();
        return InfotainmentrecorderImpl.getInstance();
    }

    public Object getServiceInstance() {
        return InfotainmentrecorderImpl.getInstance();
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("After Activator");
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        IrcActivator.bundleContext = bundleContext;
        InfotainmentrecorderImpl.getInstance();
        this.initTracker();
        this.logTimestamp("After LastMode-Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        super.stop(bundleContext);
    }

    protected void initTracker() {
        this.dsiTracker = new ServiceTracker(bundleContext, (org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                return serviceReference;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
            }
        });
        this.dsiTracker.open();
    }

}

