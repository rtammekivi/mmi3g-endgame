/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sdsmanager.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.statemachine.ap.SDSManagerActionProxy;
import de.audi.tghu.lang.LanguageManager;
import de.audi.tghu.sdsmanager.app.AppSDSManager;
import de.audi.tghu.sdsmanager.app.SDSAudioHandler;
import de.audi.tghu.sdsmanager.app.SDSDispatcher;
import de.audi.tghu.sdsmanager.app.SDSManagerDiag;
import de.audi.tghu.sdsmanager.app.TemicSDSAdapter;
import de.audi.tghu.sdsmanager.app.TemicSDSApplication;
import de.audi.tghu.settings.app.AppSettings;
import de.audi.tghu.settings.app.SettingsModelBank;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.sss.DSISSS;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class SDSManagerActivator
extends AbstractActivator
implements BundleActivator,
ServiceTrackerCustomizer {
    static final int MODULE_ID_SDS = 14;
    static final int MODULE_ID_ADB = 7;
    static final int MODULE_ID_INFO = 5;
    static final int MODULE_ID_MEDIA = 2;
    static final int MODULE_ID_NAVI = 4;
    static final int MODULE_ID_NAVI_ASIA = 8;
    static final int MODULE_ID_PHONE = 3;
    static final int MODULE_ID_TUNER = 1;
    private LogChannel mainLC;
    private LogChannel audioLC;
    private LogChannel gcfLC;
    private LogChannel temicLC;
    private AppSDSManager sdsManager;
    private TemicSDSAdapter temicAdapter;
    private SDSDispatcher dispatcher;
    private SDSApplication application;
    private SDSAudioHandler audioHandler;
    private ServiceReference hmiServiceReference;
    private ServiceRegistration hmiSR;
    private ServiceRegistration audioManagementSR;
    private ServiceRegistration sssSR;
    private ServiceRegistration actionProxySR;
    private ServiceRegistration sdsSR;
    private ServiceRegistration sdsAppSR;
    private ServiceRegistration swDiagSR;
    private ServiceRegistration messageListenerSR;
    private ServiceRegistration powerEventListenerSR;
    private ServiceTracker sdsAppTracker;
    private ServiceTracker dsiAudioManagementTracker;
    private ServiceTracker dsiSSSTracker;

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.logTimestamp((String)"Before Activator.");
        this.initLogMessages((int)20);
        this.initLogChannels();
        this.mainLC.log((int)10000000, (int)1311067);
        this.createApplications();
        this.registerServices((BundleContext)bundleContext);
        this.initTrackers((BundleContext)bundleContext);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.sss.DSISSS.class).getName(), (int)0);
        this.mainLC.log((int)10000000, (int)1311068);
        this.logTimestamp((String)"After Activator.");
    }

    private void initLogChannels() {
        this.mainLC = Framework.getLogChannel((String)"App.SDS.Main");
        this.audioLC = Framework.getLogChannel((String)"App.SDS.Audio");
        this.gcfLC = Framework.getLogChannel((String)"App.SDS.GCF");
        this.temicLC = Framework.getLogChannel((String)"App.SDS.Temic");
    }

    private void createApplications() {
        SDSManagerActionProxy sDSManagerActionProxy = Framework.getSDSVCHandler();
        HMIService hMIService = Framework.getHMIService();
        this.sdsManager = new AppSDSManager((HMIService)hMIService, (LanguageManager)Framework.getLanguageManager(), (LogChannel)this.mainLC);
        this.dispatcher = SDSDispatcher.getInstance((SDSManagerActionProxy)sDSManagerActionProxy, (LogChannel)this.mainLC);
        this.mainLC.log((int)10000000, (int)1311069);
        this.temicAdapter = new TemicSDSAdapter((SDSManagerActionProxy)sDSManagerActionProxy, (LogChannel)this.gcfLC, (SettingsModelBank)AppSettings.getInstance().modelPool);
        this.mainLC.log((int)10000000, (int)1311070);
        this.application = new TemicSDSApplication((HMIService)hMIService, (TemicSDSAdapter)this.temicAdapter, (LogChannel)this.temicLC);
        this.mainLC.log((int)10000000, (int)1311071);
        this.audioHandler = SDSAudioHandler.getInstance((LogChannel)this.audioLC);
    }

    private void registerServices(BundleContext bundleContext) {
        this.mainLC.log((int)10000000, (int)1311072);
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"SDSManager");
        hashtable.put((Object)"moduleID", (Object)new Integer((int)14));
        this.hmiSR = bundleContext.registerService((String)(de.audi.atip.hmi.HMIApplication.class).getName(), (Object)this.sdsManager, (Dictionary)hashtable);
        this.mainLC.log((int)10000000, (int)1311073);
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AppSDSManager");
        hashtable.put((Object)"moduleID", (Object)new Integer((int)14));
        this.sdsSR = bundleContext.registerService((String)(de.audi.atip.sds.SDSService.class).getName(), (Object)this.temicAdapter, (Dictionary)hashtable);
        this.mainLC.log((int)10000000, (int)1311074);
        hashtable = new Hashtable();
        hashtable.put((Object)"moduleID", (Object)new Integer((int)14));
        this.sdsAppSR = bundleContext.registerService((String)(de.audi.atip.sds.SDSApplication.class).getName(), (Object)this.application, (Dictionary)hashtable);
        this.mainLC.log((int)10000000, (int)1311075);
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AppSDSManager");
        this.messageListenerSR = bundleContext.registerService((String)(de.audi.atip.msg.MessageListener.class).getName(), (Object)this.temicAdapter, (Dictionary)hashtable);
        this.mainLC.log((int)10000000, (int)1311076);
        this.powerEventListenerSR = bundleContext.registerService((String)(de.audi.atip.power.PowerEventListener.class).getName(), (Object)this.temicAdapter, (Dictionary)hashtable);
        this.mainLC.log((int)10000000, (int)1311077);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.sss.DSISSSListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.sssSR = bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.temicAdapter, (Dictionary)hashtable);
        this.mainLC.log((int)10000000, (int)1311078);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.audiomanagement.DSIAudioManagementListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.audioManagementSR = bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.audioHandler, (Dictionary)hashtable);
        this.mainLC.log((int)10000000, (int)1311079);
        this.swDiagSR = bundleContext.registerService((String)(de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new SDSManagerDiag(), null);
    }

    private void initTrackers(BundleContext bundleContext) {
        this.sdsAppTracker = new ServiceTracker((BundleContext)bundleContext, (String)(de.audi.atip.sds.SDSApplication.class).getName(), (ServiceTrackerCustomizer)this);
        this.dsiAudioManagementTracker = new ServiceTracker((BundleContext)bundleContext, (String)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName(), (ServiceTrackerCustomizer)this);
        this.dsiSSSTracker = new ServiceTracker((BundleContext)bundleContext, (String)(org.dsi.ifc.sss.DSISSS.class).getName(), (ServiceTrackerCustomizer)this);
        this.sdsAppTracker.open();
        this.dsiAudioManagementTracker.open();
        this.dsiSSSTracker.open();
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.mainLC.log((int)10000000, (int)1311080);
        if (this.hmiSR != null) {
            this.hmiSR.unregister();
        }
        this.hmiSR = null;
        if (this.audioManagementSR != null) {
            this.audioManagementSR.unregister();
        }
        this.audioManagementSR = null;
        if (this.actionProxySR != null) {
            this.actionProxySR.unregister();
        }
        this.actionProxySR = null;
        if (this.sssSR != null) {
            this.sssSR.unregister();
        }
        this.sssSR = null;
        if (this.sdsSR != null) {
            this.sdsSR.unregister();
        }
        this.sdsSR = null;
        if (this.sdsAppSR != null) {
            this.sdsAppSR.unregister();
        }
        this.sdsAppSR = null;
        if (this.swDiagSR != null) {
            this.swDiagSR.unregister();
        }
        this.swDiagSR = null;
        if (this.messageListenerSR != null) {
            this.messageListenerSR.unregister();
        }
        this.messageListenerSR = null;
        if (this.powerEventListenerSR != null) {
            this.powerEventListenerSR.unregister();
        }
        this.powerEventListenerSR = null;
        if (this.sdsAppTracker != null) {
            this.sdsAppTracker.close();
        }
        this.sdsAppTracker = null;
        if (this.dsiAudioManagementTracker != null) {
            this.dsiAudioManagementTracker.close();
        }
        this.dsiAudioManagementTracker = null;
        if (this.dsiSSSTracker != null) {
            this.dsiSSSTracker.close();
        }
        this.dsiSSSTracker = null;
        if (this.audioHandler != null) {
            this.audioHandler.stop();
        }
        this.audioHandler = null;
        if (this.hmiServiceReference != null) {
            this.sdsManager.stop();
            this.sdsManager = null;
            this.dispatcher.stop();
            this.dispatcher = null;
            this.temicAdapter.stop();
            this.temicAdapter = null;
            bundleContext.ungetService((ServiceReference)this.hmiServiceReference);
            this.hmiServiceReference = null;
        }
        this.audioLC = null;
        this.gcfLC = null;
        this.temicLC = null;
        super.stop((BundleContext)bundleContext);
        this.mainLC.log((int)10000000, (int)1311081);
        this.mainLC = null;
    }

    public Object addingService(ServiceReference serviceReference) {
        String string;
        SDSApplication sDSApplication;
        int n2;
        String[] stringArray = (String[])(Object)serviceReference.getProperty((String)"objectClass");
        int n = stringArray.length;
        for (int i = 0; i < n; ++i) {
            string = stringArray[i];
            this.mainLC.log((int)10000000, (int)1311082, (Object)string);
            if (string.equals((Object)(de.audi.atip.sds.SDSApplication.class).getName())) {
                sDSApplication = (SDSApplication)this.bundleContext.getService((ServiceReference)serviceReference);
                if (sDSApplication == null) {
                    this.mainLC.log((int)10000, (int)1311083, (Object)serviceReference);
                    return null;
                }
                try {
                    n2 = ((Integer)serviceReference.getProperty((String)"moduleID")).intValue();
                }
                catch (NullPointerException nullPointerException) {
                    this.mainLC.log((int)10000, (int)1311084);
                    return sDSApplication;
                }
                this.mainLC.log((int)10000000, (int)1311085, (Object)sDSApplication);
                this.dispatcher.registerApplication((SDSApplication)sDSApplication, (int)n2);
                return sDSApplication;
            }
            if (string.equals((Object)(org.dsi.ifc.sss.DSISSS.class).getName())) {
                this.mainLC.log((int)10000000, (int)1311086);
                DSISSS dSISSS = (DSISSS)this.bundleContext.getService((ServiceReference)serviceReference);
                this.temicAdapter.setDSI((DSISSS)dSISSS);
                return dSISSS;
            }
            if (string.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                this.mainLC.log((int)10000000, (int)1311087);
                DSIAudioManagement dSIAudioManagement = (DSIAudioManagement)this.bundleContext.getService((ServiceReference)serviceReference);
                this.audioHandler.setAudioDSI((DSIAudioManagement)dSIAudioManagement);
                return dSIAudioManagement;
            }
        }
        return null;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
        this.mainLC.log((int)10000000, (int)1311088, (Object)serviceReference, (Object)object);
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        this.mainLC.log((int)10000000, (int)1311089, (Object)serviceReference, (Object)object);
        String string;
        SDSApplication sDSApplication;
        int n2;
        String string2;
        String[] stringArray = (String[])(Object)serviceReference.getProperty((String)"objectClass");
        int n = stringArray.length;
        for (int i = 0; i < n; ++i) {
            string = stringArray[i];
            if (string.equals((Object)(de.audi.atip.sds.SDSApplication.class).getName())) {
                sDSApplication = (SDSApplication)this.bundleContext.getService((ServiceReference)serviceReference);
                n2 = ((Integer)serviceReference.getProperty((String)"moduleID")).intValue();
                this.dispatcher.unregisterApplication((SDSApplication)sDSApplication, (int)n2);
                continue;
            }
            if (string.equals((Object)(org.dsi.ifc.base.DSIBase.class).getName())) {
                string2 = (String)serviceReference.getProperty((String)"DEVICE_NAME");
                if (string2.equals((Object)(org.dsi.ifc.sss.DSISSS.class).getName())) {
                    this.temicAdapter.unsetDSI();
                    continue;
                }
                if (string2.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                    this.audioHandler.unsetAudioDSI();
                }
            }
        }
    }

    public LogChannel getMainLog() {
        return this.mainLC;
    }

    public LogChannel getAudioLog() {
        return this.audioLC;
    }

    public LogChannel getGCFLog() {
        return this.gcfLC;
    }

    public LogChannel getTemicLog() {
        return this.temicLC;
    }

}

