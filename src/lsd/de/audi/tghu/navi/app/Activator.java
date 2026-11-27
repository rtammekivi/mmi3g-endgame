/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.interapp.ADBHMIAppService;
import de.audi.atip.interapp.CombiService;
import de.audi.atip.interapp.PhoneService;
import de.audi.atip.interapp.icon.RenderingInfoProvider;
import de.audi.atip.interapp.navtmc.TMCService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSService;
import de.audi.atip.sysapp.NaviProgressMap;
import de.audi.tghu.navi.app.InterAppService;
import de.audi.tghu.navi.app.ManagementServices;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.NavigationActionProxy;
import de.audi.tghu.navi.app.NavigationBrowser;
import de.audi.tghu.navi.app.NavigationDiag;
import de.audi.tghu.navi.app.OperationManager;
import de.audi.tghu.navi.app.PhoneGateway;
import de.audi.tghu.navi.app.TMCGateway;
import de.audi.tghu.navi.app.TMCOnRouteService;
import de.audi.tghu.navi.app.adb.AddressBookHandler;
import de.audi.tghu.navi.app.audio.AudioStateMachine;
import de.audi.tghu.navi.app.dsi.NavigationDSIListener;
import de.audi.tghu.navi.app.guidance.ClusterService;
import de.audi.tghu.navi.app.poi.google.GoogleSearchListener;
import de.audi.tghu.navi.app.sds.NaviSDSProxy;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.addressbook.DSIAddressbook;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.browser.DSIBrowser;
import org.dsi.ifc.browser.DSIBrowserListener;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.google.DSIGoogle;
import org.dsi.ifc.mapviewer.DSIMapViewer;
import org.dsi.ifc.navigation.DSINavigation;
import org.dsi.ifc.tmc.DSITmcOnRoute;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public final class Activator
extends AbstractActivator
implements BundleActivator,
ServiceTrackerCustomizer {
    private Navigation navigation;
    private InterAppService interAppService;
    private ServiceReference mDSINavSR;
    private ServiceReference mDSINavMapSR;
    private ServiceReference mDSICarServiceSR;
    private ServiceReference mDSITmcOnRouteServiceSR;
    private ServiceReference mDSIAudioManagementSR;
    private ServiceTracker mServiceTracker;
    private ServiceRegistration mServiceRegistration;
    private ServiceRegistration mServiceRegistrationNavi;
    private ServiceRegistration mServiceRegistrationMap;
    private ServiceRegistration mServiceRegistrationTMCMap;
    private ServiceRegistration mServiceRegistrationInterAppService;
    private ServiceRegistration mServiceRegistrationCarService;
    private ServiceRegistration mServiceRegistrationTmcOnRoute;
    private ServiceRegistration mServiceRegistrationSwDiagnosisGateway;
    private ServiceRegistration mServiceRegistrationMessageListener;
    private ServiceRegistration mServiceRegistrationBrowser;
    private ServiceRegistration mServiceRegistrationGoogle;
    private ServiceRegistration mServiceRegistrationToneService;
    private ServiceRegistration sdsServiceRegistration;
    private LogChannel logChannel;
    public static final int ADB_NAV_DEVICE_ID = 2;
    public static final int NAV_BROWSER_INSTANCE = 2;
    public static final int NAV_MODULE_ID = 4;
    private AddressBookHandler adbHandler;
    private ServiceRegistration adbListenerSR;
    private ServiceReference dsiAdrSR;
    private ServiceRegistration mServiceRegistrationAudioManagementService;
    private ServiceReference tmcServiceSR;
    private ServiceReference renderingInfoProviderSR;
    private ServiceReference combiServiceSR;
    private ServiceReference browserListenerSR;
    private ServiceReference googleServiceSR;
    private ServiceRegistration naviActionProxyServiceRegistration;

    private void registerDSIListeners() {
        this.logChannel.log((int)10000000, (int)262383);
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.navigation.DSINavigationListener.class).getName());
        this.mServiceRegistrationNavi = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)NavigationDSIListener.getInstance(), (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262384);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.mapviewer.DSIMapViewerListener.class).getName());
        this.mServiceRegistrationMap = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.navigation.getMapViewerListener(), (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262385);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.carservice.DSICarServiceListener.class).getName());
        this.mServiceRegistrationCarService = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.navigation.getDsiCarServiceListener(), (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262386);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.tmc.DSITmcOnRouteListener.class).getName());
        this.mServiceRegistrationTmcOnRoute = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)TMCOnRouteService.getInstance(), (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262387);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.audiomanagement.DSIAudioManagementListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.mServiceRegistrationAudioManagementService = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)AudioStateMachine.getInstance(), (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262388);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.addressbook.DSIAddressbookListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)2));
        this.adbHandler = AddressBookHandler.getInstance();
        this.adbListenerSR = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.adbHandler, (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262389);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.google.DSIGoogleListener.class).getName());
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)0));
        this.mServiceRegistrationGoogle = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)GoogleSearchListener.getInstance().getGoogleSearchService(), (Dictionary)hashtable);
    }

    private void registerProvidedServices() {
        this.logChannel.log((int)10000000, (int)262390);
        String[] stringArray = new String[]{(de.audi.atip.hmi.HMIApplication.class).getName(), (de.audi.atip.power.PowerEventListener.class).getName(), (de.audi.atip.i18n.I18NTarget.class).getName()};
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AppNavi");
        hashtable.put((Object)"moduleID", (Object)new Integer((int)4));
        this.mServiceRegistration = this.bundleContext.registerService(stringArray, (Object)this.navigation, (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262391);
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AppNavi");
        hashtable.put((Object)"moduleID", (Object)new Integer((int)4));
        this.naviActionProxyServiceRegistration = this.bundleContext.registerService((String)(de.audi.atip.statemachine.ActionProxy.class).getName(), (Object)NavigationActionProxy.getInstance(), (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262393);
        hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)(de.audi.atip.interapp.maptmc.MapService.class).getName());
        this.mServiceRegistrationTMCMap = this.bundleContext.registerService((String)(de.audi.atip.interapp.maptmc.MapService.class).getName(), (Object)this.navigation.getTMCMap(), (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262394);
        String[] stringArray2 = new String[]{(de.audi.tghu.addressbook.app.common.ADBNaviService.class).getName(), (de.audi.atip.interapp.NaviService.class).getName()};
        hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)"AppNavi");
        this.mServiceRegistrationInterAppService = this.bundleContext.registerService(stringArray2, (Object)this.interAppService, (Dictionary)hashtable);
        this.logChannel.log((int)10000000, (int)262395);
        this.mServiceRegistrationSwDiagnosisGateway = this.bundleContext.registerService((String)(de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new NavigationDiag(), null);
        this.logChannel.log((int)10000000, (int)262396);
        this.mServiceRegistrationMessageListener = this.bundleContext.registerService((String)(de.audi.atip.msg.MessageListener.class).getName(), (Object)ManagementServices.getInstance(), null);
        this.logChannel.log((int)10000000, (int)262397);
        this.mServiceRegistrationToneService = this.bundleContext.registerService((String)(de.audi.atip.interapp.ToneService.class).getName(), (Object)AudioStateMachine.getInstance(), null);
    }

    private void startRequiredDSIServices() {
        this.logChannel.log((int)10000000, (int)262398);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.iconrenderer.DSIIconrenderer.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.navigation.DSINavigation.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.mapviewer.DSIMapViewer.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.carservice.DSICarService.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.tmc.DSITmcOnRoute.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.addressbook.DSIAddressbook.class).getName(), (int)2);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.browser.DSIBrowser.class).getName(), (int)2);
    }

    private void startTrackers() {
        this.logChannel.log((int)10000000, (int)262399);
        try {
            Filter filter = this.bundleContext.createFilter((String)("(|(objectClass=" + (org.dsi.ifc.navigation.DSINavigation.class).getName() + ")(objectClass=" + (org.dsi.ifc.mapviewer.DSIMapViewer.class).getName() + ")(objectClass=" + (org.dsi.ifc.carservice.DSICarService.class).getName() + ")(objectClass=" + (org.dsi.ifc.tmc.DSITmcOnRoute.class).getName() + ")(objectClass=" + (org.dsi.ifc.browser.DSIBrowser.class).getName() + ")(objectClass=" + (org.dsi.ifc.google.DSIGoogle.class).getName() + ")(objectClass=" + (de.audi.atip.sds.SDSService.class).getName() + ")(objectClass=" + (org.dsi.ifc.addressbook.DSIAddressbook.class).getName() + ")(objectClass=" + (de.audi.atip.interapp.ADBHMIAppService.class).getName() + ")(objectClass=" + (de.audi.atip.interapp.PhoneService.class).getName() + ")(objectClass=" + (org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName() + ")(objectClass=" + (de.audi.atip.interapp.navtmc.TMCService.class).getName() + ")(objectClass=" + (de.audi.atip.interapp.icon.RenderingInfoProvider.class).getName() + ")(objectClass=" + (de.audi.atip.interapp.CombiService.class).getName() + "))"));
            this.mServiceTracker = new ServiceTracker((BundleContext)this.bundleContext, (Filter)filter, (ServiceTrackerCustomizer)this);
            this.mServiceTracker.open();
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            this.logChannel.log((int)10000, (int)262400);
        }
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.logTimestamp((String)"Before Activator.");
        this.initLogMessages((int)4);
        this.logChannel = this.getLogChannelFactory().getLogChannel((String)"App.Navi.Main");
        OperationManager.getInstance().taskCompleted((int)NaviProgressMap.TASK_NAV_APP_STARTED);
        this.interAppService = new InterAppService();
        this.logChannel.log((int)10000000, (int)262401);
        this.navigation = Navigation.getInstance();
        this.navigation.setInterAppService((InterAppService)this.interAppService);
        this.registerProvidedServices();
        this.registerDSIListeners();
        this.startRequiredDSIServices();
        this.startTrackers();
        OperationManager.getInstance().checkInitialization((boolean)true);
        this.logTimestamp((String)"After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.mServiceTracker.close();
        this.mServiceTracker = null;
        this.navigation = null;
        this.adbHandler = null;
        this.interAppService = null;
        this.mServiceRegistrationAudioManagementService.unregister();
        this.mServiceRegistrationAudioManagementService = null;
        this.mServiceRegistrationCarService.unregister();
        this.mServiceRegistrationCarService = null;
        this.mServiceRegistrationTmcOnRoute.unregister();
        this.mServiceRegistrationTmcOnRoute = null;
        this.mServiceRegistrationTMCMap.unregister();
        this.mServiceRegistrationTMCMap = null;
        this.mServiceRegistrationMap.unregister();
        this.mServiceRegistrationMap = null;
        this.mServiceRegistration.unregister();
        this.mServiceRegistration = null;
        this.naviActionProxyServiceRegistration.unregister();
        this.naviActionProxyServiceRegistration = null;
        this.mServiceRegistrationNavi.unregister();
        this.mServiceRegistrationNavi = null;
        this.adbListenerSR.unregister();
        this.adbListenerSR = null;
        this.mServiceRegistrationInterAppService.unregister();
        this.mServiceRegistrationInterAppService = null;
        this.mServiceRegistrationSwDiagnosisGateway.unregister();
        this.mServiceRegistrationSwDiagnosisGateway = null;
        this.mServiceRegistrationMessageListener.unregister();
        this.mServiceRegistrationMessageListener = null;
        this.mServiceRegistrationBrowser.unregister();
        this.mServiceRegistrationBrowser = null;
        this.mServiceRegistrationGoogle.unregister();
        this.mServiceRegistrationGoogle = null;
        this.mServiceRegistrationToneService.unregister();
        this.mServiceRegistrationToneService = null;
        if (this.mDSINavSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.mDSINavSR);
            this.mDSINavSR = null;
        }
        if (this.mDSINavMapSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.mDSINavMapSR);
            this.mDSINavMapSR = null;
        }
        if (this.mDSIAudioManagementSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.mDSIAudioManagementSR);
            this.mDSIAudioManagementSR = null;
        }
        if (this.tmcServiceSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.tmcServiceSR);
            this.tmcServiceSR = null;
        }
        if (this.renderingInfoProviderSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.renderingInfoProviderSR);
            this.renderingInfoProviderSR = null;
        }
        if (this.combiServiceSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.combiServiceSR);
            this.combiServiceSR = null;
        }
        if (this.sdsServiceRegistration != null) {
            this.sdsServiceRegistration.unregister();
            this.sdsServiceRegistration = null;
        }
        if (this.dsiAdrSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.dsiAdrSR);
            this.dsiAdrSR = null;
        }
        if (this.mDSICarServiceSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.mDSICarServiceSR);
            this.mDSICarServiceSR = null;
        }
        if (this.mDSITmcOnRouteServiceSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.mDSITmcOnRouteServiceSR);
            this.mDSITmcOnRouteServiceSR = null;
        }
        if (this.browserListenerSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.browserListenerSR);
            this.browserListenerSR = null;
        }
        if (this.googleServiceSR != null) {
            this.bundleContext.ungetService((ServiceReference)this.googleServiceSR);
            this.googleServiceSR = null;
        }
        super.stop((BundleContext)bundleContext);
    }

    public Object addingService(ServiceReference serviceReference) {
        String string = null;
        try {
            string = (String)serviceReference.getProperty((String)"ApplicationName");
        }
        catch (NullPointerException nullPointerException) {
            this.logChannel.log((int)10000, (int)262402);
            return null;
        }
        if (string != null && string.equals((Object)"AppSDSManager")) {
            SDSService sDSService = this.addSDSService((ServiceReference)serviceReference);
            this.logChannel.log((int)10000000, (int)262403);
            return sDSService;
        }
        if (string != null && string.equals((Object)"AddressBookInterHMIAppService")) {
            ADBHMIAppService aDBHMIAppService = (ADBHMIAppService)this.bundleContext.getService((ServiceReference)serviceReference);
            this.adbHandler.setADBHMIService((ADBHMIAppService)aDBHMIAppService);
            return aDBHMIAppService;
        }
        if (string != null && string.equals((Object)"AppPhone")) {
            this.logChannel.log((int)10000000, (int)262404);
            PhoneService phoneService = (PhoneService)this.bundleContext.getService((ServiceReference)serviceReference);
            PhoneGateway.getInstance().setPhoneService((PhoneService)phoneService);
            return phoneService;
        }
        Object object = serviceReference.getProperty((String)"DEVICE_NAME");
        this.logChannel.log((int)10000000, (int)262405, (Object)object);
        if (object != null) {
            if (object.equals((Object)(org.dsi.ifc.navigation.DSINavigation.class).getName())) {
                return this.addDSINavi((ServiceReference)serviceReference);
            }
            if (object.equals((Object)(org.dsi.ifc.mapviewer.DSIMapViewer.class).getName())) {
                return this.addDSINaviMap((ServiceReference)serviceReference);
            }
            if (object.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                return this.addDSIAudioManagement((ServiceReference)serviceReference);
            }
            if (object.equals((Object)(org.dsi.ifc.addressbook.DSIAddressbook.class).getName())) {
                Integer n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE");
                if (n != null && n.intValue() == 2) {
                    return this.addDSIAddressBook((ServiceReference)serviceReference);
                }
                return null;
            }
            if (object.equals((Object)(org.dsi.ifc.carservice.DSICarService.class).getName())) {
                return this.addDSICarService((ServiceReference)serviceReference);
            }
            if (object.equals((Object)(org.dsi.ifc.tmc.DSITmcOnRoute.class).getName())) {
                return this.addDSITmcOnRoute((ServiceReference)serviceReference);
            }
            if (object.equals((Object)(de.audi.atip.interapp.navtmc.TMCService.class).getName())) {
                return this.addTMCService((ServiceReference)serviceReference);
            }
            if (object.equals((Object)(de.audi.atip.interapp.icon.RenderingInfoProvider.class).getName())) {
                return this.addRenderingInfoProvider((ServiceReference)serviceReference);
            }
            if (object.equals((Object)(org.dsi.ifc.browser.DSIBrowser.class).getName())) {
                return this.addDSIBrowser((ServiceReference)serviceReference);
            }
            if (object.equals((Object)(org.dsi.ifc.google.DSIGoogle.class).getName())) {
                return this.addDSIGoogle((ServiceReference)serviceReference);
            }
        } else if (this.bundleContext.getService((ServiceReference)serviceReference) instanceof CombiService) {
            return this.addCombiService((ServiceReference)serviceReference);
        }
        this.logChannel.log((int)10000, (int)262406, (Object)object);
        return null;
    }

    private SDSService addSDSService(ServiceReference serviceReference) {
        SDSService sDSService = (SDSService)this.bundleContext.getService((ServiceReference)serviceReference);
        NaviSDSProxy.getInstance().reinitSDS((SDSService)sDSService);
        this.logChannel.log((int)10000000, (String)"Activator#addSDSService - SDS service added, register SDS handler service");
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"moduleID", (Object)new Integer((int)4));
        this.sdsServiceRegistration = this.bundleContext.registerService((String)(de.audi.atip.sds.SDSApplication.class).getName(), (Object)this.navigation.getSdsHandler(), (Dictionary)hashtable);
        return sDSService;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        String string = null;
        try {
            string = (String)serviceReference.getProperty((String)"ApplicationName");
        }
        catch (NullPointerException nullPointerException) {
            this.logChannel.log((int)10000, (int)262407);
            return;
        }
        if (string != null && string.equals((Object)"AppSDSManager")) {
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            NaviSDSProxy.getInstance().reinitSDS(null);
            this.logChannel.log((int)10000000, (int)262408, (Object)(de.audi.atip.sds.SDSApplication.class).getName());
            return;
        }
        if (string != null && string.equals((Object)"AddressBookInterHMIAppService")) {
            this.adbHandler.setADBHMIService(null);
            return;
        }
        if (string != null && string.equals((Object)"AppPhone")) {
            PhoneGateway.getInstance().setPhoneService(null);
            this.bundleContext.ungetService((ServiceReference)serviceReference);
            return;
        }
        Object object2 = serviceReference.getProperty((String)"DEVICE_NAME");
        if (object2.equals((Object)(org.dsi.ifc.navigation.DSINavigation.class).getName())) {
            this.removeDSINavi((ServiceReference)serviceReference, (DSINavigation)((DSINavigation)object));
        } else if (object2.equals((Object)(org.dsi.ifc.mapviewer.DSIMapViewer.class).getName())) {
            this.removeDSINaviMap((ServiceReference)serviceReference, (DSIMapViewer)((DSIMapViewer)object));
        } else if (object2.equals((Object)(org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
            this.removeDSIAudioManagement((ServiceReference)serviceReference, (DSIAudioManagement)((DSIAudioManagement)object));
        } else if (object2.equals((Object)(de.audi.atip.interapp.navtmc.TMCService.class).getName())) {
            this.removeTMCService((ServiceReference)serviceReference, (TMCService)((TMCService)object));
        } else if (object2.equals((Object)(de.audi.atip.interapp.icon.RenderingInfoProvider.class).getName())) {
            this.removeRenderingInfoProvider((ServiceReference)serviceReference, (RenderingInfoProvider)((RenderingInfoProvider)object));
        } else if (object2.equals((Object)(de.audi.atip.interapp.CombiService.class).getName())) {
            this.removeCombiService((ServiceReference)serviceReference, (CombiService)((CombiService)object));
        } else if (object2.equals((Object)(org.dsi.ifc.addressbook.DSIAddressbook.class).getName())) {
            Integer n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE");
            if (n != null && n.intValue() == 2) {
                this.removeDSIAddressBook((ServiceReference)serviceReference, (DSIAddressbook)((DSIAddressbook)object));
            }
        } else if (object2.equals((Object)(org.dsi.ifc.carservice.DSICarService.class).getName())) {
            this.removeDSICarService((ServiceReference)serviceReference, (DSICarService)((DSICarService)object));
        } else if (object2.equals((Object)(org.dsi.ifc.tmc.DSITmcOnRoute.class).getName())) {
            this.removeDSITmcOnRoute((ServiceReference)serviceReference, (DSITmcOnRoute)((DSITmcOnRoute)object));
        } else if (object2.equals((Object)(org.dsi.ifc.browser.DSIBrowser.class).getName())) {
            this.removeDSIBrowser((ServiceReference)serviceReference, (DSIBrowser)((DSIBrowser)object));
        } else if (object2.equals((Object)(org.dsi.ifc.google.DSIGoogle.class).getName())) {
            this.removeDSIGoogle((ServiceReference)serviceReference, (DSIGoogle)((DSIGoogle)object));
        }
    }

    private DSINavigation addDSINavi(ServiceReference serviceReference) {
        this.mDSINavSR = serviceReference;
        DSINavigation dSINavigation = (DSINavigation)this.bundleContext.getService((ServiceReference)serviceReference);
        this.navigation.setDSINav((DSINavigation)dSINavigation);
        return dSINavigation;
    }

    private void removeDSINavi(ServiceReference serviceReference, DSINavigation dSINavigation) {
        this.navigation.setDSINav(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.mDSINavSR = null;
    }

    private Object addDSIAudioManagement(ServiceReference serviceReference) {
        this.mDSIAudioManagementSR = serviceReference;
        DSIAudioManagement dSIAudioManagement = (DSIAudioManagement)this.bundleContext.getService((ServiceReference)serviceReference);
        AudioStateMachine.getInstance().setAudioManagement((DSIAudioManagement)dSIAudioManagement);
        return dSIAudioManagement;
    }

    private void removeDSIAudioManagement(ServiceReference serviceReference, DSIAudioManagement dSIAudioManagement) {
        AudioStateMachine.getInstance().setAudioManagement(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.mDSIAudioManagementSR = null;
    }

    private Object addTMCService(ServiceReference serviceReference) {
        this.tmcServiceSR = serviceReference;
        TMCService tMCService = (TMCService)this.bundleContext.getService((ServiceReference)serviceReference);
        TMCGateway.getInstance().setService((TMCService)tMCService);
        return tMCService;
    }

    private void removeTMCService(ServiceReference serviceReference, TMCService tMCService) {
        TMCGateway.getInstance().setService(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.tmcServiceSR = null;
    }

    private Object addRenderingInfoProvider(ServiceReference serviceReference) {
        this.renderingInfoProviderSR = serviceReference;
        RenderingInfoProvider renderingInfoProvider = (RenderingInfoProvider)this.bundleContext.getService((ServiceReference)serviceReference);
        NavigationDSIListener.getInstance().updateRenderingInfoProvider((RenderingInfoProvider)renderingInfoProvider);
        return renderingInfoProvider;
    }

    private void removeRenderingInfoProvider(ServiceReference serviceReference, RenderingInfoProvider renderingInfoProvider) {
        NavigationDSIListener.getInstance().updateRenderingInfoProvider(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.renderingInfoProviderSR = null;
    }

    private Object addDSIBrowser(ServiceReference serviceReference) {
        Object object = serviceReference.getProperty((String)"DEVICE_INSTANCE");
        DSIBrowser dSIBrowser = null;
        if (((Integer)object).intValue() == 2) {
            this.logChannel.log((int)10000000, (int)262409);
            this.browserListenerSR = serviceReference;
            dSIBrowser = (DSIBrowser)this.bundleContext.getService((ServiceReference)serviceReference);
            DSIBrowserListener dSIBrowserListener = NavigationBrowser.getInstance().setDSIBrowser((DSIBrowser)dSIBrowser);
            Hashtable hashtable = new Hashtable();
            hashtable.put((Object)"DEVICE_NAME", (Object)(org.dsi.ifc.browser.DSIBrowserListener.class).getName());
            hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)2));
            this.mServiceRegistrationBrowser = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)dSIBrowserListener, (Dictionary)hashtable);
        }
        return dSIBrowser;
    }

    private void removeDSIBrowser(ServiceReference serviceReference, DSIBrowser dSIBrowser) {
        NavigationBrowser.getInstance().setDSIBrowser(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.browserListenerSR = null;
    }

    private Object addDSIGoogle(ServiceReference serviceReference) {
        this.googleServiceSR = serviceReference;
        DSIGoogle dSIGoogle = (DSIGoogle)this.bundleContext.getService((ServiceReference)serviceReference);
        GoogleSearchListener.getInstance().getGoogleSearchService().setDSIGoogle((DSIGoogle)dSIGoogle);
        return dSIGoogle;
    }

    private void removeDSIGoogle(ServiceReference serviceReference, DSIGoogle dSIGoogle) {
        GoogleSearchListener.getInstance().getGoogleSearchService().setDSIGoogle(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.googleServiceSR = null;
    }

    private Object addCombiService(ServiceReference serviceReference) {
        this.combiServiceSR = serviceReference;
        CombiService combiService = (CombiService)this.bundleContext.getService((ServiceReference)serviceReference);
        ClusterService.getInstance().setCombiService((CombiService)combiService);
        ClusterService.getInstance().initializeCombiService((CombiService)combiService);
        return combiService;
    }

    private void removeCombiService(ServiceReference serviceReference, CombiService combiService) {
        ClusterService.getInstance().setCombiService(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.combiServiceSR = null;
    }

    private DSIMapViewer addDSINaviMap(ServiceReference serviceReference) {
        this.mDSINavMapSR = serviceReference;
        DSIMapViewer dSIMapViewer = (DSIMapViewer)this.bundleContext.getService((ServiceReference)serviceReference);
        this.navigation.setDSINavMap((DSIMapViewer)dSIMapViewer);
        return dSIMapViewer;
    }

    private void removeDSINaviMap(ServiceReference serviceReference, DSIMapViewer dSIMapViewer) {
        this.navigation.setDSINavMap(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.mDSINavMapSR = null;
    }

    private DSICarService addDSICarService(ServiceReference serviceReference) {
        this.mDSICarServiceSR = serviceReference;
        DSICarService dSICarService = (DSICarService)this.bundleContext.getService((ServiceReference)serviceReference);
        this.navigation.setDSICarService((DSICarService)dSICarService);
        return dSICarService;
    }

    private void removeDSICarService(ServiceReference serviceReference, DSICarService dSICarService) {
        this.navigation.setDSICarService(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.mDSICarServiceSR = null;
    }

    private DSITmcOnRoute addDSITmcOnRoute(ServiceReference serviceReference) {
        this.mDSITmcOnRouteServiceSR = serviceReference;
        DSITmcOnRoute dSITmcOnRoute = (DSITmcOnRoute)this.bundleContext.getService((ServiceReference)serviceReference);
        TMCOnRouteService.getInstance().setDSI((DSITmcOnRoute)dSITmcOnRoute);
        return dSITmcOnRoute;
    }

    private void removeDSITmcOnRoute(ServiceReference serviceReference, DSITmcOnRoute dSITmcOnRoute) {
        TMCOnRouteService.getInstance().setDSI(null);
        this.bundleContext.ungetService((ServiceReference)serviceReference);
        this.mDSITmcOnRouteServiceSR = null;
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
    }

}

