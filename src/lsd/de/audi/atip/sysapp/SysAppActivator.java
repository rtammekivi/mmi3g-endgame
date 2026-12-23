/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sysapp;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysAppDiag;
import de.audi.tghu.waveplayer.WavePlayerDiag;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carkombi.DSICarKombi;
import org.dsi.ifc.carservice.DSICarService;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class SysAppActivator
extends AbstractFrameworkActivator {
    private static SysAppActivator activator;
    private BundleContext bundleContext;
    private ServiceTracker serviceTracker;
    private ServiceRegistration serviceRegistrationServiceListener;
    private DSICarService dsiCarService;
    private DSICarKombi dsiCarKombi;
    protected static LogChannel logSysAppMain;
    private ServiceRegistration serviceRegistration;
    private ServiceRegistration msgRegistration;
    private ServiceRegistration sysAppDiagReg;
    private ServiceRegistration waveplayerDiagReg;
    private ServiceRegistration fscRegistration;
    private ServiceTracker dsiTracker;

    public SysAppActivator() {
        super("SysApp");
    }

    public static synchronized SysAppActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new SysAppActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized SysApp getService() throws Exception {
        SysAppActivator.getActivator();
        return SysApp.getInstance();
    }

    public Object getServiceInstance() {
        return SysApp.getInstance();
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode(bundleContext);
        this.bundleContext = bundleContext;
        logSysAppMain = Framework.getLogChannel("Fw.SysApp");
        logSysAppMain.log(10000000, 2031874);
        SysApp.getInstance().initClock();
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", "SysApp");
        hashtable.put("ModuleID", new Integer(SysApp.getInstance().getId()));
        this.serviceRegistration = bundleContext.registerService((de.audi.atip.hmi.HMIApplication.class).getName(), (Object)SysApp.getInstance(), (Dictionary)hashtable);
        this.initServiceListeners();
        this.initTracker();
        this.logTimestamp("After LastMode-Activator.");
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        Hashtable hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.swdlselection.DSISwdlSelectionListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.fscRegistration = this.bc.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)SysApp.getInstance().getFscHandler(), (Dictionary)hashtable);
        this.msgRegistration = bundleContext.registerService((de.audi.atip.msg.MessageListener.class).getName(), (Object)SysApp.getInstance().getFscHandler(), null);
        this.sysAppDiagReg = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new SysAppDiag(), null);
        this.waveplayerDiagReg = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new WavePlayerDiag(), null);
        logSysAppMain.log(10000000, 0x1F0110);
        this.logTimestamp("After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        Framework.getSysApp().shutdownClock();
        this.deinitServiceListeners();
        this.dsiTracker.close();
        if (this.serviceRegistration != null) {
            this.serviceRegistration.unregister();
            this.serviceRegistration = null;
        }
        if (this.msgRegistration != null) {
            this.msgRegistration.unregister();
            this.msgRegistration = null;
        }
        if (this.fscRegistration != null) {
            this.fscRegistration.unregister();
            this.fscRegistration = null;
        }
        if (this.sysAppDiagReg != null) {
            this.sysAppDiagReg.unregister();
            this.sysAppDiagReg = null;
        }
        if (this.sysAppDiagReg != null) {
            this.fscRegistration.unregister();
            this.fscRegistration = null;
        }
        if (this.waveplayerDiagReg != null) {
            this.waveplayerDiagReg.unregister();
            this.waveplayerDiagReg = null;
        }
        Framework.getLogChannelFactory().deleteChannel("SysApp.HMI");
        Framework.getLogChannelFactory().deleteChannel("SysApp.Main");
        super.stop(bundleContext);
    }

    void initServiceListeners() {
        Hashtable hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.carservice.DSICarServiceListener.class).getName());
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.carkombi.DSICarKombiListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        if (SysApp.getInstance() != null) {
            this.serviceRegistrationServiceListener = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)SysApp.getInstance(), (Dictionary)hashtable);
        }
    }

    void deinitServiceListeners() {
        if (this.serviceRegistrationServiceListener != null) {
            this.serviceRegistrationServiceListener.unregister();
            this.serviceRegistrationServiceListener = null;
        }
    }

    protected void initTracker() {
        String string = "(| (objectClass=de.audi.dsi.base.DSIBase)(objectClass=" + (org.dsi.ifc.carservice.DSICarService.class).getName() + ")(objectClass=" + (org.dsi.ifc.carkombi.DSICarKombi.class).getName() + "))";
        Filter filter = null;
        try {
            filter = this.bundleContext.createFilter(string);
        }
        catch (Exception exception) {
            exception.printStackTrace();
        }
        this.serviceTracker = new ServiceTracker(this.bundleContext, filter, new ServiceTrackerCustomizer(){
            Object deviceName;

            public Object addingService(ServiceReference serviceReference) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                if (this.deviceName.equals((org.dsi.ifc.carservice.DSICarService.class).getName())) {
                    DSICarService dSICarService = (DSICarService)SysAppActivator.this.bundleContext.getService(serviceReference);
                    SysAppActivator.this.dsiCarService = dSICarService;
                    short[] sArray = new short[]{2, 8, 7, 9, 3, 7, 8, 9, 10, 11, 12, 13, 17, 16, 18};
                    try {
                        SysAppActivator.this.dsiCarService.setNotification(sArray, (DSIListener)SysApp.getInstance());
                    }
                    catch (DSINonFatalException dSINonFatalException) {
                        logSysAppMain.log(10000000, 0x1F0111);
                        dSINonFatalException.printStackTrace();
                    }
                    catch (DSIFatalException dSIFatalException) {
                        logSysAppMain.log(10000000, 2031890);
                        dSIFatalException.printStackTrace();
                    }
                    logSysAppMain.log(1000000, 2031891);
                    return dSICarService;
                }
                if (this.deviceName.equals((org.dsi.ifc.carkombi.DSICarKombi.class).getName())) {
                    DSICarKombi dSICarKombi = (DSICarKombi)SysAppActivator.this.bundleContext.getService(serviceReference);
                    SysAppActivator.this.dsiCarKombi = dSICarKombi;
                    short[] sArray = new short[]{16, 3, 4};
                    try {
                        SysAppActivator.this.dsiCarKombi.setNotification(sArray, (DSIListener)SysApp.getInstance());
                    }
                    catch (DSINonFatalException dSINonFatalException) {
                        logSysAppMain.log(10000000, 0x1F0111);
                        dSINonFatalException.printStackTrace();
                    }
                    catch (DSIFatalException dSIFatalException) {
                        logSysAppMain.log(10000000, 2031890);
                        dSIFatalException.printStackTrace();
                    }
                    logSysAppMain.log(1000000, 2031892);
                    return dSICarKombi;
                }
                return null;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                SysAppActivator.this.bundleContext.ungetService(serviceReference);
                if (object.equals(SysAppActivator.this.dsiCarKombi)) {
                    logSysAppMain.log(1000000, 2031893);
                    SysAppActivator.this.dsiCarKombi = null;
                }
            }
        });
        this.serviceTracker.open();
    }

}

