/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HWGManager;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public abstract class WidgetsActivator
extends AbstractActivator {
    private static final boolean DEBUG = false;
    private KbdService kbdService;
    private SDSService sdsService;
    private ServiceTracker kbdServiceTracker;
    private ServiceTracker sdsServiceTracker;
    private ServiceTracker hmiServiceTracker;

    public void start(BundleContext bundleContext) throws Exception {
        this.logTimestamp("Before WidgetActivator");
        super.start(bundleContext);
        this.initializeTracker();
        AbstractWidget.widgetsActivator = this;
        AbstractWidget.setLogChannel(Framework.getLogChannel("Fw.Widgets"));
        AbstractWidget.setEventLogChannel(Framework.getLogChannel("Fw.ATIPEventQueue"));
        this.registerTerminals();
        this.logTimestamp("After WidgetActivator");
    }

    private void initializeTracker() {
        this.hmiServiceTracker = new ServiceTracker(this.getBundleContext(), (de.audi.atip.hmi.HMIService.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                HMIService hMIService = (HMIService)WidgetsActivator.this.getBundleContext().getService(serviceReference);
                AbstractWidget.setHMIService(hMIService);
                HWGManager.setHMIService(hMIService);
                return hMIService;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                AbstractWidget.setHMIService(null);
                HWGManager.setHMIService(null);
            }
        });
        this.hmiServiceTracker.open();
        this.kbdServiceTracker = new ServiceTracker(this.getBundleContext(), (de.audi.atip.hmi.KbdService.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                WidgetsActivator.this.kbdService = (KbdService)WidgetsActivator.this.getBundleContext().getService(serviceReference);
                AbstractWidget.setKbdService(WidgetsActivator.this.kbdService);
                return WidgetsActivator.this.kbdService;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                WidgetsActivator.this.kbdService = null;
                AbstractWidget.setKbdService(WidgetsActivator.this.kbdService);
            }
        });
        this.kbdServiceTracker.open();
        this.sdsServiceTracker = new ServiceTracker(this.getBundleContext(), (de.audi.atip.sds.SDSService.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                WidgetsActivator.this.sdsService = (SDSService)WidgetsActivator.this.getBundleContext().getService(serviceReference);
                AbstractWidget.setSDSService(WidgetsActivator.this.sdsService);
                return WidgetsActivator.this.sdsService;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                WidgetsActivator.this.sdsService = null;
                AbstractWidget.setSDSService(WidgetsActivator.this.sdsService);
            }
        });
        this.sdsServiceTracker.open();
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.kbdService = null;
        this.sdsService = null;
        super.stop(bundleContext);
    }

    protected abstract void registerTerminals();

}

