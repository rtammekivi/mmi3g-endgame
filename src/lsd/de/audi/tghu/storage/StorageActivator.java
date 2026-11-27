/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.storage.AccessLogProxy;
import de.audi.tghu.storage.Const;
import de.audi.tghu.storage.DSIStorageProvider;
import de.audi.tghu.storage.DefaultStorageProvider;
import de.audi.tghu.storage.ListenersManager;
import de.audi.tghu.storage.MountManager;
import de.audi.tghu.storage.StorageManagerDiag;
import de.audi.tghu.storage.StorageManagerImpl;
import java.io.File;
import java.util.Dictionary;
import java.util.HashMap;
import java.util.Hashtable;
import java.util.Iterator;
import java.util.Map;
import org.dsi.ifc.persistence.DSIPersistence;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class StorageActivator
extends AbstractFrameworkActivator
implements ServiceTrackerCustomizer {
    private static StorageActivator activator = null;
    protected Map dsiStorageProviders;
    private StorageManager storageManager;
    protected StorageManagerImpl storageManagerImpl;
    protected MountManager mountManager;
    protected ListenersManager listenersManager;
    protected DefaultStorageProvider defStorageProvider;
    protected DSIStorageProvider dsiStorageProvider;
    private ServiceRegistration storageManagerSvcReg;
    private ServiceRegistration dsiPersistenceListenerSvcReg;
    private ServiceRegistration storageManagerDiagReg = null;
    private ServiceRegistration defStorageProviderSvcReg;
    protected ServiceTracker serviceTracker;
    protected ServiceTracker dsiPersistenceTracker;
    private LogChannel access;
    private LogChannel prov;
    private LogChannel def;
    private LogChannel perf;
    private LogChannel stor;

    public static synchronized StorageActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new StorageActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized StorageManager getService() throws Exception {
        return (StorageManager)StorageActivator.getActivator().getServiceInstance();
    }

    public StorageActivator() {
        super("FwStorage");
    }

    String getStorageProviderSetup() {
        String string = "Default";
        if (Framework.isQNX()) {
            string = System.getProperty("StorageProviderConfig", "Default");
        }
        return string;
    }

    int[] getDSIProviderPath() {
        String string = this.getStorageProviderSetup();
        if ("Default".equals(string)) {
            this.stor.log(1000000, 2033041);
            return Const.DSI_ROOT;
        }
        if ("DSI".equals(string)) {
            this.stor.log(1000000, 2033042);
            return Const.ROOT;
        }
        this.stor.log(1000000, 2033043);
        return null;
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        this.stor = Framework.getLogChannel("Fw.Storage");
        this.logTimestamp("setup logging");
        this.access = Framework.getLogChannel("Fw.Storage.Access");
        this.prov = Framework.getLogChannel("Fw.Storage.Provider");
        this.perf = Framework.getLogChannel("Fw.Storage.Performance");
        this.def = Framework.getLogChannel("Fw.Storage.DefaultSP");
        this.logTimestamp("create MountManager");
        String string = System.getProperty("Storage-Providers");
        this.mountManager = new MountManager(bundleContext, this.prov, string);
        this.logTimestamp("create ListenersManager");
        this.listenersManager = new ListenersManager(this.prov, this.access, this.stor, this.mountManager);
        this.logTimestamp("create StorageManagerImpl");
        this.storageManagerImpl = new StorageManagerImpl(this.mountManager, this.listenersManager, this.prov, this.access);
        this.logTimestamp("wrap StorageManagerImpl in accessLogProxy if needed");
        if (this.access.getCurrentLogThreshold() >= 10000000) {
            this.storageManager = new AccessLogProxy(this.storageManagerImpl, this.access, 10000000, "StorageManager");
            this.access.log(10000000, 2033044);
        } else {
            this.storageManager = this.storageManagerImpl;
            this.access.log(1000000, 2033045);
        }
        this.logTimestamp("create storage provider Tracker");
        this.serviceTracker = new ServiceTracker(bundleContext, (de.audi.atip.storage.StorageProvider.class).getName(), (ServiceTrackerCustomizer)this);
        this.serviceTracker.open();
        this.logTimestamp("create DSIPersistence Tracker");
        this.dsiStorageProviders = new HashMap();
        int[] nArray = this.getDSIProviderPath();
        if (nArray != null) {
            this.dsiStorageProvider = new DSIStorageProvider();
            Hashtable hashtable = new Hashtable();
            ((Dictionary)hashtable).put("DEVICE_NAME", (org.dsi.ifc.persistence.DSIPersistenceListener.class).getName());
            ((Dictionary)hashtable).put("DEVICE_INSTANCE", new Integer(0));
            this.dsiPersistenceListenerSvcReg = this.bc.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.dsiStorageProvider, (Dictionary)hashtable);
            Hashtable hashtable2 = new Hashtable();
            ((Dictionary)hashtable2).put("storageProvider.mountPath", nArray);
            this.dsiStorageProviders.put(this.dsiStorageProvider, this.bc.registerService((de.audi.atip.storage.StorageProvider.class).getName(), (Object)this.dsiStorageProvider, (Dictionary)hashtable2));
            this.dsiPersistenceTracker = new ServiceTracker(bundleContext, bundleContext.createFilter("(objectClass=" + (org.dsi.ifc.persistence.DSIPersistence.class).getName() + ")"), new ServiceTrackerCustomizer(){

                public Object addingService(ServiceReference serviceReference) {
                    StorageActivator.this.stor.log(1000000, 2033046, serviceReference.getProperty("DEVICE_NAME"));
                    DSIPersistence dSIPersistence = (DSIPersistence)StorageActivator.this.bc.getService(serviceReference);
                    StorageActivator.this.dsiStorageProvider.setProvider(dSIPersistence);
                    Framework.getStartupManager().persistenceIsAvailable();
                    return StorageActivator.this.dsiStorageProvider;
                }

                public void modifiedService(ServiceReference serviceReference, Object object) {
                }

                public void removedService(ServiceReference serviceReference, Object object) {
                    StorageActivator.this.stor.log(1000000, 2033047, serviceReference.getProperty("DEVICE_NAME"));
                    ServiceRegistration serviceRegistration = (ServiceRegistration)StorageActivator.this.dsiStorageProviders.remove(object);
                    if (serviceRegistration != null) {
                        serviceRegistration.unregister();
                    }
                    StorageActivator.this.bc.ungetService(serviceReference);
                    StorageActivator.this.stor.log(1000000, 2033048, serviceReference.getProperty("DEVICE_NAME"));
                }
            });
            this.dsiPersistenceTracker.open();
        }
        this.logTimestamp("setup default storage provider");
        String string2 = this.getStorageProviderSetup();
        if ("Default".equals(string2) || "Sim".equals(string2)) {
            String string3 = System.getProperty("DefaultStorageProvider-PhysicalPath");
            File file;
            if (string3 != null) {
                file = new File(string3);
                file.mkdirs();
            } else {
                file = bundleContext.getDataFile("");
            }
            this.stor.log(1000000, 2033049, (Object)file.getAbsolutePath());
            this.defStorageProvider = new DefaultStorageProvider(file, this.def, this.perf);
            Hashtable hashtable = new Hashtable();
            ((Dictionary)hashtable).put("storageProvider.mountPath", Const.ROOT);
            this.defStorageProviderSvcReg = bundleContext.registerService(new String[]{(de.audi.atip.storage.StorageProvider.class).getName(), (de.audi.atip.msg.MessageListener.class).getName()}, (Object)this.defStorageProvider, (Dictionary)hashtable);
            Framework.getStartupManager().persistenceIsAvailable();
        } else {
            this.stor.log(1000000, 2033050);
        }
        this.logTimestamp("after LastMode-Activator");
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.storageManagerSvcReg = bundleContext.registerService((de.audi.atip.storage.StorageManager.class).getName(), (Object)this.storageManager, null);
        this.storageManagerDiagReg = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new StorageManagerDiag(), null);
        this.logTimestamp("after Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.defStorageProviderSvcReg.unregister();
        this.defStorageProviderSvcReg = null;
        Iterator iterator = this.dsiStorageProviders.values().iterator();
        while (iterator.hasNext()) {
            ServiceRegistration serviceRegistration = (ServiceRegistration)iterator.next();
            serviceRegistration.unregister();
        }
        if (this.storageManagerSvcReg != null) {
            this.storageManagerSvcReg.unregister();
            this.storageManagerSvcReg = null;
        }
        if (this.dsiPersistenceListenerSvcReg != null) {
            this.dsiPersistenceListenerSvcReg.unregister();
            this.dsiPersistenceListenerSvcReg = null;
        }
        if (this.storageManagerDiagReg != null) {
            this.storageManagerDiagReg.unregister();
            this.storageManagerDiagReg = null;
        }
        this.serviceTracker.close();
        this.serviceTracker = null;
        this.dsiPersistenceTracker.close();
        this.dsiPersistenceTracker = null;
        this.storageManagerImpl.stop();
        this.listenersManager.stop();
        this.mountManager.stop();
        this.defStorageProvider = null;
        this.storageManager = null;
        this.mountManager = null;
        this.listenersManager = null;
        this.access = null;
        this.prov = null;
        this.def = null;
        this.perf = null;
        this.stor = null;
        super.stop(bundleContext);
    }

    public Object getServiceInstance() {
        return this.storageManager;
    }

    public Object addingService(ServiceReference serviceReference) {
        this.prov.log(10000000, 2033051);
        int[] nArray = this.mountManager.addStorageProvider(serviceReference);
        this.listenersManager.addStorageProvider(nArray);
        return nArray;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
        this.prov.log(10000000, 2033052);
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        this.prov.log(10000000, 2033053);
        int[] nArray = (int[])(Object)object;
        this.listenersManager.removeStorageProvider(nArray);
        this.mountManager.removeStorageProvider(nArray);
    }

}

