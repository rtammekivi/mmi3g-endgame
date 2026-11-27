/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.iconrenderer;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.iconrenderer.IconRenderer;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.iconrenderer.DSIIconrenderer;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class IconRendererActivator
extends AbstractFrameworkActivator
implements ServiceTrackerCustomizer {
    private static IconRendererActivator activator;
    private ServiceRegistration sRegIconRendererListener;
    private ServiceRegistration sRegRenderingInfoProv;
    private ServiceTracker iconRendererTracker;
    private static LogChannel logCh;

    private IconRendererActivator() {
        super("IconRenderer");
    }

    public static synchronized IconRendererActivator getActivator() throws Exception {
        logCh.log(10000000, 2032567);
        if (activator == null) {
            logCh.log(10000000, 2032568);
            activator = new IconRendererActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized RenderingInfoProvider getService() throws Exception {
        logCh.log(10000000, 2032569);
        return IconRenderer.getInstance();
    }

    public void start(BundleContext bundleContext) throws Exception {
        logCh.log(10000000, 2032570);
        super.start(bundleContext);
        this.registerServices();
        this.initTrackers();
    }

    private void registerServices() {
        logCh.log(10000000, 2032571);
        Hashtable hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.iconrenderer.DSIIconrendererListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegIconRendererListener = this.bc.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)IconRenderer.getInstance(), (Dictionary)hashtable);
    }

    private void initTrackers() {
        logCh.log(10000000, 2032572);
        this.iconRendererTracker = new ServiceTracker(this.bc, (org.dsi.ifc.iconrenderer.DSIIconrenderer.class).getName(), (ServiceTrackerCustomizer)this);
        this.iconRendererTracker.open();
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        logCh.log(10000000, 2032573);
        super.startLastMode(bundleContext);
    }

    public void stop(BundleContext bundleContext) throws Exception {
        logCh.log(10000000, 2032574);
        if (this.sRegIconRendererListener != null) {
            this.sRegIconRendererListener.unregister();
        }
        if (this.sRegRenderingInfoProv != null) {
            this.sRegRenderingInfoProv.unregister();
        }
        super.stop(bundleContext);
    }

    public Object getServiceInstance() {
        logCh.log(10000000, 2032575);
        return IconRenderer.getInstance();
    }

    private void addIconRendererService(ServiceReference serviceReference) {
        logCh.log(10000000, 2032576);
        DSIIconrenderer dSIIconrenderer = (DSIIconrenderer)this.bc.getService(serviceReference);
        if (System.getProperty("UseIconExtractor") != null) {
            ((IconRenderer)IconRenderer.getInstance()).setDSIIconrenderer(dSIIconrenderer);
        }
        Hashtable hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (de.audi.atip.interapp.icon.RenderingInfoProvider.class).getName());
        logCh.log(10000000, 2032577);
        this.sRegRenderingInfoProv = this.bc.registerService((de.audi.atip.interapp.icon.RenderingInfoProvider.class).getName(), (Object)IconRenderer.getInstance(), (Dictionary)hashtable);
    }

    public Object addingService(ServiceReference serviceReference) {
        logCh.log(10000000, 2032578);
        String string = (String)serviceReference.getProperty("DEVICE_NAME");
        if (string == null) {
            return null;
        }
        if (string.equals((org.dsi.ifc.iconrenderer.DSIIconrenderer.class).getName())) {
            this.addIconRendererService(serviceReference);
        }
        return string;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
        logCh.log(10000000, 2032579);
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        logCh.log(10000000, 2032580);
        String string = (String)object;
        if (string.equals((org.dsi.ifc.iconrenderer.DSIIconrenderer.class).getName())) {
            this.bc.ungetService(serviceReference);
        }
    }

    static {
        logCh = Framework.getLogChannel("Fw.IconRenderer");
    }
}

