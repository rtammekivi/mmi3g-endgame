// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tone.app;

import de.audi.atip.storage.StorageManager;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.interapp.PhoneService;
import de.audi.tghu.waveplayer.WavePlayer;
import de.audi.atip.sds.SDSService;
import org.dsi.ifc.navigation.DSINavigation;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystemListener;
import org.dsi.ifc.navigation.DSINavigationListener;
import org.dsi.ifc.sound.DSISoundListener;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystem;
import de.audi.atip.interapp.ToneService;
import de.audi.tghu.tone.app.audio.AudioManager;
import de.audi.atip.interapp.HMIAudioManagementListener;
import org.osgi.framework.ServiceReference;
import org.dsi.ifc.sound.DSISound;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import java.util.Hashtable;
import java.util.Dictionary;
import de.audi.atip.statemachine.ActionProxy;
import org.dsi.ifc.base.DSIListener;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.base.Framework;
import org.osgi.framework.BundleContext;
import de.audi.tghu.tone.app.proxies.HMIApplicationProxy;
import de.audi.tghu.tone.app.proxies.DSIAudioManagementListenerProxy;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import de.audi.atip.base.AbstractAppActivator;

public class ToneActivator extends AbstractAppActivator implements ServiceTrackerCustomizer
{
    private ServiceRegistration sRegDSIAudioListener;
    private ServiceRegistration sRegDSISoundListener;
    private ServiceRegistration sRegDSINavListener;
    private ServiceRegistration sRegDSICarParkingSystemListener;
    private ServiceRegistration sRegHMIApplication;
    private ServiceRegistration sRegActionProxy;
    private ServiceRegistration sRegSwDiagProxy;
    private ServiceRegistration sRegWavePlayer;
    private ServiceRegistration sRegMessageListener;
    private ServiceRegistration sRegSDSApplication;
    private ServiceTracker trackerDSIAudio;
    private ServiceTracker trackerDSISound;
    private ServiceTracker trackerDSINavigation;
    private ServiceTracker trackerDSICarParkingSystem;
    private ServiceTracker trackerSDS;
    private ServiceTracker trackerWavePlayer;
    private ServiceTracker trackerToneService;
    private ServiceTracker trackerPhoneService;
    private ServiceTracker trackerHMIAudioManagementListener;
    private final Logger logger;
    public static final DSIAudioManagementListenerProxy dsiAudioListenerProxy;
    private final HMIApplicationProxy hmiAppProxy;
    private ToneDiag diagnosis;
    private ToneAppBase activeToneApplication;
    private ToneAppTiny toneTiny;
    private ToneAppFull toneFull;
    
    public ToneActivator() {
        this.logger = new Logger();
        this.hmiAppProxy = new HMIApplicationProxy();
    }
    
    public void start(final BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("Before Activator.");
        this.initLogMessages(10);
        this.logTimestamp("After Activator.");
    }
    
    public void startAudio() {
        if (this.getState() != 0) {
            return;
        }
        ATIPServices.init();
        this.logger.app.log(1000000, 655505);
        this.logTimestamp("Before Activator.startAudio()");
        final StorageManager storageManager = Framework.getStorageManager();
        final HMIService hmiService = Framework.getHMIService();
        this.toneTiny = new ToneAppTiny(this.logger, hmiService, storageManager);
        this.activeToneApplication = this.toneTiny;
        this.hmiAppProxy.registerBackend(this.toneTiny);
        this.sRegHMIApplication = this.registerHMIApplication(this.hmiAppProxy);
        ToneActivator.dsiAudioListenerProxy.registerBackend(this.toneTiny.getDSIAudioManagementListener());
        this.sRegDSIAudioListener = this.registerDSIListener(DSIAudioManagementListener.class, ToneActivator.dsiAudioListenerProxy, 0);
        this.sRegDSISoundListener = this.registerDSIListener(DSISoundListener.class, this.toneTiny.soundListener, 0);
        this.trackerDSIAudio = this.startTracker(DSIAudioManagement.class);
        this.trackerDSISound = this.startTracker(DSISound.class);
        this.trackerHMIAudioManagementListener = this.startTracker(HMIAudioManagementListener.class);
        super.startAudio();
        this.logTimestamp("After Activator.startAudio()");
    }
    
    public void startFull() {
        if (this.getState() == 3) {
            return;
        }
        this.logTimestamp("Before Activator.startFull()");
        this.logger.app.log(10000000, 655506);
        final DSIAudioManagement dsiAudio;
        final DSISound dsiSound;
        synchronized (this) {
            this.toneFull = new ToneAppFull(this.toneTiny);
            this.diagnosis = new ToneDiag(this.toneFull);
            this.activeToneApplication = this.toneFull;
            this.hmiAppProxy.registerBackend(this.toneFull);
            ToneActivator.dsiAudioListenerProxy.registerBackend(this.toneFull.getDSIAudioManagementListener());
            dsiAudio = this.toneTiny.getDSIAudio();
            dsiSound = this.toneTiny.getDSISound();
            this.toneTiny = null;
        }
        this.sRegDSINavListener = this.registerDSIListener(DSINavigationListener.class, this.toneFull.naviSample, 0);
        this.sRegDSICarParkingSystemListener = this.registerDSIListener(DSICarParkingSystemListener.class, this.toneFull.dsiCarParkingSystemListener, 0);
        this.trackerDSINavigation = this.startTracker(DSINavigation.class);
        this.trackerSDS = this.startTracker(SDSService.class);
        this.trackerWavePlayer = this.startTracker(WavePlayer.class);
        this.trackerToneService = this.startTracker(ToneService.class);
        this.trackerDSICarParkingSystem = this.startTracker(DSICarParkingSystem.class);
        this.trackerPhoneService = this.startTracker(PhoneService.class);
        this.sRegActionProxy = this.registerActionProxy(this.toneFull);
        this.sRegSwDiagProxy = this.registerFrameworkService(SwDiagnosisGateway.class, this.diagnosis, null);
        this.sRegMessageListener = this.registerFrameworkService(MessageListener.class, this.toneFull, null);
        final Hashtable hashtable = new Hashtable();
        hashtable.put("moduleID", new Integer(10));
        this.sRegSDSApplication = this.registerFrameworkService(SDSApplication.class, this.toneFull.sdsSample, hashtable);
        this.logger.app.log(10000000, 655507, dsiAudio);
        if (dsiAudio != null) {
            this.toneFull.setDSIAudioManagement(dsiAudio);
            this.registerAttrAmAvailable(dsiAudio);
        }
        this.logger.app.log(10000000, 655508, dsiSound);
        if (dsiSound != null) {
            this.toneFull.setDSISound(dsiSound);
        }
        super.startFull();
        this.logTimestamp("After Activator.startFull()");
    }
    
    public void stop(final BundleContext bundleContext) throws Exception {
        this.trackerSDS = this.closeTracker(this.trackerSDS);
        this.trackerDSINavigation = this.closeTracker(this.trackerDSINavigation);
        this.trackerDSIAudio = this.closeTracker(this.trackerDSIAudio);
        this.trackerDSISound = this.closeTracker(this.trackerDSISound);
        this.trackerWavePlayer = this.closeTracker(this.trackerWavePlayer);
        this.trackerToneService = this.closeTracker(this.trackerToneService);
        this.trackerDSICarParkingSystem = this.closeTracker(this.trackerDSICarParkingSystem);
        this.trackerPhoneService = this.closeTracker(this.trackerPhoneService);
        this.trackerHMIAudioManagementListener = this.closeTracker(this.trackerHMIAudioManagementListener);
        this.sRegSwDiagProxy = this.unregister(this.sRegSwDiagProxy);
        this.sRegHMIApplication = this.unregister(this.sRegHMIApplication);
        this.sRegDSISoundListener = this.unregister(this.sRegDSISoundListener);
        this.sRegDSIAudioListener = this.unregister(this.sRegDSIAudioListener);
        this.sRegActionProxy = this.unregister(this.sRegActionProxy);
        this.sRegDSINavListener = this.unregister(this.sRegDSINavListener);
        this.sRegWavePlayer = this.unregister(this.sRegWavePlayer);
        this.sRegMessageListener = this.unregister(this.sRegMessageListener);
        this.sRegSDSApplication = this.unregister(this.sRegSDSApplication);
        this.sRegDSICarParkingSystemListener = this.unregister(this.sRegDSICarParkingSystemListener);
        super.stop(bundleContext);
    }
    
    public Object addingService(final ServiceReference serviceReference) {
        this.logger.app.log(10000000, 655509, serviceReference);
        final Object service = super.bundleContext.getService(serviceReference);
        if (service instanceof HMIAudioManagementListener) {
            try {
                final int clientId = ((Integer)serviceReference.getProperty("CLIENT_ID")).intValue();
                AudioManager.getInstance().register(clientId, (HMIAudioManagementListener)service);
                return service;
            }
            catch (final Exception ex) {
                AudioManager.getInstance().lc.log(1000, 655510, service, ex);
                return null;
            }
        }
        if (this.activeToneApplication != null) {
            if (service instanceof ToneService) {
                return this.activeToneApplication.addService(service);
            }
            if (service instanceof DSICarParkingSystem) {
                try {
                    ((DSICarParkingSystem)service).setNotification((short)1, this.toneFull.dsiCarParkingSystemListener);
                }
                catch (final Exception ex2) {
                    this.logger.dsiaudio.log(1000, 655511, serviceReference, ex2);
                }
                return service;
            }
            synchronized (this) {
                if (service instanceof DSIAudioManagement) {
                    this.registerAttrAmAvailable((DSIAudioManagement)service);
                }
                return this.activeToneApplication.addService(service);
            }
        }
        this.logger.app.log(1000, 655513);
        return null;
    }
    
    public void removedService(final ServiceReference serviceReference, final Object o) {
        this.logger.app.log(10000000, 655514, serviceReference, o);
        if (this.activeToneApplication != null) {
            synchronized (this) {
                this.activeToneApplication.removeService(o);
            }
        } else {
            this.logger.app.log(1000, 655515);
        }
    }
    
    public void modifiedService(final ServiceReference serviceReference, final Object o) {
    }
    
    ServiceRegistration registerDSIListener(final Class clazz, final DSIListener dsiListener, final int n) {
        final String name = clazz.getName();
        final Hashtable hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", name);
        hashtable.put("DEVICE_INSTANCE", new Integer(n));
        this.logger.app.log(10000000, 655516, name, dsiListener, n);
        return super.bundleContext.registerService(DSIListener.class.getName(), dsiListener, hashtable);
    }
    
    private ServiceRegistration registerHMIApplication(final HMIApplication hmiApplication) {
        final Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", "AudioAmplifier");
        return this.registerFrameworkService(HMIApplication.class, hmiApplication, hashtable);
    }
    
    private ServiceRegistration registerActionProxy(final ActionProxy actionProxy) {
        final Hashtable hashtable = new Hashtable();
        hashtable.put("moduleID", new Integer(10));
        return this.registerFrameworkService(ActionProxy.class, actionProxy, hashtable);
    }
    
    private ServiceRegistration registerFrameworkService(final Class clazz, final Object o, final Dictionary dictionary) {
        final String name = clazz.getName();
        this.logger.app.log(10000000, 655517, name);
        return super.bundleContext.registerService(name, o, dictionary);
    }
    
    private ServiceRegistration unregister(final ServiceRegistration serviceRegistration) {
        if (serviceRegistration != null) {
            this.logger.app.log(10000000, 655518, serviceRegistration);
            serviceRegistration.unregister();
        }
        return null;
    }
    
    private ServiceTracker startTracker(final Class clazz) {
        final String name = clazz.getName();
        this.logger.app.log(10000000, 655519, name);
        final ServiceTracker serviceTracker = new ServiceTracker(super.bundleContext, name, this);
        serviceTracker.open();
        if (clazz == DSIAudioManagement.class || clazz == DSISound.class) {
            Framework.getJDSIAdmin().startDSIService(name, 0);
        }
        return serviceTracker;
    }
    
    private ServiceTracker closeTracker(final ServiceTracker serviceTracker) {
        if (serviceTracker != null) {
            this.logger.app.log(10000000, 655520, serviceTracker);
            serviceTracker.close();
        }
        return null;
    }
    
    private void registerAttrAmAvailable(final DSIAudioManagement dsiAudioManagement) {
        try {
            this.logger.dsiaudio.log(1000000, "ToneActivator.registerAttrAmAvailable()");
            dsiAudioManagement.setNotification((short)1, ToneActivator.dsiAudioListenerProxy);
        }
        catch (final Exception ex) {
            this.logger.dsiaudio.log(1000, "ToneActivator.registerAttrAmAvailable( %1 ) failed!", dsiAudioManagement, ex);
        }
    }
    
    static {
        dsiAudioListenerProxy = new DSIAudioManagementListenerProxy();
    }
}
