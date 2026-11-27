/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.addressbook.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.interapp.BTHMIAppService;
import de.audi.atip.interapp.PhoneService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.addressbook.app.AddressBookApplication;
import de.audi.tghu.addressbook.app.AddressBookDiag;
import de.audi.tghu.addressbook.app.AddressBookHMIApplication;
import de.audi.tghu.addressbook.app.AddressBookModelBank;
import de.audi.tghu.addressbook.app.PhoneGateway;
import de.audi.tghu.addressbook.app.ProfileManager;
import de.audi.tghu.addressbook.app.common.ADBNavAsiaService;
import de.audi.tghu.addressbook.app.common.ADBNaviService;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSHandler;
import de.audi.tghu.addressbook.app.sds.AddressBookSDSProxy;
import de.audi.tghu.addressbook.app.vcardexchange.VCardExchanger;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.addressbook.DSIAddressbook;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.profilemanager.DSIProfileManager;
import org.dsi.ifc.vcardexchange.DSIVCardExchange;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class AddressBookActivator
extends AbstractActivator
implements BundleActivator,
ServiceTrackerCustomizer {
    public static final int DEVICE_INSTANCE_ADB_MAIN = 0;
    private AddressBookApplication appAdr;
    private ProfileManager profileManager;
    private VCardExchanger vCardExchanger;
    private ServiceTracker addressbookServiceTracker;
    private ServiceTracker profileManagerServiceTracker;
    private ServiceTracker vCardExchangerServiceTracker;
    private ServiceTracker phoneServiceTracker;
    private ServiceTracker sdsTracker;
    private ServiceTracker naviServiceTracker;
    private ServiceTracker navAsiaServiceTracker;
    private ServiceTracker btServiceTracker;
    private ServiceRegistration swDiagSR;
    private ServiceRegistration hmiAppSR;
    private ServiceRegistration actionProxySR;
    private ServiceRegistration powerEventListenerSR;
    private ServiceRegistration messageListenerSR;
    private ServiceRegistration interAppSR;
    private ServiceRegistration sdsServiceSR;
    private ServiceRegistration dsiListenerSR;
    private ServiceRegistration profileManagerListenerSR;
    private ServiceRegistration vCardExchangerListenerSR;
    private static LogChannel log;
    private static LogChannel profileManagerLog;
    private static LogChannel sdsLog;
    private static LogChannel importExportLog;
    private PhoneGateway phoneGateway;

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.logTimestamp((String)"Before Activator.");
        this.initLogMessages((int)7);
        log = this.getLogChannelFactory().getLogChannel((String)"App.AddressBook.Main");
        profileManagerLog = this.getLogChannelFactory().getLogChannel((String)"App.AddressBook.Profiles");
        sdsLog = this.getLogChannelFactory().getLogChannel((String)"App.AddressBook.SDS");
        importExportLog = this.getLogChannelFactory().getLogChannel((String)"App.AddressBook.vCardExchange");
        this.appAdr = AddressBookApplication.getInstance();
        this.profileManager = ProfileManager.getInstance();
        this.phoneGateway = PhoneGateway.getInstance();
        this.vCardExchanger = new VCardExchanger((LogChannel)importExportLog, (AddressBookModelBank)this.appAdr.getModelBank());
        this.appAdr.setVCardExchanger((VCardExchanger)this.vCardExchanger);
        this.trackServices((BundleContext)bundleContext);
        this.registerServices((BundleContext)bundleContext);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.addressbook.DSIAddressbook.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.profilemanager.DSIProfileManager.class).getName(), (int)0);
        Framework.getJDSIAdmin().startDSIService((String)(org.dsi.ifc.vcardexchange.DSIVCardExchange.class).getName(), (int)0);
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.stopTrackingServices();
        this.appAdr = null;
        this.profileManager = null;
        this.vCardExchanger = null;
        this.unregisterServices();
        super.stop((BundleContext)bundleContext);
    }

    private void trackServices(BundleContext bundleContext) {
        this.addressbookServiceTracker = new ServiceTracker((BundleContext)bundleContext, (String)(org.dsi.ifc.addressbook.DSIAddressbook.class).getName(), (ServiceTrackerCustomizer)this);
        this.addressbookServiceTracker.open();
        this.profileManagerServiceTracker = new ServiceTracker((BundleContext)bundleContext, (String)(org.dsi.ifc.profilemanager.DSIProfileManager.class).getName(), (ServiceTrackerCustomizer)this);
        this.profileManagerServiceTracker.open();
        this.vCardExchangerServiceTracker = new ServiceTracker((BundleContext)bundleContext, (String)(org.dsi.ifc.vcardexchange.DSIVCardExchange.class).getName(), (ServiceTrackerCustomizer)this);
        this.vCardExchangerServiceTracker.open();
        this.phoneServiceTracker = new ServiceTracker((BundleContext)bundleContext, (String)(de.audi.atip.interapp.PhoneService.class).getName(), (ServiceTrackerCustomizer)this);
        this.phoneServiceTracker.open();
        this.sdsTracker = new ServiceTracker((BundleContext)bundleContext, (String)(de.audi.atip.sds.SDSService.class).getName(), (ServiceTrackerCustomizer)this);
        this.sdsTracker.open();
        this.naviServiceTracker = new ServiceTracker((BundleContext)bundleContext, (String)(de.audi.tghu.addressbook.app.common.ADBNaviService.class).getName(), (ServiceTrackerCustomizer)this);
        this.naviServiceTracker.open();
        this.navAsiaServiceTracker = new ServiceTracker((BundleContext)bundleContext, (String)(de.audi.tghu.addressbook.app.common.ADBNavAsiaService.class).getName(), (ServiceTrackerCustomizer)this);
        this.navAsiaServiceTracker.open();
        this.btServiceTracker = new ServiceTracker((BundleContext)bundleContext, (String)(de.audi.atip.interapp.BTHMIAppService.class).getName(), (ServiceTrackerCustomizer)this);
        this.btServiceTracker.open();
    }

    private void stopTrackingServices() {
        if (this.addressbookServiceTracker != null) {
            this.addressbookServiceTracker.close();
            this.addressbookServiceTracker = null;
        }
        if (this.phoneServiceTracker != null) {
            this.phoneServiceTracker.close();
            this.phoneServiceTracker = null;
        }
        if (this.profileManagerServiceTracker != null) {
            this.profileManagerServiceTracker.close();
            this.profileManagerServiceTracker = null;
        }
        if (this.vCardExchangerServiceTracker != null) {
            this.vCardExchangerServiceTracker.close();
            this.vCardExchangerServiceTracker = null;
        }
        if (this.sdsTracker != null) {
            this.sdsTracker.close();
            this.sdsTracker = null;
        }
        if (this.naviServiceTracker != null) {
            this.naviServiceTracker.close();
            this.naviServiceTracker = null;
        }
        if (this.navAsiaServiceTracker != null) {
            this.navAsiaServiceTracker.close();
            this.navAsiaServiceTracker = null;
        }
        if (this.btServiceTracker != null) {
            this.btServiceTracker.close();
            this.btServiceTracker = null;
        }
    }

    private void registerServices(BundleContext bundleContext) {
        this.swDiagSR = bundleContext.registerService((String)(de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)AddressBookDiag.getInstance(), (Dictionary)AddressBookActivator.createServiceProperties());
        this.hmiAppSR = bundleContext.registerService((String)(de.audi.atip.hmi.HMIApplication.class).getName(), (Object)AddressBookHMIApplication.getInstance(), (Dictionary)AddressBookActivator.createServiceProperties());
        this.actionProxySR = bundleContext.registerService((String)(de.audi.atip.statemachine.ActionProxy.class).getName(), (Object)this.appAdr, (Dictionary)AddressBookActivator.createServiceProperties());
        this.powerEventListenerSR = bundleContext.registerService((String)(de.audi.atip.power.PowerEventListener.class).getName(), (Object)this.appAdr, (Dictionary)AddressBookActivator.createServiceProperties());
        this.messageListenerSR = bundleContext.registerService((String)(de.audi.atip.msg.MessageListener.class).getName(), (Object)this.appAdr, (Dictionary)AddressBookActivator.createServiceProperties());
        this.interAppSR = bundleContext.registerService((String)(de.audi.atip.interapp.ADBHMIAppService.class).getName(), (Object)this.appAdr, (Dictionary)AddressBookActivator.createServiceProperties((String)"AddressBookInterHMIAppService"));
        this.dsiListenerSR = bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.appAdr, (Dictionary)AddressBookActivator.createDSIListenerProperties((String)(org.dsi.ifc.addressbook.DSIAddressbookListener.class).getName(), (int)0));
        this.profileManagerListenerSR = this.bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.profileManager, (Dictionary)AddressBookActivator.createDSIListenerProperties((String)(org.dsi.ifc.profilemanager.DSIProfileManagerListener.class).getName(), (int)0));
        this.vCardExchangerListenerSR = bundleContext.registerService((String)(org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.vCardExchanger, (Dictionary)AddressBookActivator.createDSIListenerProperties((String)(org.dsi.ifc.vcardexchange.DSIVCardExchangeListener.class).getName(), (int)0));
    }

    private void unregisterServices() {
        if (this.swDiagSR != null) {
            this.swDiagSR.unregister();
            this.swDiagSR = null;
        }
        if (this.hmiAppSR != null) {
            this.hmiAppSR.unregister();
            this.hmiAppSR = null;
        }
        if (this.actionProxySR != null) {
            this.actionProxySR.unregister();
            this.actionProxySR = null;
        }
        if (this.powerEventListenerSR != null) {
            this.powerEventListenerSR.unregister();
            this.powerEventListenerSR = null;
        }
        if (this.messageListenerSR != null) {
            this.messageListenerSR.unregister();
            this.messageListenerSR = null;
        }
        if (this.interAppSR != null) {
            this.interAppSR.unregister();
            this.interAppSR = null;
        }
        if (this.sdsServiceSR != null) {
            this.sdsServiceSR.unregister();
            this.sdsServiceSR = null;
        }
        if (this.dsiListenerSR != null) {
            this.dsiListenerSR.unregister();
            this.dsiListenerSR = null;
        }
        if (this.profileManagerListenerSR != null) {
            this.profileManagerListenerSR.unregister();
            this.profileManagerListenerSR = null;
        }
        if (this.vCardExchangerListenerSR != null) {
            this.vCardExchangerListenerSR.unregister();
            this.vCardExchangerListenerSR = null;
        }
    }

    public static LogChannel getLog() {
        return log;
    }

    public static LogChannel getProfileManagerLog() {
        return profileManagerLog;
    }

    public static LogChannel getSDSLog() {
        return sdsLog;
    }

    public Object addingService(ServiceReference serviceReference) {
        String string2 = (String)serviceReference.getProperty((String)"ApplicationName");
        if (string2 != null) {
            if (string2.equals((Object)"AppSDSManager")) {
                SDSService sDSService = (SDSService)this.bundleContext.getService((ServiceReference)serviceReference);
                AddressBookSDSProxy.delaySDS = false;
                AddressBookSDSHandler addressBookSDSHandler = AddressBookSDSProxy.getInstance().reinitSDS();
                addressBookSDSHandler.setSDSService((SDSService)sDSService);
                sdsLog.log((int)10000000, (int)458755);
                sdsLog.log((int)10000000, (int)458756, (Object)(de.audi.atip.sds.SDSApplication.class).getName());
                this.sdsServiceSR = this.bundleContext.registerService((String)(de.audi.atip.sds.SDSApplication.class).getName(), (Object)addressBookSDSHandler, (Dictionary)AddressBookActivator.createServiceProperties());
                return sDSService;
            }
            if (string2.equals((Object)"AppPhone")) {
                PhoneService phoneService = (PhoneService)this.bundleContext.getService((ServiceReference)serviceReference);
                this.phoneGateway.setPhoneService((PhoneService)phoneService);
                return phoneService;
            }
            if (string2.equals((Object)"AppNavi")) {
                ADBNaviService aDBNaviService = (ADBNaviService)this.bundleContext.getService((ServiceReference)serviceReference);
                this.appAdr.getNaviGateway().setNaviService((ADBNaviService)aDBNaviService);
                return aDBNaviService;
            }
            if (string2.equals((Object)"de.audi.tghu.navasia.app.NavAsiaApplication")) {
                ADBNavAsiaService aDBNavAsiaService = (ADBNavAsiaService)this.bundleContext.getService((ServiceReference)serviceReference);
                this.appAdr.setNavAsiaService((ADBNavAsiaService)aDBNavAsiaService);
                return aDBNavAsiaService;
            }
            if (string2.equals((Object)"BluetoothInterHMIAppService")) {
                BTHMIAppService bTHMIAppService = (BTHMIAppService)this.bundleContext.getService((ServiceReference)serviceReference);
                this.vCardExchanger.setBTService((BTHMIAppService)bTHMIAppService);
                return bTHMIAppService;
            }
        }
        String string;
        if ((string = (String)serviceReference.getProperty((String)"DEVICE_NAME")) != null) {
            if (string.equals((Object)(org.dsi.ifc.addressbook.DSIAddressbook.class).getName())) {
                Integer n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE");
                if (n != null && n.intValue() == 0) {
                    DSIAddressbook dSIAddressbook = (DSIAddressbook)this.bundleContext.getService((ServiceReference)serviceReference);
                    this.appAdr.setDSIAdr((DSIAddressbook)dSIAddressbook);
                    return dSIAddressbook;
                }
            } else {
                if (string.equals((Object)(org.dsi.ifc.profilemanager.DSIProfileManager.class).getName())) {
                    DSIProfileManager dSIProfileManager = (DSIProfileManager)this.bundleContext.getService((ServiceReference)serviceReference);
                    this.profileManager.setDSIProfileManager((DSIProfileManager)dSIProfileManager);
                    return dSIProfileManager;
                }
                if (string.equals((Object)(org.dsi.ifc.vcardexchange.DSIVCardExchange.class).getName())) {
                    DSIVCardExchange dSIVCardExchange = (DSIVCardExchange)this.bundleContext.getService((ServiceReference)serviceReference);
                    this.vCardExchanger.setDSIVCardExchange((DSIVCardExchange)dSIVCardExchange);
                    return dSIVCardExchange;
                }
            }
        }
        return null;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        String string2 = (String)serviceReference.getProperty((String)"ApplicationName");
        if (string2 != null) {
            if (string2.equals((Object)"AppSDSManager")) {
                AddressBookSDSProxy.getInstance().getSDSHandler().unsetSDSService();
                this.bundleContext.ungetService((ServiceReference)serviceReference);
            } else if (string2.equals((Object)"AppPhone")) {
                this.phoneGateway.setPhoneService(null);
                this.bundleContext.ungetService((ServiceReference)serviceReference);
            } else if (string2.equals((Object)"AppNavi")) {
                this.appAdr.getNaviGateway().setNaviService(null);
                this.bundleContext.ungetService((ServiceReference)serviceReference);
            } else if (string2.equals((Object)"de.audi.tghu.navasia.app.NavAsiaApplication")) {
                this.appAdr.setNavAsiaService(null);
                this.bundleContext.ungetService((ServiceReference)serviceReference);
            } else if (string2.equals((Object)"BluetoothInterHMIAppService")) {
                this.vCardExchanger.setBTService(null);
                this.bundleContext.ungetService((ServiceReference)serviceReference);
            }
        }
        String string;
        if ((string = (String)serviceReference.getProperty((String)"DEVICE_NAME")) != null) {
            if (string.equals((Object)(org.dsi.ifc.addressbook.DSIAddressbook.class).getName())) {
                Integer n = (Integer)serviceReference.getProperty((String)"DEVICE_INSTANCE");
                if (n != null && n.intValue() == 0) {
                    this.appAdr.setDSIAdr(null);
                    try {
                        ((DSIAddressbook)object).clearNotification((DSIListener)this.appAdr);
                    }
                    catch (Exception exception) {
                        this.appAdr.handleDSIException((Exception)exception, (String)"Exception while trying to unregister as listener.");
                    }
                    this.bundleContext.ungetService((ServiceReference)serviceReference);
                }
            } else if (string.equals((Object)(org.dsi.ifc.profilemanager.DSIProfileManager.class).getName())) {
                this.profileManager.setDSIProfileManager(null);
                try {
                    ((DSIProfileManager)object).clearNotification((DSIListener)this.profileManager);
                }
                catch (Exception exception) {
                    this.appAdr.handleDSIException((Exception)exception, (String)"Exception while trying to unregister as listener.");
                }
                this.bundleContext.ungetService((ServiceReference)serviceReference);
            } else if (string.equals((Object)(org.dsi.ifc.vcardexchange.DSIVCardExchange.class).getName())) {
                this.vCardExchanger.setDSIVCardExchange(null);
                try {
                    ((DSIVCardExchange)object).clearNotification((DSIListener)this.profileManager);
                }
                catch (Exception exception) {
                    this.appAdr.handleDSIException((Exception)exception, (String)"Exception while trying to unregister as listener.");
                }
                this.bundleContext.ungetService((ServiceReference)serviceReference);
            }
        }
    }

    private static Hashtable createServiceProperties() {
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)(de.audi.tghu.addressbook.app.AddressBookApplication.class).getName());
        hashtable.put((Object)"moduleID", (Object)new Integer((int)7));
        return hashtable;
    }

    private static Hashtable createServiceProperties(String string) {
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"ApplicationName", (Object)string);
        hashtable.put((Object)"moduleID", (Object)new Integer((int)7));
        return hashtable;
    }

    private static Hashtable createDSIListenerProperties(String string, int n) {
        Hashtable hashtable = new Hashtable();
        hashtable.put((Object)"DEVICE_NAME", (Object)string);
        hashtable.put((Object)"DEVICE_INSTANCE", (Object)new Integer((int)n));
        return hashtable;
    }

}

