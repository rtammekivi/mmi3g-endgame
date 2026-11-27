/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie;

import de.audi.atip.interapp.AsiaHMIImportExportService;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.EngineeringActivator;
import de.audi.tghu.redengineering.app.ie.IEApplication;
import de.audi.tghu.redengineering.app.ie.IEClient;
import de.audi.tghu.swdl.app.SWDLModelBank;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.addressbook.DSIAddressbook;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.global.DSIGlobal;
import org.dsi.ifc.navigation.DSINavigation;
import org.dsi.ifc.powermanagement.DSIPowerManagement;
import org.dsi.ifc.sound.DSISound;
import org.dsi.ifc.swdlselection.DSISwdlSelection;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import de.audi.atip.interapp.AsiaHMIImportExportListenerService;
import org.dsi.ifc.swdlselection.DSISwdlSelectionListener;
import org.dsi.ifc.navigation.DSINavigationListener;
import org.dsi.ifc.addressbook.DSIAddressbookListener;
import org.dsi.ifc.sound.DSISoundListener;
import org.dsi.ifc.base.DSIBase;

public class IEActivator
implements ServiceTrackerCustomizer {
    private final LogChannel lc = EngineeringActivator.getLogChannel((String)"App.Engineering.IE");
    private final BundleContext context;
    private final IEApplication ieApp;
    private final ServiceTracker trackerDSISound;
    private final ServiceTracker trackerDSIAddressbook;
    private final ServiceTracker trackerDSINavigation;
    private final ServiceTracker trackerDSISwdlSelection;
    private final ServiceTracker trackerDSIPowerManagement;
    private final ServiceTracker trackerAsiaHMIImportExportService;
    private ServiceRegistration sRegDSISoundListener;
    private ServiceRegistration sRegDSIAddressbookListener;
    private ServiceRegistration sRegDSINavigationListener;
    private ServiceRegistration sRegDSISwdlSelectionListener;
    private ServiceRegistration sRegAsiaHMIImportExportListenerService;

    public IEActivator(BundleContext bundleContext, SWDLModelBank sWDLModelBank) {
        this.context = bundleContext;
        this.ieApp = new IEApplication((SWDLModelBank)sWDLModelBank);
        this.trackerDSISound = new ServiceTracker((BundleContext)this.context, (String)(org.dsi.ifc.sound.DSISound.class).getName(), (ServiceTrackerCustomizer)this);
        this.trackerDSIAddressbook = new ServiceTracker((BundleContext)this.context, (String)(org.dsi.ifc.addressbook.DSIAddressbook.class).getName(), (ServiceTrackerCustomizer)this);
        this.trackerDSINavigation = new ServiceTracker((BundleContext)this.context, (String)(org.dsi.ifc.navigation.DSINavigation.class).getName(), (ServiceTrackerCustomizer)this);
        this.trackerDSISwdlSelection = new ServiceTracker((BundleContext)this.context, (String)(org.dsi.ifc.swdlselection.DSISwdlSelection.class).getName(), (ServiceTrackerCustomizer)this);
        this.trackerDSIPowerManagement = new ServiceTracker((BundleContext)this.context, (String)(org.dsi.ifc.powermanagement.DSIPowerManagement.class).getName(), (ServiceTrackerCustomizer)this);
        this.trackerAsiaHMIImportExportService = new ServiceTracker((BundleContext)this.context, (String)(de.audi.atip.interapp.AsiaHMIImportExportService.class).getName(), (ServiceTrackerCustomizer)this);
    }

    public void start() {
        this.trackerDSISound.open();
        this.trackerDSIAddressbook.open();
        this.trackerDSINavigation.open();
        this.trackerDSISwdlSelection.open();
        this.trackerDSIPowerManagement.open();
        this.trackerAsiaHMIImportExportService.open();
        this.sRegDSISoundListener = this.registerDSIListener((Class)org.dsi.ifc.sound.DSISoundListener.class, (DSIListener)this.ieApp.soundHandler);
        this.sRegDSIAddressbookListener = this.registerDSIListener((Class)org.dsi.ifc.addressbook.DSIAddressbookListener.class, (DSIListener)this.ieApp.addressbookHandler);
        this.sRegDSINavigationListener = this.registerDSIListener((Class)org.dsi.ifc.navigation.DSINavigationListener.class, (DSIListener)this.ieApp.naviHandler);
        this.sRegDSISwdlSelectionListener = this.registerDSIListener((Class)org.dsi.ifc.swdlselection.DSISwdlSelectionListener.class, (DSIListener)this.ieApp.swdlHandler);
        this.sRegAsiaHMIImportExportListenerService = this.registerAsiaNaviListener();
    }

    public void stop() {
        this.trackerDSISound.close();
        this.trackerDSIAddressbook.close();
        this.trackerDSINavigation.close();
        this.trackerDSISwdlSelection.close();
        this.trackerDSIPowerManagement.close();
        this.trackerAsiaHMIImportExportService.close();
        this.unregister((ServiceRegistration)this.sRegDSISoundListener);
        this.unregister((ServiceRegistration)this.sRegDSIAddressbookListener);
        this.unregister((ServiceRegistration)this.sRegDSINavigationListener);
        this.unregister((ServiceRegistration)this.sRegDSISwdlSelectionListener);
        this.unregister((ServiceRegistration)this.sRegAsiaHMIImportExportListenerService);
    }

    public Object addingService(ServiceReference serviceReference) {
        Object service = this.context.getService(serviceReference);
        if (service instanceof DSIAddressbook) {
            Integer integer = (Integer) serviceReference.getProperty(DSIBase.DEVICE_INSTANCE);
            if (integer.intValue() == 0) {
                this.lc.log(10000000, 1114155, service);
                this.ieApp.addressbookHandler.registerDSI((DSIGlobal) service);
                this.ieApp.addClient(this.ieApp.addressbookHandler);
                return service;
            }
            return null;
        }
        this.lc.log(10000000, 1114155, service);
        if (service instanceof DSISound) {
            this.ieApp.soundHandler.registerDSI((DSIGlobal) service);
            this.ieApp.addClient(this.ieApp.soundHandler);
            return service;
        }
        if (service instanceof DSINavigation) {
            this.ieApp.naviHandler.registerDSI((DSIGlobal) service);
            this.ieApp.addClient(this.ieApp.hmiNaviHandler);
            this.ieApp.addClient(this.ieApp.naviHandler);
            return service;
        }
        if (service instanceof AsiaHMIImportExportService) {
            this.ieApp.asiaNaviHandler.registerService((AsiaHMIImportExportService) service);
            this.ieApp.addClient(this.ieApp.asiaNaviHandler);
            return service;
        }
        if (service instanceof DSISwdlSelection) {
            this.ieApp.swdlHandler.registerDSI((DSISwdlSelection) service);
            return service;
        }
        if (service instanceof DSIPowerManagement) {
            this.ieApp.importPopup.registerDSI((DSIPowerManagement) service);
            return service;
        }
        return null;
    }

    public void removedService(final ServiceReference serviceReference, final Object o) {
        this.lc.log(10000000, 1114156, serviceReference, o);
        if (o instanceof DSISwdlSelection) {
            this.ieApp.swdlHandler.unregisterDSI();
            return;
        }
        if (o instanceof DSISound) {
            this.ieApp.removeClient(this.ieApp.soundHandler);
            this.ieApp.soundHandler.unregisterDSI();
            return;
        }
        if (o instanceof DSINavigation) {
            this.ieApp.removeClient(this.ieApp.hmiNaviHandler);
            this.ieApp.removeClient(this.ieApp.naviHandler);
            this.ieApp.naviHandler.unregisterDSI();
            return;
        }
        if (o instanceof DSIAddressbook) {
            this.ieApp.removeClient(this.ieApp.addressbookHandler);
            this.ieApp.addressbookHandler.unregisterDSI();
            return;
        }
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    ServiceRegistration registerDSIListener(Class clazz, DSIListener dSIListener) {
        this.lc.log((int)10000000, (int)1114157, (Object)clazz, (Object)dSIListener);
        String string = clazz.getName();
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)string);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        return this.context.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)dSIListener, (Dictionary)hashtable);
    }

    private ServiceRegistration registerAsiaNaviListener() {
        this.lc.log((int)10000000, (int)1114158, (Object)(de.audi.atip.interapp.AsiaHMIImportExportListenerService.class).getName());
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AsiaHMIImportExportListenerService");
        return this.context.registerService((String)(de.audi.atip.interapp.AsiaHMIImportExportListenerService.class).getName(), (Object)this.ieApp.asiaNaviHandler, (Dictionary)hashtable);
    }

    private void unregister(ServiceRegistration serviceRegistration) {
        if (serviceRegistration != null) {
            serviceRegistration.unregister();
        }
    }

}

