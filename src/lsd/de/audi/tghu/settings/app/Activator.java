/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.interapp.ADBHMIAppService;
import de.audi.atip.interapp.PhoneService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.commandlist.CommandListManager;
import de.audi.tghu.settings.app.AppSettings;
import de.audi.tghu.settings.app.Const;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsDiagGateway;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.SwdlModelAccess;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothConstants;
import de.audi.tghu.settings.app.bluetooth.BluetoothDefaultListener;
import de.audi.tghu.settings.app.bluetooth.BluetoothDiag;
import de.audi.tghu.settings.app.bluetooth.BluetoothHMIApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothListener;
import de.audi.tghu.settings.app.bluetooth.BluetoothSetupListener;
import de.audi.tghu.settings.app.bluetooth.BluetoothStorage;
import de.audi.tghu.settings.app.obex.ObexApplication;
import de.audi.tghu.settings.app.obex.ObexConstants;
import de.audi.tghu.settings.app.obex.ObexDefaultListener;
import de.audi.tghu.settings.app.obex.ObexDiag;
import de.audi.tghu.settings.app.obex.ObexHMIApplication;
import de.audi.tghu.settings.app.obex.ObexHMIListener;
import de.audi.tghu.settings.app.obex.ObexListener;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.bluetooth.DSIBluetooth;
import org.dsi.ifc.carkombi.DSICarKombi;
import org.dsi.ifc.navigation.DSINavigation;
import org.dsi.ifc.obexauthentication.DSIObexAuthentication;
import org.dsi.ifc.sss.DSISSS;
import org.dsi.ifc.tts.DSITTS;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class Activator
extends AbstractActivator
implements ServiceTrackerCustomizer {
    private ServiceReference serviceRefStorageMgr;
    private ServiceReference serviceRefHMIService;
    private ServiceRegistration serviceRegistrationKombiListener;
    private ServiceRegistration serviceRegistrationNaviListener;
    private ServiceRegistration serviceRegistrationAsiaNaviListener;
    private ServiceRegistration serviceRegistrationSDSListener;
    private ServiceRegistration serviceRegistrationTTSListener;
    private ServiceTracker serviceTracker;
    private ServiceRegistration sRegHMIApplication;
    private ServiceRegistration sRegSwDiagGateway;
    private ServiceRegistration sRegMessageListener;
    private ServiceRegistration bluetoothHMIApplicationSR;
    private ServiceRegistration btInterAppSR;
    private ServiceRegistration blueActionProxySR;
    private ServiceRegistration btServiceSR;
    private ServiceRegistration bluetoothListenerSR;
    private ServiceRegistration swDiagnosisSR;
    private AppSettings appSettings;
    private LogChannel blueApp;
    private LogChannel blueDSI;
    private LogChannel blueHMI;
    private LogChannel blueStorage;
    private LogChannel logOSGI;
    private LogChannel obexApp;
    private LogChannel obexHMI;
    private LogChannel obexDSI;
    private BluetoothApplication bluetoothApplication;
    private ObexApplication obexApplication;
    private ObexHMIApplication obexHMIApplication;
    private ADBHMIAppService adbInterApp;
    private BluetoothHMIApplication bluetoothHMIApplication;
    private BluetoothListener bluetoothListener;
    private BluetoothDefaultListener bluetoothDefaultListener;
    private CommandListManager cmdListManager;
    private BluetoothSetupListener bluetoothSetupListener;
    private ServiceTracker dsiBluetoothTracker;
    private ServiceTracker adbInterAppTracker;
    private ServiceTracker phoneServiceTracker;
    private DSIBluetooth dsiBluetooth;
    private ObexHMIListener obexHMIListener;
    private ObexDefaultListener obexDefaultListener;
    private CommandListManager obexCmdListManager;
    private ObexListener obexListener;
    private ServiceRegistration obexHMIApplicationSR;
    private ServiceRegistration obexListenerSR;
    private ServiceTracker dsiObexTracker;
    private DSIObexAuthentication dsiObex;
    private ServiceRegistration swObexDiagnosisSR;
    protected static StorageManager storage;
    protected static HMIService hmiService;

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("Before Activator.");
        this.initLogMessages(11);
        this.bundleContext = bundleContext;
        this.logOSGI = Framework.getLogChannel("App.Settings.OSGI");
        ModelAccess.setModels(new SettingsModelBank());
        Framework.getCustomerUpdateManager().setModelAccess(new SwdlModelAccess());
        this.initBluetoothLogChannels();
        this.initObexLogChannels();
        this.serviceRefStorageMgr = this.bundleContext.getServiceReference((de.audi.atip.storage.StorageManager.class).getName());
        if (this.serviceRefStorageMgr != null) {
            storage = (StorageManager)this.bundleContext.getService(this.serviceRefStorageMgr);
        }
        this.serviceRefHMIService = this.bundleContext.getServiceReference((de.audi.atip.hmi.HMIService.class).getName());
        if (this.serviceRefHMIService != null) {
            hmiService = (HMIService)this.bundleContext.getService(this.serviceRefHMIService);
        }
        this.initBluetoothApplications();
        this.initObexApplications();
        this.appSettings = AppSettings.getInstance(this);
        this.appSettings.modelPool.skinList.setSelected(Framework.getStartupManager().getLastmodeSkin());
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", (de.audi.tghu.settings.app.AppSettings.class).getName());
        hashtable.put("moduleID", new Integer(11));
        this.sRegHMIApplication = this.bundleContext.registerService(new String[]{(de.audi.atip.hmi.HMIApplication.class).getName(), (de.audi.atip.power.PowerEventListener.class).getName()}, (Object)this.appSettings, (Dictionary)hashtable);
        this.appSettings.logSettingsMain.log(10000000, 720940);
        this.sRegMessageListener = bundleContext.registerService((de.audi.atip.msg.MessageListener.class).getName(), (Object)this.appSettings, null);
        this.sRegSwDiagGateway = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new SettingsDiagGateway(this.appSettings), null);
        this.initBluetoothListeners();
        this.registerBluetoothServices();
        this.initBluetoothTrackers();
        this.initObexListeners();
        this.registerObexServices();
        this.initObexTrackers();
        this.initCustomerDownload();
        this.initAddressBookTrackers();
        this.initServiceListeners();
        this.initTracker();
        boolean bl = Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.carkombi.DSICarKombi.class).getName(), 0);
        bl = Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.tts.DSITTS.class).getName(), 0);
        if (Framework.getStartupManager().isUserDownloadActive()) {
            this.rebootToUserDownload();
        }
        this.logTimestamp("After Activator.");
    }

    private void initBluetoothLogChannels() {
        this.blueApp = Framework.getLogChannel("App.Bluetooth.Main");
        this.blueDSI = Framework.getLogChannel("App.Bluetooth.DSI");
        this.blueHMI = Framework.getLogChannel("App.Bluetooth.HMI");
        this.blueStorage = Framework.getLogChannel("App.Bluetooth.Storage");
    }

    private void initObexLogChannels() {
        this.obexApp = Framework.getLogChannel("App.Obex.Main");
        this.obexDSI = Framework.getLogChannel("App.Obex.DSI");
        this.obexHMI = Framework.getLogChannel("App.Obex.HMI");
    }

    private void initBluetoothApplications() {
        this.bluetoothHMIApplication = new BluetoothHMIApplication(this.blueHMI, hmiService);
        this.bluetoothApplication = new BluetoothApplication(this.blueApp, 300000, this.bluetoothHMIApplication, new BluetoothStorage(Framework.getStorageManager(), this.blueStorage));
        Framework.getMessageDistributor().addListener(this.bluetoothApplication);
    }

    private void initObexApplications() {
        this.obexHMIApplication = new ObexHMIApplication(this.obexHMI, hmiService);
        this.obexApplication = new ObexApplication(this.obexApp, this.obexHMIApplication);
    }

    protected void initBluetoothListeners() {
        this.bluetoothSetupListener = new BluetoothSetupListener(this.blueHMI, this.bluetoothApplication, this.bluetoothHMIApplication, Framework.getSysApp());
        this.bluetoothDefaultListener = new BluetoothDefaultListener(this.blueDSI, this.bluetoothApplication, this.bluetoothHMIApplication);
        this.cmdListManager = new CommandListManager(this.blueApp, this.bluetoothDefaultListener);
        this.bluetoothApplication.setCmdListManager(this.cmdListManager);
        this.bluetoothListener = new BluetoothListener(this.bluetoothApplication.getCmdListManager(), this.blueDSI);
    }

    protected void initObexListeners() {
        this.obexHMIListener = new ObexHMIListener(this.obexHMI, this.obexApplication, this.obexHMIApplication);
        this.obexDefaultListener = new ObexDefaultListener(this.obexDSI, this.obexApplication, this.obexHMIApplication);
        this.obexCmdListManager = new CommandListManager(this.obexApp, this.obexDefaultListener);
        this.obexApplication.setCmdListManager(this.obexCmdListManager);
        this.obexListener = new ObexListener(this.obexApplication.getCmdListManager(), this.obexDSI);
    }

    protected void rebootToUserDownload() {
        Framework.getCustomerUpdateManager().startCustomerUpdate(true);
        ModelAccess.getModels().dlCUstDirectJumpChoice.setValue(1);
        ModelAccess.getModels().dlCustDownloadingStateChoice.setValue(0);
        ModelAccess.getModels().dlCustDownloadingStateChoice.setStatus(0);
        ModelAccess.getModels().dlCustProgressStatusChoice.setValue(3);
    }

    private void registerBluetoothServices() {
        this.logOSGI.log(10000000, 720941);
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", "AppSettings");
        this.logOSGI.log(10000000, 720942);
        this.bluetoothHMIApplicationSR = this.bundleContext.registerService(Const.HMI_APPLICATION_NAME, (Object)this.bluetoothHMIApplication, (Dictionary)hashtable);
        this.swDiagnosisSR = this.bundleContext.registerService(Const.DIAG_GATEWAY_NAME, (Object)new BluetoothDiag(this.bluetoothApplication, this.bluetoothListener, this.bluetoothHMIApplication), null);
        this.logOSGI.log(10000000, 720943);
        hashtable = new Hashtable();
        hashtable.put("moduleID", new Integer(11));
        this.blueActionProxySR = this.bundleContext.registerService(Const.ACTION_PROXY_NAME, (Object)this.bluetoothApplication, (Dictionary)hashtable);
        this.logOSGI.log(10000000, 720944);
        hashtable = new Hashtable();
        hashtable.put("ApplicationName", "AppSettings");
        this.btServiceSR = this.bundleContext.registerService(BluetoothConstants.BT_SERVICE_NAME, (Object)this.bluetoothApplication.getBluetoothService(), (Dictionary)hashtable);
        this.logOSGI.log(10000000, 720945);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", BluetoothConstants.BLUETOOTH_LISTENER_NAME);
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.bluetoothListenerSR = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.bluetoothListener, (Dictionary)hashtable);
        this.logOSGI.log(10000000, 720946);
        hashtable = new Hashtable();
        hashtable.put("ApplicationName", "BluetoothInterHMIAppService");
        this.btInterAppSR = this.bundleContext.registerService((de.audi.atip.interapp.BTHMIAppService.class).getName(), (Object)this.bluetoothApplication.getAdbBtCommunicator(), (Dictionary)hashtable);
    }

    private void registerObexServices() {
        this.logOSGI.log(10000000, 720947);
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", "AppSettings");
        this.logOSGI.log(10000000, 720948);
        this.obexHMIApplicationSR = this.bundleContext.registerService(Const.HMI_APPLICATION_NAME, (Object)this.obexHMIApplication, (Dictionary)hashtable);
        this.swObexDiagnosisSR = this.bundleContext.registerService(Const.DIAG_GATEWAY_NAME, (Object)new ObexDiag(this.obexApplication, this.obexListener, this.obexHMIApplication), null);
        this.logOSGI.log(10000000, 720949);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", ObexConstants.OBEX_LISTENER_NAME);
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.obexListenerSR = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.obexListener, (Dictionary)hashtable);
    }

    private void initBluetoothTrackers() {
        this.dsiBluetoothTracker = new ServiceTracker(this.bundleContext, BluetoothConstants.DSI_BLUETOOTH_NAME, (ServiceTrackerCustomizer)this);
        this.dsiBluetoothTracker.open();
        if (Framework.getStartupManager().isDownloadActive()) {
            Framework.getLogChannel("Ext.Benchmark").log(100000, "[Startup] Activator#initBluetoothTrackers: do not start Bluetooth DSI, SWDL in progress.");
        } else {
            Framework.getLogChannel("Ext.Benchmark").log(100000, 720950);
            Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.bluetooth.DSIBluetooth.class).getName(), 0);
            Framework.getLogChannel("Ext.Benchmark").log(100000, 720951);
        }
    }

    private void initObexTrackers() {
        this.dsiObexTracker = new ServiceTracker(this.bundleContext, ObexConstants.DSI_OBEX_NAME, (ServiceTrackerCustomizer)this);
        this.dsiObexTracker.open();
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.obexauthentication.DSIObexAuthentication.class).getName(), 0);
    }

    private void initAddressBookTrackers() {
        this.adbInterAppTracker = new ServiceTracker(this.bundleContext, (de.audi.atip.interapp.ADBHMIAppService.class).getName(), (ServiceTrackerCustomizer)this);
        this.adbInterAppTracker.open();
        this.phoneServiceTracker = new ServiceTracker(this.bundleContext, (de.audi.atip.interapp.PhoneService.class).getName(), (ServiceTrackerCustomizer)this);
        this.phoneServiceTracker.open();
    }

    private void initCustomerDownload() {
        if (Framework.getStartupManager().isUserDownloadActive()) {
            ((ChoiceModelApp)((Object)ModelAccess.getModel(110192))).setValue(1);
        }
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.appSettings.deinit(this.logChannelFactory);
        this.releaseBluetoothListener();
        if (this.serviceRefStorageMgr != null) {
            this.bundleContext.ungetService(this.serviceRefStorageMgr);
        }
        if (this.serviceRefHMIService != null) {
            this.bundleContext.ungetService(this.serviceRefHMIService);
        }
        if (this.sRegHMIApplication != null) {
            this.sRegHMIApplication.unregister();
        }
        if (this.sRegMessageListener != null) {
            this.sRegMessageListener.unregister();
        }
        if (this.sRegSwDiagGateway != null) {
            this.sRegSwDiagGateway.unregister();
        }
        this.unregisterBluetoothServices();
        this.unregisterObexServices();
        this.closeAddressBookTrackers();
        this.removeBluetoothLogChannels();
        this.bluetoothApplication.stop();
        this.bluetoothSetupListener.stop();
        this.bluetoothApplication = null;
        this.bluetoothListener = null;
        this.bluetoothSetupListener = null;
        super.stop(bundleContext);
    }

    private void removeBluetoothLogChannels() {
        this.blueApp = null;
        this.blueDSI = null;
        this.blueHMI = null;
        this.blueStorage = null;
    }

    private void closeAddressBookTrackers() {
        this.adbInterAppTracker.close();
        this.adbInterAppTracker = null;
    }

    private void unregisterBluetoothServices() {
        if (this.bluetoothHMIApplicationSR != null) {
            this.bluetoothHMIApplicationSR.unregister();
        }
        if (this.blueActionProxySR != null) {
            this.blueActionProxySR.unregister();
        }
        if (this.btServiceSR != null) {
            this.btServiceSR.unregister();
        }
        if (this.bluetoothListenerSR != null) {
            this.bluetoothListenerSR.unregister();
        }
        if (this.btInterAppSR != null) {
            this.btInterAppSR.unregister();
        }
    }

    private void unregisterObexServices() {
        if (this.obexHMIApplicationSR != null) {
            this.obexHMIApplicationSR.unregister();
        }
        if (this.obexListenerSR != null) {
            this.obexListenerSR.unregister();
        }
    }

    private void releaseBluetoothListener() {
        if (this.bluetoothListener != null) {
            try {
                this.logOSGI.log(10000000, 720952);
                this.dsiBluetooth.clearNotification(this.bluetoothListener);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logOSGI.log(10000, 720953, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logOSGI.log(10000, 720954, (Throwable)dSINonFatalException);
            }
            this.bluetoothListener = null;
        }
    }

    private void releaseObexListener() {
        if (this.obexListener != null) {
            try {
                this.logOSGI.log(10000000, 720955);
                this.dsiObex.clearNotification(this.obexListener);
            }
            catch (DSIFatalException dSIFatalException) {
                this.logOSGI.log(10000, 720953, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logOSGI.log(10000, 720954, (Throwable)dSINonFatalException);
            }
            this.obexListener = null;
        }
    }

    private DSIBluetooth addDSIBluetoothService(ServiceReference serviceReference) {
        this.logOSGI.log(10000000, 720956);
        DSIBluetooth dSIBluetooth = (DSIBluetooth)this.bundleContext.getService(serviceReference);
        try {
            dSIBluetooth.setNotification(new short[]{1, 2, 3, 6, 7, 4, 8, 5, 9, 10, 11}, (DSIListener)this.bluetoothListener);
        }
        catch (DSIFatalException dSIFatalException) {
            this.blueApp.log(10000, "%1: cannot register as listener with %2" + dSIFatalException, (Object)BluetoothConstants.DSI_BLUETOOTH_NAME);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.blueApp.log(100000, 720957, (Object)dSINonFatalException, (Object)BluetoothConstants.DSI_BLUETOOTH_NAME);
        }
        return dSIBluetooth;
    }

    private DSIObexAuthentication addDSIObexAuthenticationService(ServiceReference serviceReference) {
        this.logOSGI.log(10000000, 720958);
        DSIObexAuthentication dSIObexAuthentication = (DSIObexAuthentication)this.bundleContext.getService(serviceReference);
        try {
            dSIObexAuthentication.setNotification(new short[]{2000, 2001}, (DSIListener)this.obexListener);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logOSGI.log(10000, "%1: cannot register as listener with %2" + dSIFatalException, (Object)ObexConstants.DSI_OBEX_NAME);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logOSGI.log(100000, 720957, (Object)dSINonFatalException, (Object)ObexConstants.DSI_OBEX_NAME);
        }
        return dSIObexAuthentication;
    }

    public Object addingService(ServiceReference serviceReference) {
        this.logOSGI.log(10000000, 720959, (Object)serviceReference);
        String string = (String)serviceReference.getProperty("DEVICE_NAME");
        String string2 = (String)serviceReference.getProperty("ApplicationName");
        if (string2 != null) {
            if (string2.equals("AddressBookInterHMIAppService")) {
                this.adbInterApp = (ADBHMIAppService)this.bundleContext.getService(serviceReference);
                this.bluetoothApplication.getAdbBtCommunicator().setAddressBook(this.adbInterApp);
                return this.adbInterApp;
            }
            if (string2.equals("AppPhone")) {
                PhoneService phoneService = (PhoneService)this.bundleContext.getService(serviceReference);
                this.bluetoothDefaultListener.setPhoneService(phoneService);
                return phoneService;
            }
        }
        if (string == null || string.equals("")) {
            this.logOSGI.log(10000, 720960);
            return null;
        }
        this.logOSGI.log(10000000, 720961, (Object)string);
        if (string.equals(BluetoothConstants.DSI_BLUETOOTH_NAME)) {
            this.dsiBluetooth = this.addDSIBluetoothService(serviceReference);
            this.bluetoothApplication.setBluetooth(this.dsiBluetooth);
            return this.dsiBluetooth;
        }
        if (string.equals(ObexConstants.DSI_OBEX_NAME)) {
            this.dsiObex = this.addDSIObexAuthenticationService(serviceReference);
            this.obexApplication.setObexAuthentication(this.dsiObex);
            return this.dsiObex;
        }
        return null;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        this.logOSGI.log(10000000, 720962);
        String string = (String)object;
        if (string.equals(BluetoothConstants.DSI_BLUETOOTH_NAME)) {
            this.logOSGI.log(10000000, 720963);
            this.bundleContext.ungetService(serviceReference);
            this.releaseBluetoothListener();
            this.dsiBluetooth = null;
            this.logOSGI.log(10000000, 720964, (Object)string);
        } else if (string.equals(ObexConstants.DSI_OBEX_NAME)) {
            this.logOSGI.log(10000000, 720965);
            this.bundleContext.ungetService(serviceReference);
            this.releaseObexListener();
            this.dsiObex = null;
            this.logOSGI.log(10000000, 720964, (Object)string);
        }
    }

    void initServiceListeners() {
        if (this.serviceRegistrationKombiListener != null) {
            return;
        }
        Hashtable hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.carkombi.DSICarKombiListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        if (this.appSettings.combiProcessor != null) {
            this.serviceRegistrationKombiListener = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.appSettings.combiProcessor, (Dictionary)hashtable);
        }
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.tts.DSITTSListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        if (this.appSettings.languageProcessor.ttsListener != null) {
            this.serviceRegistrationTTSListener = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.appSettings.languageProcessor.ttsListener, (Dictionary)hashtable);
        }
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.navigation.DSINavigationListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        if (this.appSettings.languageProcessor.naviListener != null) {
            this.serviceRegistrationNaviListener = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.appSettings.languageProcessor.naviListener, (Dictionary)hashtable);
        }
        hashtable = new Hashtable();
        hashtable.put("ApplicationName", "AsiaHMILanguageService");
        if (this.appSettings.languageProcessor.asiaNaviListener != null) {
            this.serviceRegistrationAsiaNaviListener = this.bundleContext.registerService((de.audi.atip.interapp.AsiaHMILanguageService.class).getName(), (Object)this.appSettings.languageProcessor.asiaNaviListener, (Dictionary)hashtable);
        }
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.sss.DSISSSListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        if (this.appSettings.languageProcessor.sdsListener != null) {
            this.serviceRegistrationSDSListener = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.appSettings.languageProcessor.sdsListener, (Dictionary)hashtable);
        }
    }

    protected void initTracker() {
        String string = "(| (objectClass=de.audi.dsi.base.DSIBase)(objectClass=" + (org.dsi.ifc.carkombi.DSICarKombi.class).getName() + ")(objectClass=" + (org.dsi.ifc.navigation.DSINavigation.class).getName() + ")(objectClass=" + (org.dsi.ifc.sss.DSISSS.class).getName() + ")(objectClass=" + (org.dsi.ifc.tts.DSITTS.class).getName() + "))";
        Filter filter = null;
        try {
            filter = this.bundleContext.createFilter(string);
        }
        catch (Exception exception) {
            System.out.println("##########  Filter-Exception");
            exception.printStackTrace();
        }
        this.serviceTracker = new ServiceTracker(this.bundleContext, filter, new ServiceTrackerCustomizer(){
            Object deviceName;
            boolean useful;

            public Object addingService(ServiceReference serviceReference) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                if (this.deviceName.equals((org.dsi.ifc.carkombi.DSICarKombi.class).getName())) {
                    DSICarKombi dSICarKombi = (DSICarKombi)Activator.this.bundleContext.getService(serviceReference);
                    Activator.this.appSettings.setDSICarKombi(dSICarKombi);
                    ((Activator)Activator.this).appSettings.combiProcessor.createCombiListener();
                    ((Activator)Activator.this).appSettings.logSettingsDSICombi.log(1000000, 720966);
                    return dSICarKombi;
                }
                if (this.deviceName.equals((org.dsi.ifc.navigation.DSINavigation.class).getName())) {
                    DSINavigation dSINavigation = (DSINavigation)Activator.this.bundleContext.getService(serviceReference);
                    ((Activator)Activator.this).appSettings.languageProcessor.setDSINavi(dSINavigation);
                    ((Activator)Activator.this).appSettings.languageProcessor.naviListener.createNaviListener();
                    ((Activator)Activator.this).appSettings.logSettingsDSICombi.log(1000000, 720967);
                    return dSINavigation;
                }
                if (this.deviceName.equals((org.dsi.ifc.sss.DSISSS.class).getName())) {
                    DSISSS dSISSS = (DSISSS)Activator.this.bundleContext.getService(serviceReference);
                    if (((Activator)Activator.this).appSettings.languageProcessor.getDSISDS() == null) {
                        ((Activator)Activator.this).appSettings.languageProcessor.setDSISDS(dSISSS);
                        ((Activator)Activator.this).appSettings.languageProcessor.sdsListener.createSDSListener();
                    }
                    ((Activator)Activator.this).appSettings.logSettingsDSICombi.log(1000000, 720968);
                    return dSISSS;
                }
                if (this.deviceName.equals((org.dsi.ifc.tts.DSITTS.class).getName())) {
                    DSITTS dSITTS = (DSITTS)Activator.this.bundleContext.getService(serviceReference);
                    ((Activator)Activator.this).appSettings.languageProcessor.setDSITTS(dSITTS);
                    ((Activator)Activator.this).appSettings.languageProcessor.ttsListener.createTTSListener();
                    ((Activator)Activator.this).appSettings.logSettingsDSICombi.log(1000000, 720969);
                    return dSITTS;
                }
                return null;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                Activator.this.bundleContext.ungetService(serviceReference);
                if (Activator.this.appSettings != null) {
                    if (object.equals(Activator.this.appSettings.getDSICarKombi())) {
                        ((Activator)Activator.this).appSettings.logSettingsDSICombi.log(1000000, 720970);
                        Activator.this.appSettings.setDSICarKombi(null);
                    } else if (object.equals(((Activator)Activator.this).appSettings.languageProcessor.getDSINavi())) {
                        ((Activator)Activator.this).appSettings.logSettingsDSICombi.log(1000000, 720971);
                        ((Activator)Activator.this).appSettings.languageProcessor.setDSINavi(null);
                    } else if (object.equals(((Activator)Activator.this).appSettings.languageProcessor.getDSISDS())) {
                        ((Activator)Activator.this).appSettings.logSettingsDSICombi.log(1000000, 720972);
                        ((Activator)Activator.this).appSettings.languageProcessor.setDSISDS(null);
                    } else if (object.equals(((Activator)Activator.this).appSettings.languageProcessor.getDSITTS())) {
                        ((Activator)Activator.this).appSettings.logSettingsDSICombi.log(1000000, 720973);
                        ((Activator)Activator.this).appSettings.languageProcessor.setDSITTS(null);
                    }
                }
            }
        });
        this.serviceTracker.open();
    }

}

