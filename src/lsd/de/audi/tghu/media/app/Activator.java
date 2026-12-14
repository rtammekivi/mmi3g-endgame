// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app;

import de.audi.atip.sds.SDSApplication;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.power.PowerEventListener;
import org.dsi.ifc.tvtuner.DSITVTuner;
import org.dsi.ifc.bluetooth.DSIBluetooth;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import de.audi.tghu.media.app.source.A2dpConnectionListener;
import org.dsi.ifc.media.DSIMedia;
import de.audi.atip.sds.SDSService;
import org.dsi.ifc.mediarecorder.DSIMediaRecorder;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.base.DSIBase;
import org.osgi.framework.ServiceReference;
import de.audi.atip.interapp.HMIAudioManagementListener;
import java.util.Hashtable;
import org.dsi.ifc.base.DSIListener;
import java.util.Dictionary;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import java.util.ArrayList;
import java.util.List;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import org.osgi.util.tracker.ServiceTracker;
import de.audi.atip.base.AbstractAppActivator;

public class Activator extends AbstractAppActivator implements DSIServiceManager
{
    private static final String[] MEDIA_PLAYER_SVC = new String[] { HMIApplication.class.getName(), ActionProxy.class.getName(), MessageListener.class.getName(), PowerEventListener.class.getName() };
    private ServiceTracker dsiServiceTracker;
    private ServiceTrackerCustomizer dsiDispatcher;
    private ServiceTracker sdsServiceTracker;
    private ServiceTrackerCustomizer sdsDispatcher;
    private ServiceTracker btServiceTracker;
    private MediaPlayer mediaPlayer;
    private ServiceRegistration mediaPlayerSvcReg;
    private ServiceRegistration sdsHandlerSvcReg;
    private SwDiagnosisGateway diagnosisGW;
    private ServiceRegistration diagnosisGWSvcReg;
    private ServiceRegistration powerEventListenerSvcReg;
    private ServiceRegistration hmiAudioManagementListenerSvcReg;
    private List dsiListenerSvcRegistration;
    
    public Activator() {
        this.dsiDispatcher = new DSIDispatcher();
        this.sdsDispatcher = new SDSDispatcher();
        this.dsiListenerSvcRegistration = new ArrayList(16);
    }
    
    public void start(final BundleContext bundleContext) throws Exception {
        try {
            super.start(bundleContext);
            this.logTimestamp("Before Activator");
            this.initLogMessages(2);
            ATIPServices.init();
            this.mediaPlayer = new MediaPlayer(this);
            final String filter = "(| (objectClass=" + DSIMedia.class.getName() + ")(objectClass=" + DSIMediaRecorder.class.getName() + ")(objectClass=" + DSIAudioManagement.class.getName() + ")(objectClass=" + DSITVTuner.class.getName() + ")(objectClass=" + DSIDisplayManagement.class.getName() + "))";
            final Filter dsiFilter = super.bundleContext.createFilter(filter);
            this.dsiServiceTracker = new ServiceTracker(super.bundleContext, dsiFilter, this.dsiDispatcher);
            this.dsiServiceTracker.open();
            this.sdsServiceTracker = new ServiceTracker(super.bundleContext, SDSService.class.getName(), this.sdsDispatcher);
            this.sdsServiceTracker.open();
            final A2dpConnectionListener a2dpListener = new A2dpConnectionListener(this.mediaPlayer, super.bundleContext);
            this.registerDSIListener(DSIBluetoothListener.class.getName(), 0, a2dpListener);
            this.btServiceTracker = new ServiceTracker(super.bundleContext, DSIBluetooth.class.getName(), a2dpListener);
            this.btServiceTracker.open();
            this.mediaPlayerSvcReg = super.bundleContext.registerService(Activator.MEDIA_PLAYER_SVC, this.mediaPlayer, this.createServiceProperties());
            this.diagnosisGW = new MediaDiagnosis(this.mediaPlayer);
            this.diagnosisGWSvcReg = super.bundleContext.registerService(SwDiagnosisGateway.class.getName(), this.diagnosisGW, null);
            this.powerEventListenerSvcReg = super.bundleContext.registerService(PowerEventListener.class.getName(), this.mediaPlayer.powerEventListener, this.createServiceProperties());
            this.logTimestamp("After Activator");
        }
        catch (final Exception ex) {
            ex.printStackTrace();
            throw ex;
        }
    }
    
    public void startAudio() {
        super.startAudio();
        this.mediaPlayer.restoreAudio();
    }
    
    public void startLastmode() {
        super.startLastmode();
        this.mediaPlayer.restoreLastMode();
    }
    
    public void startFull() {
        super.startFull();
        this.mediaPlayer.fullInit();
    }
    
    public void stop(final BundleContext bundleContext) throws Exception {
        this.diagnosisGWSvcReg.unregister();
        this.diagnosisGW = null;
        this.diagnosisGWSvcReg = null;
        if (this.powerEventListenerSvcReg != null) {
            this.powerEventListenerSvcReg.unregister();
            this.powerEventListenerSvcReg = null;
        }
        if (this.hmiAudioManagementListenerSvcReg != null) {
            this.hmiAudioManagementListenerSvcReg.unregister();
            this.hmiAudioManagementListenerSvcReg = null;
        }
        ServiceRegistration serviceRegistration;
        for (int i = this.dsiListenerSvcRegistration.size() - 1; i > 0; --i) {
            (serviceRegistration = (ServiceRegistration)this.dsiListenerSvcRegistration.get(i)).unregister();
            this.dsiListenerSvcRegistration.remove(i);
        }
        this.mediaPlayerSvcReg.unregister();
        this.mediaPlayerSvcReg = null;
        if (this.sdsHandlerSvcReg != null) {
            this.sdsHandlerSvcReg.unregister();
            this.sdsHandlerSvcReg = null;
        }
        this.dsiServiceTracker.close();
        this.dsiServiceTracker = null;
        this.sdsServiceTracker.close();
        this.sdsServiceTracker = null;
        this.btServiceTracker.close();
        this.btServiceTracker = null;
        this.mediaPlayer.getSDSHandler().cleanUp();
        this.mediaPlayer = null;
        ATIPServices.deinit();
        super.stop(bundleContext);
    }
    
    public void registerDSIListener(final String s, final int n, final DSIListener dsiListener) {
        final Dictionary hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", s);
        hashtable.put("DEVICE_INSTANCE", new Integer(n));
        String name;
        if (s.startsWith("de.audi.dsi")) {
            name = s;
        }
        else {
            name = DSIListener.class.getName();
        }
        final ServiceRegistration registration = super.bundleContext.registerService(name, dsiListener, hashtable);
        this.dsiListenerSvcRegistration.add(registration);
    }
    
    public void registerHMIAudioManagementListener(final HMIAudioManagementListener hmiAudioManagementListener) {
        final Dictionary hashtable = new Hashtable();
        hashtable.put("CLIENT_ID", new Integer(1));
        this.hmiAudioManagementListenerSvcReg = super.bundleContext.registerService(HMIAudioManagementListener.class.getName(), hmiAudioManagementListener, hashtable);
    }
    
    private Hashtable createServiceProperties() {
        final Hashtable hashtable = new Hashtable();
        hashtable.put("moduleID", new Integer(this.mediaPlayer.getId()));
        hashtable.put("ApplicationName", "Media");
        return hashtable;
    }
    
    private class DSIDispatcher implements ServiceTrackerCustomizer
    {
        public Object addingService(final ServiceReference serviceReference) {
            final String s = (String)serviceReference.getProperty("DEVICE_NAME");
            if (s == null) {
                Activator.this.mediaPlayer.getLogger().dsi.log(10000000, 131414);
                return null;
            }
            Integer n = (Integer)serviceReference.getProperty("DEVICE_INSTANCE");
            if (n == null) {
                Activator.this.mediaPlayer.getLogger().dsi.log(10000000, 131415);
                n = new Integer(0);
            }
            if (s.equals(DSIAudioManagement.class.getName())) {
                try {
                    final DSIBase dsiBase = (DSIBase)Activator.this.bundleContext.getService(serviceReference);
                    Activator.this.mediaPlayer.registerAudioManager((DSIAudioManagement)dsiBase);
                    return dsiBase;
                }
                catch (final ClassCastException ex) {
                    Activator.this.bundleContext.ungetService(serviceReference);
                    Activator.this.mediaPlayer.getLogger().dsi.log(10000000, 131416);
                    return null;
                }
            }
            if (s.equals(DSIDisplayManagement.class.getName())) {
                final DSIDisplayManagement dsiDisplayManagement = (DSIDisplayManagement)Activator.this.bundleContext.getService(serviceReference);
                Activator.this.mediaPlayer.registerDisplayManager(dsiDisplayManagement);
                return dsiDisplayManagement;
            }
            if (s.equals(DSIMediaRecorder.class.getName())) {
                try {
                    final DSIBase dsiBase2 = (DSIBase)Activator.this.bundleContext.getService(serviceReference);
                    Activator.this.mediaPlayer.registerRecorder((DSIMediaRecorder)dsiBase2);
                    return dsiBase2;
                }
                catch (final ClassCastException ex2) {
                    Activator.this.bundleContext.ungetService(serviceReference);
                    Activator.this.mediaPlayer.getLogger().dsi.log(10000000, 131416);
                    return null;
                }
            }
            final DSIBase dsiBase3 = (DSIBase)Activator.this.bundleContext.getService(serviceReference);
            if (Activator.this.mediaPlayer.registerSource(dsiBase3, n.intValue())) {
                return dsiBase3;
            }
            Activator.this.bundleContext.ungetService(serviceReference);
            return null;
        }
        
        public void modifiedService(final ServiceReference serviceReference, final Object o) {
        }
        
        public void removedService(final ServiceReference serviceReference, final Object o) {
            final String s = (String)serviceReference.getProperty("DEVICE_NAME");
            if (s == null) {
                Activator.this.mediaPlayer.getLogger().dsi.log(10000000, 131414);
                return;
            }
            Integer n = (Integer)serviceReference.getProperty("DEVICE_INSTANCE");
            if (n == null) {
                Activator.this.mediaPlayer.getLogger().dsi.log(10000000, 131415);
                n = new Integer(0);
            }
            if (s.equals(DSIAudioManagement.class.getName())) {
                Activator.this.mediaPlayer.deregisterAudioManager((DSIAudioManagement)o);
                Activator.this.bundleContext.ungetService(serviceReference);
            }
            if (s.equals(DSIMediaRecorder.class.getName())) {
                Activator.this.mediaPlayer.deregisterRecorder((DSIMediaRecorder)o);
                Activator.this.bundleContext.ungetService(serviceReference);
            }
            else {
                Activator.this.mediaPlayer.deregisterSource((DSIBase)o, n.intValue());
                Activator.this.bundleContext.ungetService(serviceReference);
            }
        }
    }
    
    private class SDSDispatcher implements ServiceTrackerCustomizer
    {
        public Object addingService(final ServiceReference serviceReference) {
            final SDSService sdsService = (SDSService)Activator.this.bundleContext.getService(serviceReference);
            Activator.this.mediaPlayer.getLogger().main.log(1000000, 131417);
            final SDSHandler sdsHandler = Activator.this.mediaPlayer.getSDSHandler();
            sdsHandler.registerSDSService(sdsService);
            final Hashtable hashtable = new Hashtable();
            hashtable.put("moduleID", new Integer(Activator.this.mediaPlayer.getId()));
            Activator.this.sdsHandlerSvcReg = Activator.this.bundleContext.registerService(SDSApplication.class.getName(), sdsHandler, hashtable);
            return sdsService;
        }
        
        public void modifiedService(final ServiceReference serviceReference, final Object o) {
        }
        
        public void removedService(final ServiceReference serviceReference, final Object o) {
            Activator.this.mediaPlayer.getSDSHandler().deregisterSDSService((SDSService)o);
            Activator.this.bundleContext.ungetService(serviceReference);
        }
    }
}
