/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.base.AbstractAppActivator;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerActionProxyImpl;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerDiag;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.dab.DABBrowserHandler;
import de.audi.tghu.tuner.ifc.IDABTuner;
import de.audi.tghu.tuner.ifc.ISDARSTuner;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncement;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class TunerActivator
extends AbstractAppActivator {
    public static final int DSI_AMFM = 1;
    public static final int DSI_DAB = 2;
    public static final int DSI_AUDIO = 3;
    public static final int DSI_SDARS = 4;
    public static final int DSI_BROWSER = 5;
    public static final int DSI_ANNOUNCEMENT = 6;
    private static ServiceRegistration sRegHMIApplication;
    private static ServiceRegistration sRegAP;
    private static ServiceRegistration sRegDSIAMFM;
    private static ServiceRegistration sRegAnn;
    private static ServiceRegistration sRegDSIDAB;
    private static ServiceRegistration sRegDSISDARS;
    private static ServiceRegistration sRegDSIBrowser;
    private static ServiceRegistration sRegAudioApp;
    private static ServiceRegistration sRegHMIAudioManagementListener;
    private static ServiceRegistration sRegSwDiagProxy;
    private static ServiceRegistration sRegTunerApp;
    private static TunerDiag diag;
    private static BundleContext bc;
    private static boolean trackerInitialized;
    private ServiceTracker dsiTracker;

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.logTimestamp((String)"Before Activator.");
        this.initLogMessages((int)1);
        bc = bundleContext;
        AppTuner.getInstance();
        this.processAPRegistration();
        this.logTimestamp((String)"After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.dsiTracker.close();
        AppTuner.getInstance().deinit();
        if (sRegHMIApplication != null) {
            sRegHMIApplication.unregister();
            sRegHMIApplication = null;
        }
        if (sRegAP != null) {
            sRegAP.unregister();
            sRegAP = null;
        }
        if (sRegDSIAMFM != null) {
            sRegDSIAMFM.unregister();
            sRegDSIAMFM = null;
        }
        if (sRegAnn != null) {
            sRegAnn.unregister();
            sRegAnn = null;
        }
        if (sRegDSIDAB != null) {
            sRegDSIDAB.unregister();
            sRegDSIDAB = null;
        }
        if (sRegDSISDARS != null) {
            sRegDSISDARS.unregister();
            sRegDSISDARS = null;
        }
        if (sRegDSIBrowser != null) {
            sRegDSIBrowser.unregister();
            sRegDSIBrowser = null;
        }
        if (sRegAudioApp != null) {
            sRegAudioApp.unregister();
            sRegAudioApp = null;
        }
        if (sRegHMIAudioManagementListener != null) {
            sRegHMIAudioManagementListener.unregister();
            sRegHMIAudioManagementListener = null;
        }
        if (sRegTunerApp != null) {
            sRegTunerApp.unregister();
            sRegTunerApp = null;
        }
        if (sRegSwDiagProxy != null) {
            sRegSwDiagProxy.unregister();
            sRegSwDiagProxy = null;
        }
        diag = null;
        super.stop((BundleContext)bundleContext);
    }

    protected void initTracker() {
        if (trackerInitialized) {
            return;
        }
        Filter filter = null;
        try {
            filter = bc.createFilter((String)("(|(objectClass=" + (org.dsi.ifc.amfmtuner.DSIAMFMTuner.class).getName() + ")(objectClass=" + (org.dsi.ifc.dabtuner.DSIDABTuner.class).getName() + ")(objectClass=" + (org.dsi.ifc.sdarstuner.DSISDARSTuner.class).getName() + ")(objectClass=" + (org.dsi.ifc.browser.DSIBrowser.class).getName() + ")(objectClass=" + (org.dsi.ifc.tunerannouncement.DSITunerAnnouncement.class).getName() + ")(objectClass=" + (org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName() + "))"));
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            invalidSyntaxException.printStackTrace();
        }
        this.dsiTracker = new ServiceTracker((BundleContext)bc, filter, (ServiceTrackerCustomizer)new ServiceTrackerCustomizer(){
            Object deviceName;
            boolean useful;

            public Object addingService(ServiceReference serviceReference) {
                this.deviceName = serviceReference.getProperty((String)"DEVICE_NAME");
                if (this.deviceName.equals((Object)(org.dsi.ifc.amfmtuner.DSIAMFMTuner.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65639);
                    }
                    TunerProxyManager.getInstance().getAmFmTuner().setDeviceService((DSIBase)((DSIBase)bc.getService((ServiceReference)serviceReference)));
                    TunerProxyManager.getInstance().getAmFmTuner().init();
                    this.useful = true;
                } else if (this.deviceName.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65640);
                    }
                    TunerAudioMgmt tunerAudioMgmt = TunerAudioMgmt.getInstance();
                    tunerAudioMgmt.setDeviceService((DSIBase)((DSIBase)bc.getService((ServiceReference)serviceReference)));
                    tunerAudioMgmt.init();
                    this.useful = true;
                } else if (this.deviceName.equals((Object)(org.dsi.ifc.dabtuner.DSIDABTuner.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65641, (Object)this.deviceName);
                    }
                    TunerProxyManager.getInstance().getDABTuner().setDeviceService((DSIBase)((DSIBase)bc.getService((ServiceReference)serviceReference)));
                    this.useful = true;
                } else if (this.deviceName.equals((Object)(org.dsi.ifc.tunerannouncement.DSITunerAnnouncement.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65642, (Object)this.deviceName);
                    }
                    AnnouncementHandler.getInstance().setDeviceService((DSITunerAnnouncement)((DSITunerAnnouncement)bc.getService((ServiceReference)serviceReference)));
                    this.useful = true;
                } else if (this.deviceName.equals((Object)(org.dsi.ifc.browser.DSIBrowser.class).getName())) {
                    Object object = serviceReference.getProperty((String)"DEVICE_INSTANCE");
                    if (((Integer)object).intValue() == 1) {
                        if (AbstractTuner.logTunerMain != null) {
                            AbstractTuner.logTunerMain.log((int)1000000, (int)65641, (Object)this.deviceName);
                        }
                        TunerProxyManager.getInstance().getDABTuner().setDeviceService((DSIBase)((DSIBase)bc.getService((ServiceReference)serviceReference)));
                        this.useful = true;
                    }
                } else if (this.deviceName.equals((Object)(org.dsi.ifc.sdarstuner.DSISDARSTuner.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65643);
                    }
                    TunerProxyManager.getInstance().getSDARSTuner().setDeviceService((DSIBase)((DSIBase)bc.getService((ServiceReference)serviceReference)));
                    TunerProxyManager.getInstance().getSDARSTuner().init();
                    this.useful = true;
                }
                if (this.useful) {
                    this.useful = false;
                    return bc.getService((ServiceReference)serviceReference);
                }
                return null;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                this.deviceName = serviceReference.getProperty((String)"DEVICE_NAME");
                bc.ungetService((ServiceReference)serviceReference);
                if (this.deviceName.equals((Object)(org.dsi.ifc.amfmtuner.DSIAMFMTuner.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65644);
                    }
                    TunerProxyManager.getInstance().getAmFmTuner().deinit();
                    TunerProxyManager.getInstance().getAmFmTuner().setDeviceService(null);
                } else if (this.deviceName.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65645);
                    }
                    TunerAudioMgmt tunerAudioMgmt = TunerAudioMgmt.getInstance();
                    tunerAudioMgmt.deinit();
                    tunerAudioMgmt.setDeviceService(null);
                } else if (this.deviceName.equals((Object)(org.dsi.ifc.dabtuner.DSIDABTuner.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65646);
                    }
                    TunerProxyManager.getInstance().getDABTuner().deinit();
                    TunerProxyManager.getInstance().getDABTuner().setDeviceService(null);
                } else if (this.deviceName.equals((Object)(org.dsi.ifc.sdarstuner.DSISDARSTuner.class).getName())) {
                    if (AbstractTuner.logTunerMain != null) {
                        AbstractTuner.logTunerMain.log((int)1000000, (int)65647);
                    }
                    TunerProxyManager.getInstance().getSDARSTuner().deinit();
                    TunerProxyManager.getInstance().getSDARSTuner().setDeviceService(null);
                }
            }
        });
        this.dsiTracker.open();
        trackerInitialized = true;
    }

    public void startAudio() {
        AbstractTuner.logTunerMain.log((int)1000000, (int)65648);
        AppTuner.getInstance();
        this.initTracker();
        this.processHMIAppRegistration();
        AppTuner.getInstance().init((int)1000);
        super.startAudio();
    }

    public void startFull() {
        if (this.getState() == 3) {
            return;
        }
        AbstractTuner.logTunerMain.log((int)1000000, (int)65649);
        AppTuner.getInstance();
        this.initTracker();
        this.processHMIAppRegistration();
        AppTuner.getInstance().init((int)1002);
        this.processDiagRegistration();
        if (Utilities.isJapan()) {
            this.processAMFMServiceRegistration();
        }
        super.startFull();
    }

    public void startLastmode() {
        AbstractTuner.logTunerMain.log((int)1000000, (int)65650);
        AppTuner.getInstance();
        this.initTracker();
        this.processHMIAppRegistration();
        AppTuner.getInstance().init((int)1001);
        super.startLastmode();
    }

    public static void registerDSIListener(int n) {
        switch (n) {
            case 1:
                if (sRegDSIAMFM != null) {
                    return;
                }
                Hashtable hashtable = new Hashtable();
                hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.amfmtuner.DSIAMFMTunerListener.class).getName());
                hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
                if (TunerProxyManager.getInstance().getAmFmTuner() != null) {
                    sRegDSIAMFM = bc.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)TunerProxyManager.getInstance().getAmFmTuner(), (Dictionary)hashtable);
                }
                break;
            case 6:
                if (sRegAnn != null) {
                    return;
                }
                hashtable = new Hashtable();
                hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.tunerannouncement.DSITunerAnnouncementListener.class).getName());
                hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
                sRegAnn = bc.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)AnnouncementHandler.getInstance(), (Dictionary)hashtable);
                break;
            case 3:
                if (sRegAudioApp != null) {
                    return;
                }
                hashtable = new Hashtable();
                hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.audiomanagement.DSIAudioManagementListener.class).getName());
                hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
                Hashtable hashtable2 = new Hashtable();
                ((Dictionary)hashtable2).put((Object)"CLIENT_ID", (Object)new Integer((int)0));
                TunerAudioMgmt tunerAudioMgmt = TunerAudioMgmt.getInstance();
                sRegHMIAudioManagementListener = bc.registerService((String)(de.audi.atip.interapp.HMIAudioManagementListener.class).getName(), (Object)tunerAudioMgmt, (Dictionary)hashtable2);
                sRegAudioApp = bc.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)tunerAudioMgmt, (Dictionary)hashtable);
                break;
            case 2:
                if (sRegDSIDAB != null) {
                    return;
                }
                IDABTuner iDABTuner = TunerProxyManager.getInstance().getDABTuner();
                if (iDABTuner.getType() == 2) {
                    hashtable = new Hashtable();
                    hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.dabtuner.DSIDABTunerListener.class).getName());
                    hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
                    sRegDSIDAB = bc.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)iDABTuner, (Dictionary)hashtable);
                }
                break;
            case 4:
                if (sRegDSISDARS != null) {
                    return;
                }
                ISDARSTuner iSDARSTuner = TunerProxyManager.getInstance().getSDARSTuner();
                if (iSDARSTuner.getType() == 3) {
                    hashtable = new Hashtable();
                    hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.sdarstuner.DSISDARSTunerListener.class).getName());
                    hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
                    sRegDSISDARS = bc.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)iSDARSTuner, (Dictionary)hashtable);
                }
                break;
            case 5:
                if (sRegDSIBrowser != null) {
                    return;
                }
                DABBrowserHandler.getInstance();
                hashtable = new Hashtable();
                hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.browser.DSIBrowserListener.class).getName());
                hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)1));
                sRegDSIBrowser = bc.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)DABBrowserHandler.getInstance().getDSIListener(), (Dictionary)hashtable);
                break;
            default:
        }
    }

    private void processHMIAppRegistration() {
        if (sRegHMIApplication == null) {
            Hashtable hashtable = new Hashtable();
            hashtable.put((Object)"ApplicationName", (Object)(de.audi.tghu.tuner.app.AppTuner.class).getName());
            hashtable.put((Object)"moduleID", (Object)new Integer((int)1));
            hashtable.put((Object)"moduleID", (Object)new Integer((int)1));
            sRegHMIApplication = this.bundleContext.registerService(new String[]{(de.audi.atip.hmi.HMIApplication.class).getName(), (de.audi.atip.power.PowerEventListener.class).getName(), (de.audi.atip.msg.MessageListener.class).getName()}, (Object)AppTuner.getInstance(), (Dictionary)hashtable);
        }
    }

    private void processAPRegistration() {
        if (sRegAP == null) {
            Hashtable hashtable = new Hashtable();
            hashtable.put((Object)"moduleID", (Object)new Integer((int)1));
            sRegAP = this.bundleContext.registerService((String)(de.audi.atip.statemachine.ActionProxy.class).getName(), (Object)TunerActionProxyImpl.getInstance(), (Dictionary)hashtable);
        }
    }

    private void processDiagRegistration() {
        diag = new TunerDiag();
        diag.init();
        sRegSwDiagProxy = this.bundleContext.registerService((String)(de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)diag, null);
    }

    private void processAMFMServiceRegistration() {
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)(de.audi.tghu.tuner.app.AppTuner.class).getName());
        sRegTunerApp = this.bundleContext.registerService((String)(de.audi.atip.interapp.AMFMTunerService.class).getName(), (Object)AMFMTuner.getInstance(), (Dictionary)hashtable);
    }

    static {
        trackerInitialized = false;
    }
}

