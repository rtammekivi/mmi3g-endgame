/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.tghu.combi.app.CombiAppConnector;
import de.audi.tghu.combi.app.CombiDiag;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.CombiListener;
import de.audi.tghu.combi.app.CombiWidgetConnector;
import de.audi.tghu.combi.app.Logger;
import java.util.Dictionary;
import java.util.Properties;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.datadisplay.DSIDataDisplay;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class CombiActivator
extends AbstractActivator
implements ServiceTrackerCustomizer {
    private CombiDriver combiDriver;
    private ServiceRegistration sRegDSICombiListener;
    private ServiceTracker dsiTracker;
    private ServiceRegistration sRegCombiWidgetConnector;
    private ServiceRegistration sRegCombiAppConnector;
    private ServiceRegistration sRegSwDiagProxy;
    private ServiceRegistration sRegActionProxy;
    private boolean servicesRegistered = false;

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("Before Activator.");
        this.initLogMessages(19);
        this.combiDriver = CombiDriver.getInstance();
        CombiListener.getInstance().setActivator(this);
        Properties properties = new Properties();
        properties.put("DEVICE_NAME", (org.dsi.ifc.datadisplay.DSIDataDisplayListener.class).getName());
        properties.put("DEVICE_INSTANCE", new Integer(0));
        properties.put("moduleID", new Integer(19));
        Logger.getInstance().COMBI_DSI.log(10000000, 1245212);
        this.sRegDSICombiListener = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)CombiListener.getInstance(), (Dictionary)properties);
        Logger.getInstance().COMBI_DSI.log(10000000, 1245213);
        this.sRegActionProxy = bundleContext.registerService((de.audi.atip.statemachine.ap.CombiActionProxy.class).getName(), (Object)CombiAppConnector.getInstance(), (Dictionary)properties);
        Logger.getInstance().COMBI_DSI.log(10000000, 1245214);
        this.sRegSwDiagProxy = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new CombiDiag(), null);
        Logger.getInstance().COMBI_DSI.log(10000000, 1245215, (Object)(org.dsi.ifc.datadisplay.DSIDataDisplay.class).getName());
        this.dsiTracker = new ServiceTracker(bundleContext, (org.dsi.ifc.datadisplay.DSIDataDisplay.class).getName(), (ServiceTrackerCustomizer)this);
        this.dsiTracker.open();
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.datadisplay.DSIDataDisplay.class).getName(), 0);
        this.logTimestamp("After Activator.");
    }

    public void registerProvidedServices() {
        if (!this.servicesRegistered) {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245216);
            this.sRegCombiWidgetConnector = this.bundleContext.registerService((de.audi.atip.hmi.combi.CombiConnector.class).getName(), (Object)CombiWidgetConnector.getInstance(), null);
            Logger.getInstance().COMBI_DSI.log(10000000, 1245217);
            this.sRegCombiAppConnector = this.bundleContext.registerService((de.audi.atip.interapp.CombiService.class).getName(), (Object)CombiAppConnector.getInstance(), null);
            this.servicesRegistered = true;
        }
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.dsiTracker != null) {
            this.dsiTracker.close();
            this.dsiTracker = null;
        }
        if (this.sRegSwDiagProxy != null) {
            this.sRegSwDiagProxy.unregister();
            this.sRegSwDiagProxy = null;
        }
        if (this.sRegDSICombiListener != null) {
            this.sRegDSICombiListener.unregister();
            this.sRegDSICombiListener = null;
        }
        if (this.sRegCombiWidgetConnector != null) {
            this.sRegCombiWidgetConnector.unregister();
            this.sRegCombiWidgetConnector = null;
        }
        if (this.sRegCombiAppConnector != null) {
            this.sRegCombiAppConnector.unregister();
            this.sRegCombiAppConnector = null;
        }
        if (this.sRegActionProxy != null) {
            this.sRegActionProxy.unregister();
            this.sRegActionProxy = null;
        }
        this.combiDriver.getLogger().deleteChannels();
        super.stop(bundleContext);
    }

    public Object getServiceInstance() {
        return CombiDriver.getInstance();
    }

    public Object addingService(ServiceReference serviceReference) {
        Object object = serviceReference.getProperty("DEVICE_NAME");
        if (object.equals((org.dsi.ifc.datadisplay.DSIDataDisplay.class).getName())) {
            DSIDataDisplay dSIDataDisplay = (DSIDataDisplay)this.bundleContext.getService(serviceReference);
            CombiDriver.getInstance().setDSI(dSIDataDisplay);
            short[] sArray = new short[]{2, 6, 4, 3, 7, 5, 1};
            try {
                dSIDataDisplay.setNotification(sArray, (DSIListener)CombiListener.getInstance());
            }
            catch (Exception exception) {
                Logger.getInstance().COMBI_DSI.log(10000000, "[CombiActivator#addingService] %1", (Object)exception.getMessage());
            }
            return dSIDataDisplay;
        }
        return null;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        Object object2 = serviceReference.getProperty("DEVICE_NAME");
        if (object2.equals((org.dsi.ifc.datadisplay.DSIDataDisplay.class).getName())) {
            CombiDriver.getInstance().deregisterDSIs();
            this.bundleContext.ungetService(serviceReference);
        }
    }

}

