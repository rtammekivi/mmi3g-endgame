/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.power;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.interapp.HMIAudioManagementListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.power.PowerManager;
import de.audi.tghu.power.PowerManagerImpl;
import java.util.Dictionary;
import java.util.Hashtable;
import java.util.Properties;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.carservice.DSICarServiceListener;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;
import org.dsi.ifc.displaymanagement.DSIDisplayManagementListener;
import org.dsi.ifc.powermanagement.DSIPowerManagementListener;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class PowerActivator
extends AbstractFrameworkActivator {
    private static PowerActivator activator = null;
    private ServiceTracker dsiTracker;
    private ServiceTracker listenerTracker;
    private static BundleContext bundleContext;
    private static ServiceRegistration sRegPower;
    private static ServiceRegistration sRegDisplay;
    private static ServiceRegistration sRegCar;
    private static ServiceRegistration sRegAudio;
    private static ServiceRegistration sRegHMIAudioManagementListener;
    private static ServiceRegistration sRegSwDiagProxy;

    public PowerActivator() {
        super("FwPowerMgmt");
    }

    public static synchronized PowerActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new PowerActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized PowerManager getService() throws Exception {
        return (PowerManager)PowerActivator.getActivator().getServiceInstance();
    }

    public Object getServiceInstance() {
        return PowerManagerImpl.getInstance();
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("After Activator");
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        PowerActivator.bundleContext = bundleContext;
        PowerActivator.registerDSIListener(PowerManagerImpl.getInstance().nativePowerHandler);
        PowerActivator.registerDSIListener(PowerManagerImpl.getInstance().audioHandler);
        PowerActivator.registerDSIListener(PowerManagerImpl.getInstance().nativeDisplayHandler.getDSIDisplayManagementListener());
        PowerActivator.registerDSIListener(PowerManagerImpl.getInstance().nativeDisplayHandler.getDSICarServiceListener());
        PowerActivator.registerHMIAudioManagementListener(PowerManagerImpl.getInstance().audioHandler);
        this.initTracker();
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.powermanagement.DSIPowerManagement.class).getName(), 0);
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName(), 0);
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.carservice.DSICarService.class).getName(), 0);
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.displaymanagement.DSIDisplayManagement.class).getName(), 0);
        sRegSwDiagProxy = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)PowerManagerImpl.getInstance().getDiagProxy(), null);
        this.logTimestamp("After LastMode-Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        PowerManagerImpl.getInstance().deinit();
        if (sRegPower != null) {
            sRegPower.unregister();
            sRegPower = null;
        }
        if (sRegDisplay != null) {
            sRegDisplay.unregister();
            sRegDisplay = null;
        }
        if (sRegAudio != null) {
            sRegAudio.unregister();
            sRegAudio = null;
        }
        if (sRegHMIAudioManagementListener != null) {
            sRegHMIAudioManagementListener.unregister();
            sRegHMIAudioManagementListener = null;
        }
        if (sRegCar != null) {
            sRegCar.unregister();
            sRegCar = null;
        }
        if (sRegSwDiagProxy != null) {
            sRegSwDiagProxy.unregister();
            sRegSwDiagProxy = null;
        }
        super.stop(bundleContext);
    }

    protected void initTracker() {
        this.listenerTracker = new ServiceTracker(bundleContext, (de.audi.atip.power.PowerEventListener.class).getName(), new ServiceTrackerCustomizer(){
            PowerEventListener listener;

            public Object addingService(ServiceReference serviceReference) {
                this.listener = (PowerEventListener)bundleContext.getService(serviceReference);
                PowerManagerImpl.getInstance().listeners.add(this.listener);
                this.listener.processPowerEvent(PowerManagerImpl.getCurrentPowerState());
                PowerManagerImpl.getInstance().pwrLogMain.log(1000000, 2032705, (Object)this.listener);
                return serviceReference;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                bundleContext.ungetService(serviceReference);
                PowerManagerImpl.getInstance().listeners.remove(bundleContext.getService(serviceReference));
                PowerManagerImpl.getInstance().pwrLogMain.log(1000000, 2032706);
            }
        });
        this.listenerTracker.open();
        Filter filter = null;
        try {
            filter = this.bc.createFilter("(|(objectClass=" + (org.dsi.ifc.powermanagement.DSIPowerManagement.class).getName() + ")(objectClass=" + (org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName() + ")(objectClass=" + (org.dsi.ifc.carservice.DSICarService.class).getName() + ")(objectClass=" + (org.dsi.ifc.displaymanagement.DSIDisplayManagement.class).getName() + "))");
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            invalidSyntaxException.printStackTrace();
        }
        this.dsiTracker = new ServiceTracker(bundleContext, filter, new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                Object object = serviceReference.getProperty("DEVICE_NAME");
                if (object.equals((org.dsi.ifc.powermanagement.DSIPowerManagement.class).getName())) {
                    PowerManagerImpl.getInstance().setDeviceInterface(bundleContext.getService(serviceReference));
                    PowerManagerImpl.getInstance().nativePowerHandler.powerDSIIsAvailable();
                } else if (object.equals((org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                    PowerManagerImpl.getInstance().audioHandler.setDeviceService((DSIBase)bundleContext.getService(serviceReference));
                } else if (object.equals((org.dsi.ifc.displaymanagement.DSIDisplayManagement.class).getName())) {
                    PowerManagerImpl.getInstance().nativeDisplayHandler.setDSIDisplayManagement((DSIDisplayManagement)bundleContext.getService(serviceReference));
                } else if (object.equals((org.dsi.ifc.carservice.DSICarService.class).getName())) {
                    PowerManagerImpl.getInstance().nativeDisplayHandler.setDSICarService((DSICarService)bundleContext.getService(serviceReference));
                }
                return serviceReference;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                PowerManagerImpl.getInstance().setDeviceInterface(bundleContext.getService(serviceReference));
            }
        });
        this.dsiTracker.open();
    }

    static void registerDSIListener(DSIListener dSIListener) {
        if (dSIListener instanceof DSIPowerManagementListener) {
            if (sRegPower != null) {
                return;
            }
            if (dSIListener != null) {
                Properties properties = new Properties();
                properties.put("DEVICE_NAME", (org.dsi.ifc.powermanagement.DSIPowerManagementListener.class).getName());
                properties.put("DEVICE_INSTANCE", new Integer(0));
                sRegPower = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)dSIListener, (Dictionary)properties);
            }
        } else if (dSIListener instanceof DSIDisplayManagementListener) {
            if (sRegDisplay != null) {
                return;
            }
            if (dSIListener != null) {
                Properties properties = new Properties();
                properties.put("DEVICE_NAME", (org.dsi.ifc.displaymanagement.DSIDisplayManagementListener.class).getName());
                properties.put("DEVICE_INSTANCE", new Integer(0));
                sRegDisplay = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)dSIListener, (Dictionary)properties);
            }
        } else if (dSIListener instanceof DSICarServiceListener) {
            if (sRegCar != null) {
                return;
            }
            if (dSIListener != null) {
                Properties properties = new Properties();
                properties.put("DEVICE_NAME", (org.dsi.ifc.carservice.DSICarServiceListener.class).getName());
                properties.put("DEVICE_INSTANCE", new Integer(0));
                sRegCar = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)dSIListener, (Dictionary)properties);
            }
        } else if (dSIListener instanceof DSIAudioManagementListener) {
            if (sRegAudio != null) {
                return;
            }
            if (dSIListener != null) {
                Properties properties = new Properties();
                properties.put("DEVICE_NAME", (org.dsi.ifc.audiomanagement.DSIAudioManagementListener.class).getName());
                properties.put("DEVICE_INSTANCE", new Integer(0));
                sRegAudio = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)dSIListener, (Dictionary)properties);
            }
        }
    }

    private static void registerHMIAudioManagementListener(HMIAudioManagementListener hMIAudioManagementListener) {
        Hashtable hashtable = new Hashtable();
        ((Dictionary)hashtable).put("CLIENT_ID", new Integer(2));
        sRegHMIAudioManagementListener = bundleContext.registerService((de.audi.atip.interapp.HMIAudioManagementListener.class).getName(), (Object)hMIAudioManagementListener, (Dictionary)hashtable);
    }

}

