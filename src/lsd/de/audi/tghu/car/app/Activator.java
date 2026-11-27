/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.AbstractAppActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.modelaccess.BrowserModelApp;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSApplication;
import de.audi.tghu.browser.BrowserHandler;
import de.audi.tghu.car.app.CarDiag;
import de.audi.tghu.car.app.CarMenus;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.browser.DSIBrowser;
import org.dsi.ifc.carclimate.DSICarClimate;
import org.dsi.ifc.carcomfort.DSICarComfort;
import org.dsi.ifc.cardriverassistance.DSICarDriverAssistance;
import org.dsi.ifc.carkombi.DSICarKombi;
import org.dsi.ifc.carlight.DSICarLight;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystem;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControl;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import org.dsi.ifc.browser.DSIBrowserListener;
import org.dsi.ifc.cardriverassistance.DSICarDriverAssistanceListener;
import org.dsi.ifc.carkombi.DSICarKombiListener;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.carservice.DSICarServiceListener;
import org.dsi.ifc.carlight.DSICarLightListener;
import org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControlListener;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystemListener;
import org.dsi.ifc.carcomfort.DSICarComfortListener;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carclimate.DSICarClimateListener;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.hmi.HMIApplication;

public final class Activator
extends AbstractAppActivator
implements BundleActivator {
    private static final boolean DO_TESTS = false;
    public static final int DEVICE_INSTANCE_BROWSER_MANUAL = 0;
    private CarMenus carMenus;
    private CarDiag carDiag;
    private ServiceTracker serviceTracker;
    private HMIService hmiService = null;
    private ServiceRegistration serviceRegistration;
    private static ServiceRegistration serviceRegistrationDiagGateway;
    private ServiceRegistration sRegActionProxy;
    private static final int DSI_CLIMATE = 1;
    private static final int DSI_COMFORT = 2;
    private static final int DSI_PARKINGSYSTEM = 3;
    private static final int DSI_SUSPENSIONCONTROL = 4;
    private static final int DSI_LIGHT = 5;
    private static final int DSI_SERVICE = 6;
    private static final int DSI_COMBI = 7;
    private static final int DSI_DRIVER_ASSISTANCE = 8;
    private static final int DSI_BROWSER = 10;
    private static final int DSI_AUDIO_MGMT = 11;
    private ServiceRegistration serviceRegistrationClimateListener;
    private ServiceRegistration serviceRegistrationComfortListener;
    private ServiceRegistration serviceRegistrationParkingListener;
    private ServiceRegistration serviceRegistrationSuspensionControlListener;
    private ServiceRegistration serviceRegistrationVehicleListener;
    private ServiceRegistration serviceRegistrationLightListener;
    private ServiceRegistration serviceRegistrationServiceListener;
    private ServiceRegistration serviceRegistrationKombiListener;
    private ServiceRegistration serviceRegistrationDriverAssistanceListener;
    private ServiceRegistration serviceRegistrationBrowser;
    private ServiceRegistration serviceRegistrationBrowserListener;
    private ServiceRegistration serviceRegistrationAudioMgmtListener;
    private DSIBrowser browserDSI;
    private BrowserHandler browserHandler;

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.initLogMessages((int)6);
        LogChannel logChannel = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.Main");
        this.hmiService = Framework.getHMIService();
        this.logTimestamp((String)"Before new CarMenus.");
        this.carMenus = new CarMenus((LogChannel)logChannel, (HMIService)this.hmiService, (Activator)this);
        this.logTimestamp((String)"After new CarMenus.");
        this.carMenus.lcDSIParking = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Parking");
        this.carMenus.lcDSIParkingValues = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.ParkingValues");
        this.carMenus.lcDSIServices = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Services");
        this.logTimestamp((String)"After getLogChannelFactory.");
        this.carDiag = new CarDiag((CarMenus)this.carMenus);
        this.logTimestamp((String)"After new CarDiag.");
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)(de.audi.tghu.car.app.CarMenus.class).getName());
        hashtable.put((Object)"moduleID", (Object)new Integer((int)6));
        this.serviceRegistration = this.bundleContext.registerService(new String[]{(de.audi.atip.hmi.HMIApplication.class).getName(), (de.audi.atip.msg.MessageListener.class).getName(), (de.audi.atip.power.PowerEventListener.class).getName()}, (Object)this.carMenus, (Dictionary)hashtable);
        this.logTimestamp((String)"After registerService.");
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)(de.audi.tghu.car.app.CarMenus.class).getName());
        hashtable.put((Object)"moduleID", (Object)new Integer((int)6));
        this.sRegActionProxy = this.bundleContext.registerService((String)(de.audi.atip.statemachine.ActionProxy.class).getName(), (Object)this.carMenus, (Dictionary)hashtable);
        this.logTimestamp((String)"After registerService 2.");
        this.initServiceListenersEarlyServices();
        this.logTimestamp((String)"After initServiceListenersParking");
        this.initTrackerEarlyServices();
        this.logTimestamp((String)"After initTrackerParking");
        boolean bl = Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName(), (int)0);
    }

    public void startFull() {
        if (this.getState() == 3) {
            return;
        }
        this.logTimestamp((String)"Before Activator.startFull()");
        if (this.getState() < 2) {
            this.startLastmode();
        }
        if ((this.carMenus.carViewOptionBoardBook & 1) != 0) {
            this.carMenus.logChannel.log((int)1000000, (String)"startFull: creating BrowserHandler");
            this.browserHandler = new BrowserHandler(null, (BrowserModelApp)this.carMenus.modelBank.manualBrowser, (String)"/etc/browser/handbook.cfg", (LogChannel)this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.Main"), (LogChannel)this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Browser"), (ChoiceModelApp)this.carMenus.modelBank.displayContextManualChoice, (int)1);
            this.carMenus.logChannel.log((int)1000000, (String)"startFull: registering DSIBrowserListener");
            this.registerDSIListener((int)10);
            this.carMenus.logChannel.log((int)1000000, (String)"startFull: starting DSIBrowser");
            boolean bl = Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.browser.DSIBrowser.class).getName(), (int)0);
        } else {
            this.carMenus.logChannel.log((int)1000000, (String)"startFull: boardbook disabled --> no BrowserHandler");
        }
        super.startFull();
        this.logTimestamp((String)"After Activator.startFull()");
    }

    public void startLastmode() {
        if (this.getState() >= 2) {
            return;
        }
        super.startLastmode();
        this.logTimestamp((String)"Before Activator.");
        this.logTimestamp((String)"Before carMenus.startRest");
        this.carMenus.startRest();
        this.logTimestamp((String)"After carMenus.startRest");
        this.carMenus.lcDSIBrowser = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Browser");
        this.carMenus.lcDSIClimate = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Climate");
        this.carMenus.lcDSICombi = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Combi");
        this.carMenus.lcDSIComfort = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Comfort");
        this.carMenus.lcDSIFAS = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.FAS");
        this.carMenus.lcDSILight = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Light");
        this.carMenus.lcDSISuspension = this.getLogChannelFactory().getLogChannel((String)"App.CarMenus.DSI.Suspension");
        this.logTimestamp((String)"After getLogChannelFactory.");
        this.carDiag = new CarDiag((CarMenus)this.carMenus);
        this.logTimestamp((String)"After new CarDiag.");
        Hashtable hashtable = new Hashtable();
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)(de.audi.tghu.car.app.CarMenus.class).getName());
        hashtable.put((Object)"moduleID", (Object)new Integer((int)6));
        this.logTimestamp((String)"After registerService 2.");
        this.initServiceListeners();
        this.logTimestamp((String)"After initServiceListeners");
        this.initTracker();
        this.logTimestamp((String)"After initTracker");
        boolean bl = Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.carclimate.DSICarClimate.class).getName(), (int)0);
        bl = Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.carcomfort.DSICarComfort.class).getName(), (int)0);
        bl = Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControl.class).getName(), (int)0);
        bl = Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.carlight.DSICarLight.class).getName(), (int)0);
        bl = Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.carkombi.DSICarKombi.class).getName(), (int)0);
        bl = Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.cardriverassistance.DSICarDriverAssistance.class).getName(), (int)0);
        this.logTimestamp((String)"After startDSIService");
        serviceRegistrationDiagGateway = this.bundleContext.registerService((String)(de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)this.carDiag, (Dictionary)hashtable);
        this.logTimestamp((String)"After startDSIService 3");
        CarMenus.setSimulationMode((boolean)false);
        this.logTimestamp((String)"After Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.carMenus.cleanup();
        this.carMenus = null;
        if (this.serviceRegistration != null) {
            this.serviceRegistration.unregister();
            this.serviceRegistration = null;
        }
        if (serviceRegistrationDiagGateway != null) {
            serviceRegistrationDiagGateway.unregister();
            serviceRegistrationDiagGateway = null;
        }
        if (this.serviceRegistrationClimateListener != null) {
            this.serviceRegistrationClimateListener.unregister();
            this.serviceRegistrationClimateListener = null;
        }
        if (this.serviceRegistrationComfortListener != null) {
            this.serviceRegistrationComfortListener.unregister();
            this.serviceRegistrationComfortListener = null;
        }
        if (this.serviceRegistrationParkingListener != null) {
            this.serviceRegistrationParkingListener.unregister();
            this.serviceRegistrationParkingListener = null;
        }
        if (this.serviceRegistrationSuspensionControlListener != null) {
            this.serviceRegistrationSuspensionControlListener.unregister();
            this.serviceRegistrationSuspensionControlListener = null;
        }
        if (this.serviceRegistrationLightListener != null) {
            this.serviceRegistrationLightListener.unregister();
            this.serviceRegistrationLightListener = null;
        }
        if (this.serviceRegistrationServiceListener != null) {
            this.serviceRegistrationServiceListener.unregister();
            this.serviceRegistrationServiceListener = null;
        }
        if (this.serviceRegistrationKombiListener != null) {
            this.serviceRegistrationKombiListener.unregister();
            this.serviceRegistrationKombiListener = null;
        }
        if (this.serviceRegistrationDriverAssistanceListener != null) {
            this.serviceRegistrationDriverAssistanceListener.unregister();
            this.serviceRegistrationDriverAssistanceListener = null;
        }
        if (this.serviceRegistrationVehicleListener != null) {
            this.serviceRegistrationVehicleListener.unregister();
            this.serviceRegistrationVehicleListener = null;
        }
        if (this.serviceRegistrationBrowserListener != null) {
            this.serviceRegistrationBrowserListener.unregister();
            this.serviceRegistrationBrowserListener = null;
        }
        if (this.serviceTracker != null) {
            this.serviceTracker.close();
            this.serviceTracker = null;
        }
        if (this.sRegActionProxy != null) {
            this.sRegActionProxy.unregister();
            this.sRegActionProxy = null;
        }
        if (this.serviceRegistrationAudioMgmtListener != null) {
            this.serviceRegistrationAudioMgmtListener.unregister();
            this.serviceRegistrationAudioMgmtListener = null;
        }
        super.stop((BundleContext)bundleContext);
    }

    void initServiceListenersEarlyServices() {
        this.registerDSIListener((int)3);
        this.registerDSIListener((int)6);
        this.registerDSIListener((int)11);
    }

    void initServiceListeners() {
        this.registerDSIListener((int)1);
        this.registerDSIListener((int)2);
        this.registerDSIListener((int)4);
        this.registerDSIListener((int)5);
        this.registerDSIListener((int)7);
        this.registerDSIListener((int)8);
    }

    protected void initTrackerEarlyServices() {
        String string = "(| (objectClass=de.audi.dsi.base.DSIBase)(objectClass=" + (org.dsi.ifc.carparkingsystem.DSICarParkingSystem.class).getName() + ")(objectClass=" + (org.dsi.ifc.carservice.DSICarService.class).getName() + ")(objectClass=" + (org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName() + "))";
        Filter filter = null;
        try {
            filter = this.bundleContext.createFilter((String)string);
        }
        catch (Exception exception) {
            System.out.println((String)"##########  Filter-Exception");
            exception.printStackTrace();
        }
        this.serviceTracker = new ServiceTracker((BundleContext)this.bundleContext, (Filter)filter, (ServiceTrackerCustomizer)new ServiceTrackerCustomizer(){
            Object deviceName;

            public Object addingService(ServiceReference serviceReference) {
                this.deviceName = serviceReference.getProperty((String)"DEVICE_NAME");
                if (this.deviceName.equals((Object)(org.dsi.ifc.carparkingsystem.DSICarParkingSystem.class).getName())) {
                    DSICarParkingSystem dSICarParkingSystem = (DSICarParkingSystem)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSICarParking((DSICarParkingSystem)dSICarParkingSystem);
                    ((Activator)Activator.this).carMenus.parkingProcessor.createParkingListener();
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393492);
                    return dSICarParkingSystem;
                }
                if (this.deviceName.equals((Object)(org.dsi.ifc.carservice.DSICarService.class).getName())) {
                    DSICarService dSICarService = (DSICarService)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSICarService((DSICarService)dSICarService);
                    ((Activator)Activator.this).carMenus.serviceProcessor.createServiceListener();
                    if (((Activator)Activator.this).carMenus.dsiAudioManagement != null) {
                        ((Activator)Activator.this).carMenus.serviceProcessor.createAudioManagementListener();
                    }
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393498);
                    return dSICarService;
                }
                if (this.deviceName.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                    DSIAudioManagement dSIAudioManagement = (DSIAudioManagement)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSIAudioManagement((DSIAudioManagement)dSIAudioManagement);
                    if (((Activator)Activator.this).carMenus.serviceProcessor != null) {
                        ((Activator)Activator.this).carMenus.serviceProcessor.createAudioManagementListener();
                    }
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393499);
                    return dSIAudioManagement;
                }
                return null;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                this.deviceName = serviceReference.getProperty((String)"DEVICE_NAME");
                ((Activator)Activator.this).bundleContext.ungetService((ServiceReference)serviceReference);
                if (((Activator)Activator.this).carMenus != null) {
                    if (object.equals((Object)((Activator)Activator.this).carMenus.getDSICarParking())) {
                        Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393493);
                        ((Activator)Activator.this).carMenus.setDSICarParking(null);
                    }
                }
                else {
                    if (object.equals((Object)((Activator)Activator.this).carMenus.getDSICarService())) {
                        Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393507);
                        ((Activator)Activator.this).carMenus.setDSICarService(null);
                    }
                    else {
                        if (object.equals((Object)((Activator)Activator.this).carMenus.getDSIAudioManagement())) {
                            Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (String)"DSIAudioManagement removed");
                            ((Activator)Activator.this).carMenus.setDSIAudioManagement(null);
                        }
                    }
                }
            }
        });
        this.serviceTracker.open();
    }

    protected void initTracker() {
        String string = "(| (objectClass=de.audi.dsi.base.DSIBase)(objectClass=" + (org.dsi.ifc.carclimate.DSICarClimate.class).getName() + ")(objectClass=" + (org.dsi.ifc.carcomfort.DSICarComfort.class).getName() + ")(objectClass=" + (org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControl.class).getName() + ")(objectClass=" + (org.dsi.ifc.carlight.DSICarLight.class).getName() + ")(objectClass=" + (org.dsi.ifc.carkombi.DSICarKombi.class).getName() + ")(objectClass=" + (org.dsi.ifc.browser.DSIBrowser.class).getName() + ")(objectClass=" + (org.dsi.ifc.cardriverassistance.DSICarDriverAssistance.class).getName() + "))";
        Filter filter = null;
        try {
            filter = this.bundleContext.createFilter((String)string);
        }
        catch (Exception exception) {
            System.out.println((String)"##########  Filter-Exception");
            exception.printStackTrace();
        }
        this.serviceTracker = new ServiceTracker((BundleContext)this.bundleContext, (Filter)filter, (ServiceTrackerCustomizer)new ServiceTrackerCustomizer(){
            Object deviceName;

            public Object addingService(ServiceReference serviceReference) {
                this.deviceName = serviceReference.getProperty((String)"DEVICE_NAME");
                if (this.deviceName.equals((Object)(org.dsi.ifc.carclimate.DSICarClimate.class).getName())) {
                    DSICarClimate dSICarClimate = (DSICarClimate)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSICarClimate((DSICarClimate)dSICarClimate);
                    ((Activator)Activator.this).carMenus.climateProcessor.createClimateListener();
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393494);
                    Hashtable hashtable = new Hashtable();
                    hashtable.put((Object)"moduleID", (Object)new Integer((int)6));
                    ((Activator)Activator.this).bundleContext.registerService((String)(de.audi.atip.sds.SDSApplication.class).getName(), (Object)new SDSApplication(){

                        public int[] getCommands() {
                            return null;
                        }

                        public void processCommand(int n, String string, String string2) {
                        }

                        public void sessionEnded() {
                            try {
                                Activator.this.carMenus.lcDSIClimate.log((int)1000000, (String)"ClimateProcessor: dsiCarClimate.setBlowerLowering(false)");
                                Activator.this.carMenus.dsiCarClimate.setBlowerLowering((boolean)false);
                            }
                            catch (DSIFatalException dSIFatalException) {
                                Activator.this.carMenus.logChannel.log((int)10000, (String)"ERR: ClimateProcessor.setBlowerLowering: %1", (Throwable)dSIFatalException);
                            }
                            catch (DSINonFatalException dSINonFatalException) {
                                Activator.this.carMenus.logChannel.log((int)10000, (String)"ERR: ClimateProcessor.setBlowerLowering: %1", (Throwable)dSINonFatalException);
                            }
                        }

                        public void pttTyped() {
                            try {
                                Activator.this.carMenus.lcDSIClimate.log((int)1000000, (String)"ClimateProcessor: dsiCarClimate.setBlowerLowering(true)");
                                Activator.this.carMenus.dsiCarClimate.setBlowerLowering((boolean)true);
                            }
                            catch (DSIFatalException dSIFatalException) {
                                Activator.this.carMenus.logChannel.log((int)10000, (String)"ERR: ClimateProcessor.setBlowerLowering: %1", (Throwable)dSIFatalException);
                            }
                            catch (DSINonFatalException dSINonFatalException) {
                                Activator.this.carMenus.logChannel.log((int)10000, (String)"ERR: ClimateProcessor.setBlowerLowering: %1", (Throwable)dSINonFatalException);
                            }
                        }

                        public boolean isPTTBlocked() {
                            return false;
                        }

                        public String getStatus(int n) {
                            return null;
                        }
                    }, (Dictionary)hashtable);
                    return dSICarClimate;
                }
                if (this.deviceName.equals((Object)(org.dsi.ifc.carcomfort.DSICarComfort.class).getName())) {
                    DSICarComfort dSICarComfort = (DSICarComfort)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSICarComfort((DSICarComfort)dSICarComfort);
                    ((Activator)Activator.this).carMenus.comfortProcessor.createComfortListener();
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393495);
                    return dSICarComfort;
                }
                if (this.deviceName.equals((Object)(org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControl.class).getName())) {
                    DSICarSuspensionControl dSICarSuspensionControl = (DSICarSuspensionControl)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSICarSuspensionControl((DSICarSuspensionControl)dSICarSuspensionControl);
                    ((Activator)Activator.this).carMenus.suspensionControlProcessor.createSuspensionControlListener();
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393496);
                    return dSICarSuspensionControl;
                }
                if (this.deviceName.equals((Object)(org.dsi.ifc.carlight.DSICarLight.class).getName())) {
                    DSICarLight dSICarLight = (DSICarLight)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSICarLight((DSICarLight)dSICarLight);
                    ((Activator)Activator.this).carMenus.lightProcessor.createLightListener();
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393497);
                    return dSICarLight;
                }
                if (this.deviceName.equals((Object)(org.dsi.ifc.carkombi.DSICarKombi.class).getName())) {
                    DSICarKombi dSICarKombi = (DSICarKombi)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSICarKombi((DSICarKombi)dSICarKombi);
                    ((Activator)Activator.this).carMenus.combiProcessor.createCombiListener();
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393500);
                    return dSICarKombi;
                }
                if (this.deviceName.equals((Object)(org.dsi.ifc.cardriverassistance.DSICarDriverAssistance.class).getName())) {
                    DSICarDriverAssistance dSICarDriverAssistance = (DSICarDriverAssistance)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setDSICarDriverAssistance((DSICarDriverAssistance)dSICarDriverAssistance);
                    ((Activator)Activator.this).carMenus.driverAssistanceProcessor.createFASListener();
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393501);
                    return dSICarDriverAssistance;
                }
                Integer n;
                if (this.deviceName.equals((Object)(org.dsi.ifc.browser.DSIBrowser.class).getName()) && (n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE")) != null && n.intValue() == 0) {
                    DSIBrowser dSIBrowser = (DSIBrowser)((Activator)Activator.this).bundleContext.getService((ServiceReference)serviceReference);
                    ((Activator)Activator.this).carMenus.setBrowserHandler((BrowserHandler)((Activator)Activator.this).browserHandler);
                    ((Activator)Activator.this).browserHandler.setBrowserDSI((DSIBrowser)dSIBrowser);
                    ((Activator)Activator.this).browserHandler.setLabels((LabelModelApp)((Activator)Activator.this).carMenus.modelBank.carManualTitleLabel, null);
                    ((Activator)Activator.this).browserHandler.setModels(null, (ChoiceModelApp)((Activator)Activator.this).carMenus.modelBank.carManualSKSEChoice, (ChoiceModelApp)((Activator)Activator.this).carMenus.modelBank.carManualSKSWChoice, (ChoiceModelApp)((Activator)Activator.this).carMenus.modelBank.carManualSkneChoice, (ChoiceModelApp)((Activator)Activator.this).carMenus.modelBank.carManualSidebarChoice, (ButtonModelApp)((Activator)Activator.this).carMenus.modelBank.carManualCancelButton, (ButtonModelApp)((Activator)Activator.this).carMenus.modelBank.carManualReloadButton, (ButtonModelApp)((Activator)Activator.this).carMenus.modelBank.carManualBookmarkButton, (ButtonModelApp)((Activator)Activator.this).carMenus.modelBank.carManualInternetButton);
                    ((Activator)Activator.this).browserHandler.setRangeModels((RangeModelApp)((Activator)Activator.this).carMenus.modelBank.carManualMagificationRange);
                    ((Activator)Activator.this).browserHandler.setZoomLabel((LabelModelApp)((Activator)Activator.this).carMenus.modelBank.carManualZoomLabel);
                    ((Activator)Activator.this).browserHandler.setManualEntryChoice((ChoiceModelApp)((Activator)Activator.this).carMenus.modelBank.carManualEntryChoice);
                    if (!((Activator)Activator.this).carMenus.basicSystem) {
                        ((Activator)Activator.this).browserHandler.setSKAvailableChoice((ChoiceModelApp)((Activator)Activator.this).carMenus.modelBank.carSkManualAvailableChoice);
                    }
                    ((Activator)Activator.this).browserDSI = (DSIBrowser)dSIBrowser;
                    ((Activator)Activator.this).browserHandler.setNotifications();
                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393502);
                    return dSIBrowser;
                }
                return null;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                this.deviceName = serviceReference.getProperty((String)"DEVICE_NAME");
                ((Activator)Activator.this).bundleContext.ungetService((ServiceReference)serviceReference);
                if (((Activator)Activator.this).carMenus != null) {
                    if (object.equals((Object)((Activator)Activator.this).carMenus.getDSICarClimate())) {
                        Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393503);
                        ((Activator)Activator.this).carMenus.setDSICarClimate(null);
                    }
                    else {
                        if (object.equals((Object)((Activator)Activator.this).carMenus.getDSICarComfort())) {
                            Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393504);
                            ((Activator)Activator.this).carMenus.setDSICarComfort(null);
                        }
                        else {
                            if (object.equals((Object)((Activator)Activator.this).carMenus.getDSICarSuspensionControl())) {
                                Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393505);
                                ((Activator)Activator.this).carMenus.setDSICarSuspensionControl(null);
                            }
                            else {
                                if (object.equals((Object)((Activator)Activator.this).carMenus.getDSICarLight())) {
                                    Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393506);
                                    ((Activator)Activator.this).carMenus.setDSICarLight(null);
                                }
                                else {
                                    if (object.equals((Object)((Activator)Activator.this).carMenus.getDSICarKombi())) {
                                        Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393508);
                                        ((Activator)Activator.this).carMenus.setDSICarKombi(null);
                                    }
                                    else {
                                        if (object.equals((Object)((Activator)Activator.this).carMenus.getDSICarDriverAssistance())) {
                                            Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393509);
                                            ((Activator)Activator.this).carMenus.setDSICarDriverAssistance(null);
                                        }
                                        else {
                                            if (object.equals((Object)((Activator)Activator.this).browserDSI)) {
                                                Integer n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE");
                                                if (n != null) {
                                                    if (n.intValue() == 0) {
                                                        Activator.getLogChannel((String)"App.CarMenus.DSI").log((int)1000000, (int)393510);
                                                        ((Activator)Activator.this).carMenus.setBrowserHandler(null);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        });
        this.serviceTracker.open();
    }

    static LogChannel getLogChannel(String string) {
        return Framework.getLogChannel((String)string);
    }

    void registerDSIListener(final int n) {
        switch (n) {
            case 1: {
                if (this.serviceRegistrationClimateListener != null) {
                    return;
                }
                final Hashtable hashtable = new Hashtable();
                hashtable.put("DEVICE_NAME", DSICarClimateListener.class.getName());
                hashtable.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.climateProcessor != null) {
                    this.serviceRegistrationClimateListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.climateProcessor, hashtable);
                    break;
                }
                break;
            }
            case 2: {
                if (this.serviceRegistrationComfortListener != null) {
                    return;
                }
                final Hashtable hashtable2 = new Hashtable();
                hashtable2.put("DEVICE_NAME", DSICarComfortListener.class.getName());
                hashtable2.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.comfortProcessor != null) {
                    this.serviceRegistrationComfortListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.comfortProcessor, hashtable2);
                    break;
                }
                break;
            }
            case 3: {
                if (this.serviceRegistrationParkingListener != null) {
                    return;
                }
                final Hashtable hashtable3 = new Hashtable();
                hashtable3.put("DEVICE_NAME", DSICarParkingSystemListener.class.getName());
                hashtable3.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.parkingProcessor != null) {
                    this.serviceRegistrationParkingListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.parkingProcessor, hashtable3);
                    break;
                }
                break;
            }
            case 4: {
                if (this.serviceRegistrationSuspensionControlListener != null) {
                    return;
                }
                final Hashtable hashtable4 = new Hashtable();
                hashtable4.put("DEVICE_NAME", DSICarSuspensionControlListener.class.getName());
                hashtable4.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.suspensionControlProcessor != null) {
                    this.serviceRegistrationSuspensionControlListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.suspensionControlProcessor, hashtable4);
                    break;
                }
                break;
            }
            case 5: {
                if (this.serviceRegistrationLightListener != null) {
                    return;
                }
                final Hashtable hashtable5 = new Hashtable();
                hashtable5.put("DEVICE_NAME", DSICarLightListener.class.getName());
                hashtable5.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.lightProcessor != null) {
                    this.serviceRegistrationLightListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.lightProcessor, hashtable5);
                    break;
                }
                break;
            }
            case 6: {
                if (this.serviceRegistrationServiceListener != null) {
                    return;
                }
                final Hashtable hashtable6 = new Hashtable();
                hashtable6.put("DEVICE_NAME", DSICarServiceListener.class.getName());
                hashtable6.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.serviceProcessor != null) {
                    this.serviceRegistrationServiceListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.serviceProcessor, hashtable6);
                    break;
                }
                break;
            }
            case 11: {
                if (this.serviceRegistrationAudioMgmtListener != null) {
                    return;
                }
                final Hashtable hashtable7 = new Hashtable();
                hashtable7.put("DEVICE_NAME", DSIAudioManagementListener.class.getName());
                hashtable7.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.serviceProcessor != null) {
                    this.serviceRegistrationServiceListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.serviceProcessor, hashtable7);
                    break;
                }
                break;
            }
            case 7: {
                if (this.serviceRegistrationKombiListener != null) {
                    return;
                }
                final Hashtable hashtable8 = new Hashtable();
                hashtable8.put("DEVICE_NAME", DSICarKombiListener.class.getName());
                hashtable8.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.combiProcessor != null) {
                    this.serviceRegistrationKombiListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.combiProcessor, hashtable8);
                    break;
                }
                break;
            }
            case 8: {
                if (this.serviceRegistrationDriverAssistanceListener != null) {
                    return;
                }
                final Hashtable hashtable9 = new Hashtable();
                hashtable9.put("DEVICE_NAME", DSICarDriverAssistanceListener.class.getName());
                hashtable9.put("DEVICE_INSTANCE", new Integer(0));
                if (this.carMenus.driverAssistanceProcessor != null) {
                    this.serviceRegistrationDriverAssistanceListener = super.bundleContext.registerService(DSIListener.class.getName(), this.carMenus.driverAssistanceProcessor, hashtable9);
                    break;
                }
                break;
            }
            case 10: {
                if (this.serviceRegistrationBrowser != null) {
                    return;
                }
                final Hashtable hashtable10 = new Hashtable();
                hashtable10.put("DEVICE_NAME", DSIBrowserListener.class.getName());
                hashtable10.put("DEVICE_INSTANCE", new Integer(0));
                if (this.browserHandler != null) {
                    this.serviceRegistrationBrowserListener = super.bundleContext.registerService(DSIListener.class.getName(), this.browserHandler, hashtable10);
                    break;
                }
                break;
            }
        }
    }

}

