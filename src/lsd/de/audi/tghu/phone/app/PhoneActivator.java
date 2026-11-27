/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.interapp.ADBHMIAppService;
import de.audi.atip.interapp.BluetoothService;
import de.audi.atip.interapp.PhoneService;
import de.audi.atip.irc.InfotainmentRecorder;
import de.audi.atip.log.LogChannel;
import de.audi.atip.power.PowerManager;
import de.audi.atip.sds.GCFList;
import de.audi.atip.sds.SDSService;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.phone.app.AudioHandler;
import de.audi.tghu.phone.app.CallListListener;
import de.audi.tghu.phone.app.CallRelatedListener;
import de.audi.tghu.phone.app.PhoneActionProxyImpl;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneDiag;
import de.audi.tghu.phone.app.PhoneHMIApplication;
import de.audi.tghu.phone.app.RingtoneHandler;
import de.audi.tghu.phone.app.SetupListener;
import de.audi.tghu.phone.app.StorageAccess;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.adb.AddressBookHandler;
import de.audi.tghu.phone.app.adb.combi.AddressBookCombiHandler;
import de.audi.tghu.phone.app.common.Const;
import de.audi.tghu.phone.app.common.PhoneBTGateway;
import de.audi.tghu.phone.app.common.PhoneServiceImpl;
import de.audi.tghu.phone.app.sds.PhoneSDSHandler;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;
import de.audi.tghu.phone.app.sms.SMSDiag;
import de.audi.tghu.phone.app.sms.SMSHandler;
import de.audi.tghu.phone.app.sms.SMSListener;
import de.audi.tghu.waveplayer.RingTonePlayer;
import de.audi.tghu.waveplayer.WavePlayer;
import de.audi.tghu.waveplayer.WavePlayerImpl;
import de.audi.tghu.waveplayer.WavePlayerListener;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.addressbook.DSIAddressbook;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.calllists.DSICallLists;
import org.dsi.ifc.sms.DSISMS;
import org.dsi.ifc.telephone.DSITelephone;
import org.dsi.ifc.waveplayer.DSIWavePlayer;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class PhoneActivator
extends AbstractActivator
implements ServiceTrackerCustomizer {
    protected PhoneApplication phoneApplication;
    protected PhoneActionProxyImpl phoneActionProxy;
    protected PhoneHMIApplication phoneHMIApplication;
    private StorageAccess storageAccess;
    private PhoneSDSProxy sdsProxy;
    private PhoneSDSHandler sdsHandler;
    private AddressBookHandler adbHandler;
    private PhoneBTGateway btGateway;
    private SMSHandler smsHandler;
    private SMSListener smsListener;
    private AddressBookCombiHandler combiHandler;
    private LogChannel app;
    private LogChannel mod;
    private LogChannel audio;
    private LogChannel sds;
    private LogChannel hmi;
    private LogChannel set;
    private LogChannel phone;
    private LogChannel list;
    private LogChannel adb;
    private LogChannel sms;
    private LogChannel proxy;
    private LogChannel freq;
    private LogChannel bench;
    private ServiceRegistration phoneHMIApplicationSR;
    private ServiceRegistration phoneActionProxySR;
    private ServiceRegistration swDiagnosisSR;
    private ServiceRegistration swSmsDiagnosisSR;
    private ServiceRegistration sdsSR;
    private ServiceRegistration phoneSR;
    private ServiceRegistration messageListenerSR;
    private ServiceRegistration telephoneListenerSR;
    private ServiceRegistration callListListenerSR;
    private ServiceRegistration smsListenerSR;
    private ServiceRegistration audioManagementListenerSR;
    private ServiceRegistration hmiAudioManagementListenerSR;
    private ServiceRegistration wavePlayerListenerSR;
    private ServiceRegistration adbListenerSR;
    private ServiceReference dsiAdrSR;
    private ServiceRegistration combiADBListenerSR;
    private ServiceRegistration powerEventListenerSR;
    private ServiceReference dsiAdrCombiSR;
    private ServiceRegistration btServiceSR;
    private ServiceRegistration sRegDSIWavePlayerListenerRingTone;
    private ServiceRegistration sRegDSIWavePlayerListenerSystemTone;
    private ServiceRegistration sRegWavePlayer;
    private ServiceTracker dsiADBTracker;
    private ServiceTracker dsiAudioTracker;
    private ServiceTracker dsiCallListTracker;
    private ServiceTracker dsiPhoneTracker;
    private ServiceTracker dsiSMSTracker;
    private ServiceTracker btServiceTracker;
    private ServiceTracker wavePlayerTracker;
    private ServiceTracker sdsTracker;
    private ServiceTracker adbHMITracker;
    private ServiceTracker trackerDSIWavePlayer;
    protected DSIAddressbook adrBook;
    protected DSIAddressbook adrBookCombi;
    protected DSICallLists callLists;
    protected DSISMS dsiSMS;
    protected DSITelephone telephone;
    private DSIAudioManagement audioManagement;
    private PhoneService phoneService;
    private CallListListener callListListener;
    private TelephoneListener telephoneListener;
    private AudioHandler audioManagementHandler;
    private RingtoneHandler ringtoneHandler;
    private CallRelatedListener callRelatedListener;
    protected SetupListener setupListener;
    private ServiceReference audioDSIServiceReference;

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        super.logTimestamp((String)"Before Activator");
        this.initLogMessages((int)3);
        this.bundleContext = bundleContext;
        this.initLogChannels();
        this.storageAccess = new StorageAccess((LogChannel)this.set, (StorageManager)Framework.getStorageManager());
        this.phoneActionProxy = new PhoneActionProxyImpl((LogChannel)this.proxy);
        HMIService hMIService = Framework.getHMIService();
        this.sdsProxy = PhoneSDSProxy.getInstance((LogChannel)this.sds, (HMIService)hMIService);
        this.sdsHandler = PhoneSDSProxy.getInstance().getSDSHandler();
        this.phoneApplication = PhoneApplication.getInstance((LogChannel)this.app, (LogChannel)this.phone, (LogChannel)this.list, (LogChannel)this.mod, (LogChannel)this.freq);
        this.phoneHMIApplication = PhoneHMIApplication.getInstance((LogChannel)this.hmi, (HMIService)hMIService);
        this.adbHandler = AddressBookHandler.getInstance((PhoneActivator)this);
        this.combiHandler = AddressBookCombiHandler.getInstance();
        this.btGateway = PhoneBTGateway.getInstance((LogChannel)this.app);
        this.phoneService = PhoneServiceImpl.getInstance((LogChannel)this.app);
        this.smsHandler = new SMSHandler((LogChannel)this.sms, (StorageAccess)this.storageAccess, (HMIService)hMIService);
        this.initListeners((HMIService)hMIService, (PowerManager)Framework.getPowerManager(), (InfotainmentRecorder)Framework.getInfotainmentrecorder());
        this.registerServices((BundleContext)bundleContext);
        this.initTrackers((BundleContext)bundleContext);
        super.logTimestamp((String)"After Activator");
    }

    private void initTrackers(BundleContext bundleContext) {
        this.dsiADBTracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.DSI_ADDB_NAME, (ServiceTrackerCustomizer)this);
        this.dsiADBTracker.open();
        this.dsiAudioTracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.DSI_AUDIO_NAME, (ServiceTrackerCustomizer)this);
        this.dsiAudioTracker.open();
        this.dsiPhoneTracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.DSI_TELEPHONE_NAME, (ServiceTrackerCustomizer)this);
        this.dsiPhoneTracker.open();
        this.dsiCallListTracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.DSI_CALL_LIST_NAME, (ServiceTrackerCustomizer)this);
        this.dsiCallListTracker.open();
        this.dsiSMSTracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.DSI_SMS_NAME, (ServiceTrackerCustomizer)this);
        this.dsiSMSTracker.open();
        this.wavePlayerTracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.WAVE_PLAYER_NAME, (ServiceTrackerCustomizer)this);
        this.wavePlayerTracker.open();
        this.sdsTracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.SDS_SERVICE_NAME, (ServiceTrackerCustomizer)this);
        this.sdsTracker.open();
        this.btServiceTracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.BT_SERVICE_NAME, (ServiceTrackerCustomizer)this);
        this.btServiceTracker.open();
        this.adbHMITracker = new ServiceTracker((BundleContext)bundleContext, (String)Const.ADB_HMI_SERVICE_NAME, (ServiceTrackerCustomizer)this);
        this.adbHMITracker.open();
        Framework.getJDSIAdmin().startDSIService((String)Const.DSI_AUDIO_NAME, (int)0);
        Framework.getJDSIAdmin().startDSIService((String)Const.DSI_TELEPHONE_NAME, (int)0);
        Framework.getJDSIAdmin().startDSIService((String)Const.DSI_ADDB_NAME, (int)1);
        Framework.getJDSIAdmin().startDSIService((String)Const.DSI_ADDB_NAME, (int)3);
        Framework.getJDSIAdmin().startDSIService((String)Const.DSI_CALL_LIST_NAME, (int)0);
        Framework.getJDSIAdmin().startDSIService((String)Const.DSI_SMS_NAME, (int)0);
        String string = (org.dsi.ifc.waveplayer.DSIWavePlayer.class).getName();
        this.trackerDSIWavePlayer = new ServiceTracker((BundleContext)bundleContext, (String)string, (ServiceTrackerCustomizer)this);
        this.trackerDSIWavePlayer.open();
        Framework.getJDSIAdmin().startDSIService((String)string, (int)0);
        Framework.getJDSIAdmin().startDSIService((String)string, (int)1);
    }

    private void registerServices(BundleContext bundleContext) {
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AppPhone");
        this.phoneHMIApplicationSR = bundleContext.registerService((String)Const.HMI_CLASS_NAME, (Object)this.phoneHMIApplication, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"moduleID", (Object)new Integer((int)3));
        this.phoneActionProxySR = bundleContext.registerService((String)Const.ACTION_PROXY_NAME, (Object)this.phoneActionProxy, (Dictionary)hashtable);
        this.swDiagnosisSR = bundleContext.registerService((String)Const.DIAG_GATEWAY_NAME, (Object)new PhoneDiag((PhoneActivator)this), null);
        this.swSmsDiagnosisSR = this.bundleContext.registerService((String)Const.DIAG_GATEWAY_NAME, (Object)new SMSDiag((SMSHandler)this.smsHandler, (SMSListener)this.smsListener), null);
        this.app.log((int)10000000, (int)197704, (Object)Const.PHONE_SERVICE_NAME);
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AppPhone");
        this.phoneSR = bundleContext.registerService((String)Const.PHONE_SERVICE_NAME, (Object)this.phoneService, (Dictionary)hashtable);
        this.app.log((int)10000000, (int)197705, (Object)Const.MESSAGE_LISTENER_NAME);
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AppPhone");
        this.messageListenerSR = bundleContext.registerService((String)Const.MESSAGE_LISTENER_NAME, (Object)this.setupListener, (Dictionary)hashtable);
        String string = (org.dsi.ifc.base.DSIListener.class).getName();
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)Const.TELEPHONE_LISTENER_NAME);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.telephoneListenerSR = bundleContext.registerService((String)string, (Object)this.telephoneListener, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)Const.CALL_LIST_LISTENER_NAME);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.callListListenerSR = bundleContext.registerService((String)string, (Object)this.callListListener, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)Const.SMS_LISTENER_NAME);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.smsListenerSR = bundleContext.registerService((String)string, (Object)this.smsListener, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)Const.AUDIOMANAGEMENT_LISTENER_NAME);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.audioManagementListenerSR = bundleContext.registerService((String)string, (Object)this.audioManagementHandler, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"CLIENT_ID", (Object)new Integer((int)5));
        this.hmiAudioManagementListenerSR = bundleContext.registerService((String)(de.audi.atip.interapp.HMIAudioManagementListener.class).getName(), (Object)this.audioManagementHandler, (Dictionary)hashtable);
        this.wavePlayerListenerSR = bundleContext.registerService((String)string, (Object)this.ringtoneHandler, null);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)Const.ADB_LISTENER_NAME);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)1));
        this.adbListenerSR = bundleContext.registerService((String)string, (Object)this.adbHandler, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)Const.ADB_LISTENER_NAME);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)3));
        this.combiADBListenerSR = bundleContext.registerService((String)string, (Object)this.combiHandler, (Dictionary)hashtable);
        hashtable = new Hashtable();
        this.powerEventListenerSR = bundleContext.registerService((String)(de.audi.atip.power.PowerEventListener.class).getName(), (Object)this.telephoneListener, (Dictionary)hashtable);
        String string2 = (org.dsi.ifc.waveplayer.DSIWavePlayerListener.class).getName();
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)string2);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.sRegDSIWavePlayerListenerRingTone = bundleContext.registerService((String)string, (Object)WavePlayerImpl.getInstance().getRingToneListener(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)string2);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)1));
        this.sRegDSIWavePlayerListenerSystemTone = bundleContext.registerService((String)string, (Object)WavePlayerImpl.getInstance().getSystemToneListener(), (Dictionary)hashtable);
    }

    protected void initListeners(HMIService hMIService, PowerManager powerManager, InfotainmentRecorder infotainmentRecorder) {
        this.callRelatedListener = CallRelatedListener.getInstance((LogChannel)this.hmi);
        this.setupListener = SetupListener.getInstance((LogChannel)this.set, (StorageAccess)this.storageAccess, (SMSHandler)this.smsHandler);
        this.ringtoneHandler = RingtoneHandler.getInstance((LogChannel)this.audio, (HMIService)hMIService);
        this.audioManagementHandler = AudioHandler.getInstance((LogChannel)this.audio);
        this.telephoneListener = TelephoneListener.getInstance((LogChannel)this.app, (LogChannel)this.phone, (LogChannel)this.set, (LogChannel)this.freq, (LogChannel)this.bench, (HMIService)hMIService, (PowerManager)powerManager, (InfotainmentRecorder)infotainmentRecorder);
        this.callListListener = CallListListener.getInstance((LogChannel)this.list);
        this.smsListener = SMSListener.getInstance((LogChannel)this.sms, (SMSHandler)this.smsHandler);
    }

    protected void initLogChannels() {
        this.app = this.getLogChannel((String)"App.Phone.Main");
        this.mod = this.getLogChannel((String)"App.Phone.Models");
        this.audio = this.getLogChannel((String)"App.Phone.Audio");
        this.hmi = this.getLogChannel((String)"App.Phone.HMI");
        this.sds = this.getLogChannel((String)"App.Phone.SDS");
        this.set = this.getLogChannel((String)"App.Phone.Setup");
        this.phone = this.getLogChannel((String)"App.Phone.Phone");
        this.list = this.getLogChannel((String)"App.Phone.List");
        this.sms = this.getLogChannel((String)"App.Phone.SMS");
        this.adb = this.getLogChannel((String)"App.Phone.ADB");
        this.proxy = this.getLogChannel((String)"App.Phone.Proxy");
        this.freq = this.getLogChannel((String)"App.Phone.Frequent");
        this.bench = this.getLogChannel((String)"Ext.Benchmark");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.releaseSDSProxy();
        this.releaseAdr((BundleContext)bundleContext);
        this.releaseWavePlayer();
        this.clearNotifications();
        this.stopListeners();
        this.unregisterServices();
        this.closeTrackers();
        this.removeLogChannels();
        this.phoneApplication.stop();
        this.phoneHMIApplication.stop();
        this.bundleContext = null;
        super.stop((BundleContext)bundleContext);
    }

    private void releaseSDSProxy() {
        if (this.sdsProxy != null) {
            this.sdsProxy.stop();
        }
    }

    private void releaseAdr(BundleContext bundleContext) {
        if (this.dsiAdrSR != null) {
            bundleContext.ungetService((ServiceReference)this.dsiAdrSR);
            this.dsiAdrSR = null;
        }
        if (this.dsiAdrCombiSR != null) {
            bundleContext.ungetService((ServiceReference)this.dsiAdrCombiSR);
        }
    }

    private void releaseWavePlayer() {
        if (this.sRegWavePlayer != null) {
            this.sRegWavePlayer.unregister();
            this.sRegWavePlayer = null;
        }
        if (this.sRegDSIWavePlayerListenerRingTone != null) {
            this.sRegDSIWavePlayerListenerRingTone.unregister();
            this.sRegDSIWavePlayerListenerRingTone = null;
        }
        if (this.sRegDSIWavePlayerListenerSystemTone != null) {
            this.sRegDSIWavePlayerListenerSystemTone.unregister();
            this.sRegDSIWavePlayerListenerSystemTone = null;
        }
        if (this.trackerDSIWavePlayer != null) {
            this.trackerDSIWavePlayer.close();
            this.trackerDSIWavePlayer = null;
        }
    }

    private void clearNotifications() {
        try {
            this.audioManagement.clearNotification((DSIListener)this.audioManagementHandler);
            this.telephone.clearNotification((DSIListener)this.telephoneListener);
            this.callLists.clearNotification((DSIListener)this.callListListener);
            this.dsiSMS.clearNotification((DSIListener)this.smsListener);
            this.adrBook.clearNotification((DSIListener)this.adbHandler);
            this.adrBookCombi.clearNotification((DSIListener)this.combiHandler);
        }
        catch (DSIFatalException dSIFatalException) {
            this.app.log((int)10000, (int)197706, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.app.log((int)10000, (int)197707, (Throwable)dSINonFatalException);
        }
    }

    private void stopListeners() {
        this.releaseTelephoneListener();
        this.releaseCallListListener();
        this.releaseSMSListener();
        this.releaseAudioManagementHandler();
        this.releaseCallRelatedListener();
        this.releaseSetupListener();
        this.releaseBTGateway();
        this.releaseRingtoneHandler();
    }

    private void releaseCallRelatedListener() {
        if (this.callRelatedListener != null) {
            this.callRelatedListener.stop();
        }
        this.callRelatedListener = null;
    }

    private void releaseSetupListener() {
        if (this.setupListener != null) {
            this.setupListener.stop();
        }
        this.setupListener = null;
    }

    private void releaseTelephoneListener() {
        if (this.telephoneListener != null) {
            this.telephoneListener.stop();
        }
        this.telephoneListener = null;
    }

    private void releaseCallListListener() {
        if (this.callListListener != null) {
            this.callListListener.stop();
        }
        this.callListListener = null;
    }

    private void releaseSMSListener() {
        if (this.smsListener != null) {
            this.smsListener.stop();
        }
        this.smsListener = null;
    }

    private void releaseAudioManagementHandler() {
        if (this.audioManagementHandler != null) {
            this.audioManagementHandler.stop();
        }
        this.audioManagementHandler = null;
    }

    private void releaseRingtoneHandler() {
        if (this.ringtoneHandler != null) {
            this.ringtoneHandler.stop();
        }
        this.ringtoneHandler = null;
    }

    private void releaseBTGateway() {
        if (this.btGateway != null) {
            this.btGateway.stop();
        }
        this.btGateway = null;
    }

    private void unregisterServices() {
        this.phoneHMIApplicationSR.unregister();
        this.phoneActionProxySR.unregister();
        this.swDiagnosisSR.unregister();
        this.swSmsDiagnosisSR.unregister();
        this.sdsSR.unregister();
        this.phoneSR.unregister();
        this.messageListenerSR.unregister();
        this.telephoneListenerSR.unregister();
        this.callListListenerSR.unregister();
        this.smsListenerSR.unregister();
        this.audioManagementListenerSR.unregister();
        this.hmiAudioManagementListenerSR.unregister();
        this.wavePlayerListenerSR.unregister();
        this.adbListenerSR.unregister();
        this.combiADBListenerSR.unregister();
        this.powerEventListenerSR.unregister();
        this.callListListenerSR.unregister();
        this.btServiceSR.unregister();
    }

    private void closeTrackers() {
        this.dsiADBTracker.close();
        this.dsiADBTracker = null;
        this.dsiAudioTracker.close();
        this.dsiAudioTracker = null;
        this.dsiCallListTracker.close();
        this.dsiCallListTracker = null;
        this.dsiSMSTracker.close();
        this.dsiSMSTracker = null;
        this.dsiPhoneTracker.close();
        this.dsiPhoneTracker = null;
        this.wavePlayerTracker.close();
        this.wavePlayerTracker = null;
        this.sdsTracker.close();
        this.sdsTracker = null;
        this.btServiceTracker.close();
        this.btServiceTracker = null;
        this.adbHMITracker.close();
        this.adbHMITracker = null;
    }

    private void removeLogChannels() {
        this.app = null;
        this.mod = null;
        this.hmi = null;
        this.sds = null;
        this.set = null;
        this.phone = null;
        this.list = null;
        this.adb = null;
        this.sms = null;
        this.proxy = null;
        this.freq = null;
        this.bench = null;
    }

    protected LogChannel getLogChannel(String string) {
        return Framework.getLogChannel((String)string);
    }

    private DSITelephone addDSITelephoneService(ServiceReference serviceReference) {
        this.bench.log((int)100000, (int)197708);
        DSITelephone dSITelephone = (DSITelephone)this.bundleContext.getService((ServiceReference)serviceReference);
        try {
            dSITelephone.setNotification(new short[]{1, 11, 10, 19, 18, 12, 13, 4, 14, 2, 3, 9, 7, 8, 15, 6, 17, 5, 16, 20, 21}, (DSIListener)this.telephoneListener);
        }
        catch (DSIFatalException dSIFatalException) {
            this.phone.log((int)10000, (String)("%1: cannot register as listener with %2" + dSIFatalException), (Object)Const.DSI_TELEPHONE_NAME);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.phone.log((int)100000, (int)197709, (Object)dSINonFatalException, (Object)Const.DSI_TELEPHONE_NAME);
        }
        return dSITelephone;
    }

    private DSICallLists addDSICallListService(ServiceReference serviceReference) {
        DSICallLists dSICallLists = (DSICallLists)this.bundleContext.getService((ServiceReference)serviceReference);
        try {
            dSICallLists.setNotification(new short[]{4, 5, 2, 3, 1, 8, 6, 7, 9}, (DSIListener)this.callListListener);
            this.phone.log((int)10000000, (int)197710);
        }
        catch (DSIFatalException dSIFatalException) {
            this.phone.log((int)10000, (String)("%1: cannot register as listener with %2" + dSIFatalException), (Object)Const.DSI_CALL_LIST_NAME);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.phone.log((int)100000, (int)197709, (Object)dSINonFatalException, (Object)Const.DSI_CALL_LIST_NAME);
        }
        return dSICallLists;
    }

    private DSISMS addDSISMSService(ServiceReference serviceReference) {
        DSISMS dSISMS = (DSISMS)this.bundleContext.getService((ServiceReference)serviceReference);
        try {
            short[] sArray = new short[]{1, 4, 2, 5, 3, 7, 6};
            dSISMS.setNotification(sArray, (DSIListener)this.smsListener);
            this.phone.log((int)10000000, (int)197711, (Object)GCFList.shortArrayToGCFList(sArray));
        }
        catch (DSIFatalException dSIFatalException) {
            this.phone.log((int)10000, (String)("%1: cannot register as listener with %2" + dSIFatalException), (Object)Const.DSI_SMS_NAME);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.phone.log((int)100000, (int)197709, (Object)dSINonFatalException, (Object)Const.DSI_SMS_NAME);
        }
        return dSISMS;
    }

    private DSIAudioManagement addDSIAudioManagementService(ServiceReference serviceReference) {
        DSIAudioManagement dSIAudioManagement = (DSIAudioManagement)this.bundleContext.getService((ServiceReference)serviceReference);
        return dSIAudioManagement;
    }

    private RingTonePlayer addRingtonePlayerService(ServiceReference serviceReference) {
        RingTonePlayer ringTonePlayer = ((WavePlayer)this.bundleContext.getService((ServiceReference)serviceReference)).getRingTonePlayer();
        ringTonePlayer.setListener((WavePlayerListener)this.ringtoneHandler);
        return ringTonePlayer;
    }

    private DSIWavePlayer addDSIWavePlayer(ServiceReference serviceReference) {
        DSIWavePlayer dSIWavePlayer = (DSIWavePlayer)this.bundleContext.getService((ServiceReference)serviceReference);
        int n = ((Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE")).intValue();
        WavePlayerImpl wavePlayerImpl = WavePlayerImpl.getInstance();
        if (n == 0) {
            wavePlayerImpl.registerRingTonePlayer((DSIWavePlayer)dSIWavePlayer);
        } else if (n == 1) {
            wavePlayerImpl.registerSystemTonePlayer((DSIWavePlayer)dSIWavePlayer);
        }
        if (wavePlayerImpl.areDSIsRegistered()) {
            this.sRegWavePlayer = this.bundleContext.registerService((String)(de.audi.tghu.waveplayer.WavePlayer.class).getName(), (Object)wavePlayerImpl, null);
        }
        return dSIWavePlayer;
    }

    private DSIAddressbook addDSIAddressBookCombi(ServiceReference serviceReference) {
        this.dsiAdrCombiSR = serviceReference;
        DSIAddressbook dSIAddressbook = (DSIAddressbook)this.bundleContext.getService((ServiceReference)serviceReference);
        this.combiHandler.setDSIAdr((DSIAddressbook)dSIAddressbook);
        return dSIAddressbook;
    }

    private void removeDSIAddressBookCombi(ServiceReference serviceReference, DSIAddressbook dSIAddressbook) {
        this.combiHandler.setDSIAdr(null);
        try {
            dSIAddressbook.clearNotification((DSIListener)this.combiHandler);
        }
        catch (Exception exception) {
            this.combiHandler.handleDSIException((Exception)exception, (String)"Exception while trying to unregister as listener.");
        }
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.dsiAdrCombiSR = null;
        this.adrBookCombi = null;
    }

    private DSIAddressbook addDSIAddressBook(ServiceReference serviceReference) {
        this.dsiAdrSR = serviceReference;
        DSIAddressbook dSIAddressbook = (DSIAddressbook)this.bundleContext.getService((ServiceReference)serviceReference);
        this.adbHandler.setDSIAdr((DSIAddressbook)dSIAddressbook);
        return dSIAddressbook;
    }

    private void removeDSIAddressBook(ServiceReference serviceReference, DSIAddressbook dSIAddressbook) {
        this.adbHandler.setDSIAdr(null);
        try {
            dSIAddressbook.clearNotification((DSIListener)this.adbHandler);
        }
        catch (Exception exception) {
            this.adbHandler.handleDSIException((Exception)exception, (String)"Exception while trying to unregister as listener.");
        }
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.dsiAdrSR = null;
        this.adrBook = null;
    }

    public Object addingService(ServiceReference serviceReference) {
        if (serviceReference == null) {
            this.app.log((int)10000, (int)197712);
            return null;
        }
        this.app.log((int)10000000, (int)197713, (Object)serviceReference);
        Object object = this.addingServiceInstance((ServiceReference)serviceReference);
        if (object != null) {
            return object;
        }
        object = this.addingServiceApplication((ServiceReference)serviceReference);
        if (object != null) {
            return object;
        }
        return this.addingServiceDevice((ServiceReference)serviceReference);
    }

    private Object addingServiceInstance(ServiceReference serviceReference) {
        Object object = this.bundleContext.getService((ServiceReference)serviceReference);
        if (object instanceof WavePlayer) {
            RingTonePlayer ringTonePlayer = this.addRingtonePlayerService((ServiceReference)serviceReference);
            this.ringtoneHandler.setRingtonePlayer((RingTonePlayer)ringTonePlayer);
            this.app.log((int)10000000, (int)197714);
            return ringTonePlayer;
        }
        if (object instanceof DSIWavePlayer) {
            this.app.log((int)10000000, (int)197715);
            return this.addDSIWavePlayer((ServiceReference)serviceReference);
        }
        return null;
    }

    private Object addingServiceApplication(ServiceReference serviceReference) {
        String string = (String)serviceReference.getProperty((String)"ApplicationName");
        if (string == null || string.equals((Object)"")) {
            this.app.log((int)100000, (int)197716);
            return null;
        }
        if (string.equals((Object)"AppSDSManager")) {
            return this.addSDSService((ServiceReference)serviceReference);
        }
        if (string.equals((Object)"AppSettings")) {
            BluetoothService bluetoothService = (BluetoothService)this.bundleContext.getService((ServiceReference)serviceReference);
            this.btGateway.setBTService((BluetoothService)bluetoothService);
            this.app.log((int)10000000, (int)197717);
            return bluetoothService;
        }
        if (string.equals((Object)"AddressBookInterHMIAppService")) {
            ADBHMIAppService aDBHMIAppService = (ADBHMIAppService)this.bundleContext.getService((ServiceReference)serviceReference);
            this.adbHandler.setADBHMIService((ADBHMIAppService)aDBHMIAppService);
            this.app.log((int)10000000, (int)197718);
            return aDBHMIAppService;
        }
        return null;
    }

    private SDSService addSDSService(ServiceReference serviceReference) {
        SDSService sDSService = (SDSService)this.bundleContext.getService((ServiceReference)serviceReference);
        PhoneSDSProxy.delaySDS = false;
        this.sdsHandler = PhoneSDSProxy.getInstance().reinitSDS();
        this.sdsHandler.setSDSService((SDSService)sDSService);
        this.app.log((int)10000000, (int)197719);
        this.app.log((int)10000000, (int)197720, (Object)Const.SDS_NAME);
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"moduleID", (Object)new Integer((int)3));
        this.sdsSR = this.bundleContext.registerService((String)Const.SDS_NAME, (Object)this.sdsHandler, (Dictionary)hashtable);
        return sDSService;
    }

    private Object addingServiceDevice(ServiceReference serviceReference) {
        String string = (String)serviceReference.getProperty((String)"DEVICE_NAME");
        if (string == null || string.equals((Object)"")) {
            this.app.log((int)100000, (int)197721);
            return null;
        }
        this.app.log((int)10000000, (int)197722, (Object)string);
        if (string.equals((Object)Const.DSI_TELEPHONE_NAME)) {
            this.telephone = this.addDSITelephoneService((ServiceReference)serviceReference);
            this.phoneApplication.setTelephone((DSITelephone)this.telephone);
            this.app.log((int)10000000, (int)197723);
            return this.telephone;
        }
        if (string.equals((Object)Const.DSI_ADDB_NAME)) {
            Integer n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE");
            if (n != null && n.intValue() == 1) {
                this.adrBook = this.addDSIAddressBook((ServiceReference)serviceReference);
                this.app.log((int)10000000, (int)197724);
                return this.adrBook;
            }
            if (n != null && n.intValue() == 3) {
                this.adrBookCombi = this.addDSIAddressBookCombi((ServiceReference)serviceReference);
                this.app.log((int)10000000, (int)197725);
                return this.adrBookCombi;
            }
        }
        if (string.equals((Object)Const.DSI_CALL_LIST_NAME)) {
            this.callLists = this.addDSICallListService((ServiceReference)serviceReference);
            this.phoneApplication.setCallLists((DSICallLists)this.callLists);
            this.app.log((int)10000000, (int)197726);
            return this.callLists;
        }
        if (string.equals((Object)Const.DSI_SMS_NAME)) {
            this.dsiSMS = this.addDSISMSService((ServiceReference)serviceReference);
            this.smsHandler.setDSISMS((DSISMS)this.dsiSMS);
            this.app.log((int)10000000, (int)197727);
            return this.dsiSMS;
        }
        if (string.equals((Object)Const.DSI_AUDIO_NAME)) {
            this.audioDSIServiceReference = serviceReference;
            this.audioManagement = this.addDSIAudioManagementService((ServiceReference)serviceReference);
            this.audioManagementHandler.setAudioManagement((DSIAudioManagement)this.audioManagement);
            this.app.log((int)10000000, (int)197728);
            return this.audioManagement;
        }
        this.app.log((int)100000, (int)197729, (Object)string);
        return null;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
        this.app.log((int)10000000, (int)197730, (Object)serviceReference, (Object)object);
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        if (serviceReference == null) {
            this.app.log((int)10000, (int)197731);
            return;
        }
        Object object2 = this.bundleContext.getService((ServiceReference)serviceReference);
        if (object2 instanceof WavePlayer) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            this.ringtoneHandler.unsetRingtonePlayer();
            this.app.log((int)10000000, (int)197732, (Object)Const.WAVE_PLAYER_NAME);
            return;
        }
        String string = (String)serviceReference.getProperty((String)"ApplicationName");
        if (string == null) {
            this.app.log((int)100000, (int)197733);
        } else {
            if (string.equals((Object)"AppSDSManager")) {
                this.bundleContext.ungetService((ServiceReference)serviceReference);
                this.sdsHandler.unsetSDSService();
                this.app.log((int)10000000, (int)197732, (Object)"AppSDSManager");
                return;
            }
            if (string.equals((Object)Const.BT_SERVICE_NAME)) {
                this.bundleContext.ungetService((ServiceReference)serviceReference);
                this.btGateway.unsetBTService();
                this.app.log((int)1000000, (int)197732, (Object)Const.BT_SERVICE_NAME);
                return;
            }
            if (string.equals((Object)Const.ADB_HMI_SERVICE_NAME)) {
                this.bundleContext.ungetService((ServiceReference)serviceReference);
                this.adbHandler.setADBHMIService(null);
                this.app.log((int)1000000, (int)197732, (Object)Const.ADB_HMI_SERVICE_NAME);
                return;
            }
        }
        string = (String)serviceReference.getProperty((String)"DEVICE_NAME");
        if (string == null) {
            this.app.log((int)100000, (int)197734);
            return;
        }
        if (string.equals((Object)Const.DSI_ADDB_NAME)) {
            Integer n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE");
            if (n != null && n.intValue() == 1) {
                this.removeDSIAddressBook((ServiceReference)serviceReference, (DSIAddressbook)((DSIAddressbook)object));
            } else if (n != null && n.intValue() == 3) {
                this.removeDSIAddressBookCombi((ServiceReference)serviceReference, (DSIAddressbook)((DSIAddressbook)object));
            }
            this.app.log((int)1000000, (int)197735, (Object)Const.DSI_ADDB_NAME);
        } else if (string.equals((Object)Const.DSI_TELEPHONE_NAME)) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            this.phoneApplication.unsetTelephone();
            this.telephone = null;
            this.app.log((int)1000000, (int)197732, (Object)Const.DSI_TELEPHONE_NAME);
        } else if (string.equals((Object)Const.DSI_CALL_LIST_NAME)) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            this.phoneApplication.unsetCallLists();
            this.callLists = null;
            this.app.log((int)1000000, (int)197732, (Object)Const.DSI_CALL_LIST_NAME);
        } else if (string.equals((Object)Const.DSI_SMS_NAME)) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            this.smsHandler.unsetSMS();
            this.dsiSMS = null;
            this.app.log((int)1000000, (int)197732, (Object)Const.DSI_SMS_NAME);
        } else if (string.equals((Object)Const.DSI_AUDIO_NAME)) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            this.audioManagementHandler.unsetAudioManagement();
            this.audioManagement = null;
            this.app.log((int)1000000, (int)197732, (Object)Const.DSI_AUDIO_NAME);
        } else {
            this.app.log((int)100000, (int)197736, (Object)string);
        }
    }

    public LogChannel getApp() {
        return this.app;
    }

    public LogChannel getMod() {
        return this.mod;
    }

    public LogChannel getAudio() {
        return this.audio;
    }

    public LogChannel getSDS() {
        return this.sds;
    }

    public LogChannel getHMI() {
        return this.hmi;
    }

    public LogChannel getSet() {
        return this.set;
    }

    public LogChannel getPhone() {
        return this.phone;
    }

    public LogChannel getList() {
        return this.list;
    }

    public LogChannel getSMS() {
        return this.sms;
    }

    public LogChannel getADB() {
        return this.adb;
    }

    public LogChannel getProxy() {
        return this.proxy;
    }

    public LogChannel getFreq() {
        return this.freq;
    }

    public LogChannel getBench() {
        return this.bench;
    }

    public PhoneActionProxyImpl getPhoneActionProxy() {
        return this.phoneActionProxy;
    }

    ServiceReference getAudioDSIServiceReference() {
        return this.audioDSIServiceReference;
    }

}

