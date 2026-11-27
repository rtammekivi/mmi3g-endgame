/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.interapp.NaviService;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.interapp.maptmc.MapService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.sds.SDSService;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.info.app.AppInfoDiag;
import de.audi.tghu.info.app.InfoAPImpl;
import de.audi.tghu.info.app.InfoHMIApplication;
import de.audi.tghu.info.app.SDSHandler;
import de.audi.tghu.info.app.tim.AppTIMTuner;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.InfoStorageManager;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCListRowBuilder;
import de.audi.tghu.info.app.tmc.TMCSimulationFacade;
import de.audi.tghu.info.app.tmc.readout.AppTMCReadOut;
import de.audi.tghu.tts.TTSManager;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.timtuner.DSITIMTuner;
import org.dsi.ifc.tmc.DSITmcListener;
import org.dsi.ifc.tmc.DSITmcOnRoute;
import org.dsi.ifc.tts.DSITTS;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class InfoActivator
extends AbstractActivator
implements BundleActivator,
ServiceTrackerCustomizer {
    private static final LogChannel LOGGER = Framework.getLogChannel((String)"App.Info.OSGI");
    private static final LogChannel TTS_OVERVIEW_LOGGER = Framework.getLogChannel((String)"App.TMC.TTS.Overview");
    private static final LogChannel TTS_DETAILVIEW_LOGGER = Framework.getLogChannel((String)"App.TMC.TTS.Detailview");
    private static final LogChannel TTS_URGENT_ROUTE_ROAD_LOGGER = Framework.getLogChannel((String)"App.TMC.TTS.UrgentRouteRoad");
    private static final LogChannel TTS_TIM_LOGGER = Framework.getLogChannel((String)"App.TIM.TTS");
    private AppTMC tmcApp;
    private AppTMCReadOut appTmcReadOut;
    private AppTIMTuner timTunerApp;
    private InfoAPImpl infoAp;
    private SDSHandler sdsHandler;
    private TTSManager ttsManagerOverviewList;
    private TTSManager ttsManagerDetailView;
    private TTSManager ttsManagerTim;
    private TTSManager ttsManagerUrgentRouteRoad;
    private ServiceRegistration sRegSwDiagProxy;
    private ServiceRegistration sRegAudioListener;
    private ServiceRegistration sRegHMIAudioManagementListener;
    private ServiceRegistration sRegTTSOverviewAudioListener;
    private ServiceRegistration sRegTTSDetailAudioListener;
    private ServiceRegistration sRegTTSTimAudioListener;
    private ServiceRegistration sRegTTSUrgentRouteRoadAudioListener;
    private ServiceRegistration sRegOverviewTTSListener;
    private ServiceRegistration sRegDetailTTSListener;
    private ServiceRegistration sRegTimTTSListener;
    private ServiceRegistration sRegTestTTSListener;
    private ServiceRegistration sRegUrgentRouteRoadTTSListener;
    private ServiceRegistration sRegRenderingInfoProv;
    private ServiceRegistration sRegDSITMc;
    private ServiceRegistration sRegDSITimTuner;
    private ServiceRegistration sRegActionProxy;
    private ServiceRegistration sRegHMIApplication;
    private ServiceRegistration sRegTMCService;
    private ServiceRegistration sRegTmcOnRoute;
    private ServiceRegistration sRegSds;
    private ServiceTracker tracker;
    private ServiceTracker sdsTracker;
    private ServiceTracker mapServiceTracker;
    private ServiceTracker naviServiceTracker;
    private InfoHMIApplication infoHMIApplication;

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.logTimestamp((String)"Before Activator.");
        this.initLogMessages((int)5);
        this.ttsManagerOverviewList = new TTSManager((LogChannel)TTS_OVERVIEW_LOGGER, (int)114, (int)3, (short)1, null);
        this.ttsManagerDetailView = new TTSManager((LogChannel)TTS_DETAILVIEW_LOGGER, (int)114, (int)3, (short)0, null);
        this.ttsManagerUrgentRouteRoad = new TTSManager((LogChannel)TTS_URGENT_ROUTE_ROAD_LOGGER, (int)118, (int)4, (short)3, null);
        this.ttsManagerTim = new TTSManager((LogChannel)TTS_TIM_LOGGER, (int)30, (int)3, (short)2, null);
        this.appTmcReadOut = new AppTMCReadOut((LogChannel)Framework.getLogChannelFactory().getLogChannel((String)"App.TMC.Main.ReadOut"), (LogChannel)Framework.getLogChannelFactory().getLogChannel((String)"App.TMC.DSI.ReadOut"), (TTSManager)this.ttsManagerUrgentRouteRoad, (HMIService)Framework.getHMIService(), (ATIPThreadPool)ATIPThreadPool.getDefault());
        this.tmcApp = new AppTMC((LogChannelFactory)Framework.getLogChannelFactory(), (TTSManager)this.ttsManagerOverviewList, (TTSManager)this.ttsManagerDetailView, (AppTMCReadOut)this.appTmcReadOut);
        this.infoHMIApplication = new InfoHMIApplication((AppTMC)this.tmcApp, (AppTMCReadOut)this.appTmcReadOut);
        this.appTmcReadOut.setHmiApplication((InfoHMIApplication)this.infoHMIApplication);
        this.appTmcReadOut.setListRowBuilder((TMCListRowBuilder)new TMCListRowBuilder((AppTMC)this.tmcApp, (LogChannel)Framework.getLogChannelFactory().getLogChannel((String)"App.TMC.Main.ReadOut")));
        this.timTunerApp = new AppTIMTuner((LogChannelFactory)Framework.getLogChannelFactory(), (InfoHMIApplication)this.infoHMIApplication, (TTSManager)this.ttsManagerTim);
        this.infoAp = new InfoAPImpl((AppTIMTuner)this.timTunerApp, (AppTMC)this.tmcApp, (LogChannel)Framework.getLogChannel((String)"App.Info.AP"));
        this.sdsHandler = new SDSHandler((LogChannelFactory)Framework.getLogChannelFactory(), (AppTIMTuner)this.timTunerApp, (AppTMC)this.tmcApp);
        this.registerServices();
        this.initTracker();
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.iconrenderer.DSIIconrenderer.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.tmc.DSITmc.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.timtuner.DSITIMTuner.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName(), (int)0);
        if (!TMCConst.readOutTmcMessagesDeactivated()) {
            LOGGER.log((int)10000000, (int)327681);
            Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.tts.DSITTS.class).getName(), (int)0);
            Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.tts.DSITTS.class).getName(), (int)1);
        }
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.tmc.DSITmcOnRoute.class).getName(), (int)0);
        InfoStorageManager infoStorageManager = new InfoStorageManager((StorageManager)Framework.getStorageManager(), (LogChannel)Framework.getLogChannelFactory().getLogChannel((String)"App.Info.Storage"));
        Framework.getMessageDistributor().addListener((MessageListener)infoStorageManager);
        Framework.getMessageDistributor().addListener((MessageListener)this.timTunerApp);
        Framework.getMessageDistributor().addListener((MessageListener)this.tmcApp);
        this.tmcApp.setStorageManager((InfoStorageManager)infoStorageManager);
        this.logTimestamp((String)"After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.sRegHMIApplication != null) {
            this.sRegHMIApplication.unregister();
            this.sRegHMIApplication = null;
        }
        if (this.sRegTMCService != null) {
            this.sRegTMCService.unregister();
            this.sRegTMCService = null;
        }
        if (this.sRegTmcOnRoute != null) {
            this.sRegTmcOnRoute.unregister();
            this.sRegTmcOnRoute = null;
        }
        if (this.sRegDSITMc != null) {
            this.sRegDSITMc.unregister();
            this.sRegDSITMc = null;
        }
        if (this.sRegAudioListener != null) {
            this.sRegAudioListener.unregister();
            this.sRegAudioListener = null;
        }
        if (this.sRegHMIAudioManagementListener != null) {
            this.sRegHMIAudioManagementListener.unregister();
            this.sRegHMIAudioManagementListener = null;
        }
        if (this.sRegTTSOverviewAudioListener != null) {
            this.sRegTTSOverviewAudioListener.unregister();
            this.sRegTTSOverviewAudioListener = null;
        }
        if (this.sRegTTSDetailAudioListener != null) {
            this.sRegTTSDetailAudioListener.unregister();
            this.sRegTTSDetailAudioListener = null;
        }
        if (this.sRegTTSTimAudioListener != null) {
            this.sRegTTSTimAudioListener.unregister();
            this.sRegTTSTimAudioListener = null;
        }
        if (this.sRegTTSUrgentRouteRoadAudioListener != null) {
            this.sRegTTSUrgentRouteRoadAudioListener.unregister();
            this.sRegTTSUrgentRouteRoadAudioListener = null;
        }
        if (this.sRegOverviewTTSListener != null) {
            this.sRegOverviewTTSListener.unregister();
            this.sRegOverviewTTSListener = null;
        }
        if (this.sRegDetailTTSListener != null) {
            this.sRegDetailTTSListener.unregister();
            this.sRegDetailTTSListener = null;
        }
        if (this.sRegTimTTSListener != null) {
            this.sRegTimTTSListener.unregister();
            this.sRegTimTTSListener = null;
        }
        if (this.sRegTestTTSListener != null) {
            this.sRegTestTTSListener.unregister();
            this.sRegTestTTSListener = null;
        }
        if (this.sRegUrgentRouteRoadTTSListener != null) {
            this.sRegUrgentRouteRoadTTSListener.unregister();
            this.sRegUrgentRouteRoadTTSListener = null;
        }
        if (this.sRegDSITimTuner != null) {
            this.sRegDSITimTuner.unregister();
            this.sRegDSITimTuner = null;
        }
        if (this.sRegRenderingInfoProv != null) {
            this.sRegRenderingInfoProv.unregister();
            this.sRegRenderingInfoProv = null;
        }
        if (this.sRegSwDiagProxy != null) {
            this.sRegSwDiagProxy.unregister();
            this.sRegSwDiagProxy = null;
        }
        if (this.sRegActionProxy != null) {
            this.sRegActionProxy.unregister();
            this.sRegActionProxy = null;
        }
        if (this.tracker != null) {
            this.tracker.close();
            this.tracker = null;
        }
        if (this.sdsTracker != null) {
            this.sdsTracker.close();
            this.sdsTracker = null;
        }
        if (this.mapServiceTracker != null) {
            this.mapServiceTracker.close();
            this.mapServiceTracker = null;
        }
        if (this.naviServiceTracker != null) {
            this.naviServiceTracker.close();
            this.naviServiceTracker = null;
        }
        this.tmcApp.stop();
        this.appTmcReadOut.stop();
        this.timTunerApp.stop();
        super.stop((BundleContext)bundleContext);
    }

    private void registerServices() {
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)(de.audi.tghu.info.app.InfoHMIApplication.class).getName());
        hashtable.put((Object)"moduleID", (Object)new Integer((int)5));
        this.sRegHMIApplication = this.bundleContext.registerService((String)(de.audi.atip.hmi.HMIApplication.class).getName(), (Object)this.infoHMIApplication, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)(de.audi.tghu.info.app.tim.AppTIMTuner.class).getName());
        hashtable.put((Object)"moduleID", (Object)new Integer((int)5));
        this.sRegActionProxy = this.bundleContext.registerService((String)(de.audi.atip.statemachine.ActionProxy.class).getName(), (Object)this.infoAp, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.timtuner.DSITIMTunerListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.sRegDSITimTuner = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.timTunerApp.getTIMTunerListener(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.tmc.DSITmcListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.sRegDSITMc = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.tmcApp.getTMCHandler(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.tmc.DSITmcOnRouteListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.sRegTmcOnRoute = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.appTmcReadOut, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.audiomanagement.DSIAudioManagementListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.sRegAudioListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.timTunerApp.getAudioListener(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"CLIENT_ID", (Object)new Integer((int)3));
        this.sRegHMIAudioManagementListener = this.bundleContext.registerService((String)(de.audi.atip.interapp.HMIAudioManagementListener.class).getName(), (Object)this.timTunerApp.getAudioListener(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.audiomanagement.DSIAudioManagementListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.sRegTTSOverviewAudioListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.ttsManagerOverviewList.getAudioListener(), (Dictionary)hashtable);
        this.sRegTTSDetailAudioListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.ttsManagerDetailView.getAudioListener(), (Dictionary)hashtable);
        this.sRegTTSTimAudioListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.ttsManagerTim.getAudioListener(), (Dictionary)hashtable);
        this.sRegTTSUrgentRouteRoadAudioListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.ttsManagerUrgentRouteRoad.getAudioListener(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.tts.DSITTSListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.sRegOverviewTTSListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.ttsManagerOverviewList.getTTSListener(), (Dictionary)hashtable);
        this.sRegDetailTTSListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.ttsManagerDetailView.getTTSListener(), (Dictionary)hashtable);
        this.sRegTimTTSListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.ttsManagerTim.getTTSListener(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.tts.DSITTSListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)1));
        this.sRegUrgentRouteRoadTTSListener = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.ttsManagerUrgentRouteRoad.getTTSListener(), (Dictionary)hashtable);
        this.sRegSwDiagProxy = this.bundleContext.registerService((String)(de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new AppInfoDiag((AppTMC)this.tmcApp, (AppTMCReadOut)this.appTmcReadOut, (AppTIMTuner)this.timTunerApp, (LogChannelFactory)Framework.getLogChannelFactory()), null);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(de.audi.atip.interapp.navtmc.TMCService.class).getName());
        this.sRegTMCService = this.bundleContext.registerService((String)(de.audi.atip.interapp.navtmc.TMCService.class).getName(), (Object)this.tmcApp, (Dictionary)hashtable);
        if (System.getProperty((String)"TmcSim") != null) {
            hashtable = new Hashtable();
            hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.tmc.DSITmc.class).getName());
            hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
            this.bundleContext.registerService((String)(org.dsi.ifc.tmc.DSITmc.class).getName(), (Object)new TMCSimulationFacade((DSITmcListener)this.tmcApp.getTMCHandler(), (LogChannelFactory)this.logChannelFactory), (Dictionary)hashtable);
        }
    }

    private void initTracker() {
        this.mapServiceTracker = new ServiceTracker((BundleContext)this.bundleContext, (String)(de.audi.atip.interapp.maptmc.MapService.class).getName(), (ServiceTrackerCustomizer)this);
        this.mapServiceTracker.open();
        this.naviServiceTracker = new ServiceTracker((BundleContext)this.bundleContext, (String)(de.audi.atip.interapp.NaviService.class).getName(), (ServiceTrackerCustomizer)this);
        this.naviServiceTracker.open();
        Filter filter;
        try {
            filter = this.bundleContext.createFilter((String)("(|(objectClass=" + (org.dsi.ifc.timtuner.DSITIMTuner.class).getName() + ")(objectClass=" + (org.dsi.ifc.tmc.DSITmc.class).getName() + ")(objectClass=" + (org.dsi.ifc.tts.DSITTS.class).getName() + ")(objectClass=" + (org.dsi.ifc.tmc.DSITmcOnRoute.class).getName() + ")(objectClass=" + (org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName() + ")(objectClass=" + (org.dsi.ifc.iconrenderer.DSIIconrenderer.class).getName() + ")(objectClass=" + (de.audi.atip.interapp.icon.RenderingInfoProvider.class).getName() + "))"));
            this.tracker = new ServiceTracker((BundleContext)this.bundleContext, (Filter)filter, (ServiceTrackerCustomizer)this);
            this.tracker.open();
            this.sdsTracker = new ServiceTracker((BundleContext)this.bundleContext, (String)(de.audi.atip.sds.SDSService.class).getName(), (ServiceTrackerCustomizer)new ServiceTrackerCustomizer(){
                SDSService sds;

                public Object addingService(ServiceReference serviceReference) {
                    this.sds = (SDSService)((InfoActivator)InfoActivator.this).bundleContext.getService((ServiceReference)serviceReference);
                    LOGGER.log((int)10000000, (int)327682);
                    ((InfoActivator)InfoActivator.this).sdsHandler.setSDSService((SDSService)this.sds);
                    Hashtable hashtable = new Hashtable();
                    hashtable.put((Object)"moduleID", (Object)new Integer((int)5));
                    ((InfoActivator)InfoActivator.this).sRegSds = (ServiceRegistration)((InfoActivator)InfoActivator.this).bundleContext.registerService((String)(de.audi.atip.sds.SDSApplication.class).getName(), (Object)((InfoActivator)InfoActivator.this).sdsHandler, (Dictionary)hashtable);
                    LOGGER.log((int)10000000, (int)327683);
                    return this.sds;
                }

                public void modifiedService(ServiceReference serviceReference, Object object) {
                }

                public void removedService(ServiceReference serviceReference, Object object) {
                    ((InfoActivator)InfoActivator.this).bundleContext.ungetService((ServiceReference)serviceReference);
                    LOGGER.log((int)10000000, (int)327684);
                    this.sds = null;
                    if (((InfoActivator)InfoActivator.this).sRegSds != null) {
                        ((InfoActivator)InfoActivator.this).sRegSds.unregister();
                        LOGGER.log((int)10000000, (int)327685);
                    }
                    ((InfoActivator)InfoActivator.this).sdsHandler.setSDSService((SDSService)this.sds);
                }
            });
            this.sdsTracker.open();
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            LOGGER.log((int)10000, (int)327686);
        }
    }

    private void addTmcService(ServiceReference serviceReference) {
        LOGGER.log((int)1000000, (int)327687);
        DSIBase dSIBase = (DSIBase)this.bundleContext.getService((ServiceReference)serviceReference);
        this.tmcApp.setTmcService((DSIBase)dSIBase);
    }

    private void addNaviService(ServiceReference serviceReference) {
        LOGGER.log((int)1000000, (int)327688);
        NaviService naviService = (NaviService)this.bundleContext.getService((ServiceReference)serviceReference);
        this.tmcApp.setNaviService((NaviService)naviService);
    }

    private void addTmcOnRouteService(ServiceReference serviceReference) {
        LOGGER.log((int)1000000, (int)327689);
        DSITmcOnRoute dSITmcOnRoute = (DSITmcOnRoute)this.bundleContext.getService((ServiceReference)serviceReference);
        this.appTmcReadOut.setTmcOnRoute((DSITmcOnRoute)dSITmcOnRoute);
    }

    private void addTIMTunerService(ServiceReference serviceReference) {
        LOGGER.log((int)1000000, (int)327690);
        DSITIMTuner dSITIMTuner = (DSITIMTuner)this.bundleContext.getService((ServiceReference)serviceReference);
        this.timTunerApp.setTIMTunerService((DSITIMTuner)dSITIMTuner);
    }

    private void addAudioManagementService(ServiceReference serviceReference) {
        LOGGER.log((int)1000000, (int)327691);
        DSIBase dSIBase = (DSIBase)this.bundleContext.getService((ServiceReference)serviceReference);
        this.timTunerApp.setAudioManagementService((DSIBase)dSIBase);
        this.ttsManagerOverviewList.setDSIAudioManagement((DSIAudioManagement)((DSIAudioManagement)dSIBase));
        this.ttsManagerDetailView.setDSIAudioManagement((DSIAudioManagement)((DSIAudioManagement)dSIBase));
        this.ttsManagerTim.setDSIAudioManagement((DSIAudioManagement)((DSIAudioManagement)dSIBase));
        this.ttsManagerUrgentRouteRoad.setDSIAudioManagement((DSIAudioManagement)((DSIAudioManagement)dSIBase));
    }

    private void addRenderingInfoProviderService(ServiceReference serviceReference) {
        LOGGER.log((int)1000000, (int)327692);
        RenderingInfoProvider renderingInfoProvider = (RenderingInfoProvider)this.bundleContext.getService((ServiceReference)serviceReference);
        this.tmcApp.setRenderingInfoProvider((RenderingInfoProvider)renderingInfoProvider);
    }

    private void addTTSService(ServiceReference serviceReference, int n) {
        LOGGER.log((int)1000000, (int)327693);
        DSIBase dSIBase = (DSIBase)this.bundleContext.getService((ServiceReference)serviceReference);
        if (n == 0) {
            LOGGER.log((int)1000000, (int)327694);
            this.ttsManagerOverviewList.setTTSDSI((DSITTS)((DSITTS)dSIBase));
            this.ttsManagerOverviewList.setTTSRole();
            this.ttsManagerTim.setTTSDSI((DSITTS)((DSITTS)dSIBase));
            this.ttsManagerDetailView.setTTSDSI((DSITTS)((DSITTS)dSIBase));
        } else if (n == 1) {
            LOGGER.log((int)1000000, (int)327695);
            this.ttsManagerUrgentRouteRoad.setTTSDSI((DSITTS)((DSITTS)dSIBase));
            this.ttsManagerUrgentRouteRoad.setTTSRole();
        } else {
            LOGGER.log((int)1000000, (int)327696, (long)((long)n));
        }
    }

    public Object addingService(ServiceReference serviceReference) {
        String string = (String)serviceReference.getProperty((String)"DEVICE_NAME");
        String string2 = (String)serviceReference.getProperty((String)"ApplicationName");
        LOGGER.log((int)10000000, (int)327697, (Object)serviceReference);
        if (string2 != null && string2.equals((Object)"AppNavi")) {
            this.addNaviService((ServiceReference)serviceReference);
        } else {
            if (string != null && string.equals((Object)(de.audi.atip.interapp.maptmc.MapService.class).getName())) {
                MapService mapService = (MapService)this.bundleContext.getService((ServiceReference)serviceReference);
                this.tmcApp.setMapService((MapService)mapService);
                return mapService;
            }
            if (string != null && string.equals((Object)(org.dsi.ifc.tmc.DSITmc.class).getName())) {
                this.addTmcService((ServiceReference)serviceReference);
            } else if (string != null && string.equals((Object)(org.dsi.ifc.tmc.DSITmcOnRoute.class).getName())) {
                this.addTmcOnRouteService((ServiceReference)serviceReference);
            } else if (string != null && string.equals((Object)(de.audi.atip.interapp.icon.RenderingInfoProvider.class).getName())) {
                this.addRenderingInfoProviderService((ServiceReference)serviceReference);
            } else if (string != null && string.equals((Object)(org.dsi.ifc.timtuner.DSITIMTuner.class).getName())) {
                this.addTIMTunerService((ServiceReference)serviceReference);
            } else if (string != null && string.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                this.addAudioManagementService((ServiceReference)serviceReference);
            } else if (string != null && string.equals((Object)(org.dsi.ifc.tts.DSITTS.class).getName())) {
                Integer n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE");
                if (n != null) {
                    this.addTTSService((ServiceReference)serviceReference, (int)n.intValue());
                }
            } else {
                LOGGER.log((int)100000, (int)327698, (Object)string);
                return null;
            }
        }
        return string;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        String string = (String)object;
        if (string.equals((Object)(org.dsi.ifc.tmc.DSITmc.class).getName())) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            this.tmcApp.releaseTmcService();
            LOGGER.log((int)1000000, (int)327699);
        }
        if (string.equals((Object)(org.dsi.ifc.timtuner.DSITIMTuner.class).getName())) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            this.timTunerApp.releaseTpMemoService();
            LOGGER.log((int)1000000, (int)327700);
        } else if (string.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            this.timTunerApp.releaseAudioManagementService();
            LOGGER.log((int)1000000, (int)327701);
        } else if (string.equals((Object)(org.dsi.ifc.tts.DSITTS.class).getName())) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            LOGGER.log((int)1000000, (int)327702);
        } else {
            LOGGER.log((int)100000, (int)327703, (Object)string);
        }
    }

}

