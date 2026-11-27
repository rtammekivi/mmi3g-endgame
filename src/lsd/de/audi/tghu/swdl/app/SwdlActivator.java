/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.EngineeringActivator;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlDiagnosisGateway;
import java.util.ArrayList;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfo;
import org.dsi.ifc.swdllogging.DSISwdlLogging;
import org.dsi.ifc.swdlprogress.DSISwdlProgress;
import org.dsi.ifc.swdlselection.DSISwdlSelection;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class SwdlActivator
extends AbstractActivator {
    static SwdlApp swdlApp;
    static LogChannel log;
    ServiceTracker tracker;
    public static final ArrayList dsiInstances;
    private ServiceRegistration sRegHMIApplication;
    private ServiceRegistration sRegDSIAudioMgmt;
    private ServiceRegistration sRegHMIAudioManagementListener;
    private ServiceRegistration sRegSwDiagProxy;
    private ServiceRegistration sRegSdsHandler;
    private ServiceRegistration sRegDSISwdlDeviceInfo;
    private ServiceRegistration sRegDSISwdlSelection;
    private ServiceRegistration sRegDSISwdlProgress;
    private ServiceRegistration sRegDSISwdlLogging;

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("Before Activator.");
        log = Framework.getLogChannel("App.Swdl.DSI");
        this.initLogMessages(17);
        swdlApp = new SwdlApp(bundleContext);
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", (de.audi.tghu.swdl.app.SwdlApp.class).getName());
        hashtable.put("moduleID", new Integer(17));
        this.sRegHMIApplication = bundleContext.registerService(new String[]{(de.audi.atip.hmi.HMIApplication.class).getName(), (de.audi.atip.msg.MessageListener.class).getName(), (de.audi.atip.statemachine.ActionProxy.class).getName(), (de.audi.atip.power.PowerEventListener.class).getName(), (de.audi.atip.swdl.CustomerUpdate.class).getName()}, (Object)swdlApp, (Dictionary)hashtable);
        Hashtable hashtable2 = new Hashtable();
        ((Dictionary)hashtable2).put("CLIENT_ID", new Integer(4));
        this.sRegHMIAudioManagementListener = bundleContext.registerService((de.audi.atip.interapp.HMIAudioManagementListener.class).getName(), (Object)SwdlActivator.swdlApp.audioHandler, (Dictionary)hashtable2);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.audiomanagement.DSIAudioManagementListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegDSIAudioMgmt = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)SwdlActivator.swdlApp.audioHandler, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfoListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegDSISwdlDeviceInfo = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)swdlApp.getDeviceInfoDSIHandler(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.swdllogging.DSISwdlLoggingListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegDSISwdlLogging = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)swdlApp.getLoggingDSIHandler(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.swdlprogress.DSISwdlProgressListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegDSISwdlProgress = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)swdlApp.getProgressDSIHandler(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.swdlselection.DSISwdlSelectionListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegDSISwdlSelection = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)swdlApp.getSelectionDSIHandler(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put("moduleID", new Integer(swdlApp.getId()));
        this.sRegSdsHandler = this.bundleContext.registerService((de.audi.atip.sds.SDSApplication.class).getName(), (Object)swdlApp, (Dictionary)hashtable);
        this.initTracker();
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfo.class).getName(), 0);
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.swdllogging.DSISwdlLogging.class).getName(), 0);
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.swdlprogress.DSISwdlProgress.class).getName(), 0);
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.swdlselection.DSISwdlSelection.class).getName(), 0);
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName(), 0);
        this.sRegSwDiagProxy = bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new SwdlDiagnosisGateway(swdlApp), null);
        EngineeringActivator.getInstance().start(bundleContext);
        this.logTimestamp("After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        EngineeringActivator.getInstance().stop(bundleContext);
        if (this.sRegHMIApplication != null) {
            this.sRegHMIApplication.unregister();
            this.sRegHMIApplication = null;
        }
        if (this.sRegDSISwdlDeviceInfo != null) {
            this.sRegDSISwdlDeviceInfo.unregister();
            this.sRegDSISwdlDeviceInfo = null;
        }
        if (this.sRegDSISwdlLogging != null) {
            this.sRegDSISwdlLogging.unregister();
            this.sRegDSISwdlLogging = null;
        }
        if (this.sRegDSISwdlProgress != null) {
            this.sRegDSISwdlProgress.unregister();
            this.sRegDSISwdlProgress = null;
        }
        if (this.sRegDSISwdlSelection != null) {
            this.sRegDSISwdlSelection.unregister();
            this.sRegDSISwdlSelection = null;
        }
        if (this.sRegHMIAudioManagementListener != null) {
            this.sRegHMIAudioManagementListener.unregister();
            this.sRegHMIAudioManagementListener = null;
        }
        if (this.sRegDSIAudioMgmt != null) {
            this.sRegDSIAudioMgmt.unregister();
            this.sRegDSIAudioMgmt = null;
        }
        if (this.sRegSwDiagProxy != null) {
            this.sRegSwDiagProxy.unregister();
            this.sRegSwDiagProxy = null;
        }
        if (this.sRegSdsHandler != null) {
            this.sRegSdsHandler.unregister();
            this.sRegSdsHandler = null;
        }
        super.stop(bundleContext);
    }

    protected void initTracker() {
        Filter filter = null;
        try {
            filter = this.bundleContext.createFilter("(&(objectClass=org.dsi.ifc.*) (!(objectClass=*Listener)))");
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            invalidSyntaxException.printStackTrace();
        }
        this.tracker = new ServiceTracker(this.bundleContext, filter, new ServiceTrackerCustomizer(){
            Object deviceName;

            public Object addingService(ServiceReference serviceReference) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                Object object = SwdlActivator.this.bundleContext.getService(serviceReference);
                dsiInstances.add(object);
                if (this.deviceName.equals((org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfo.class).getName())) {
                    swdlApp.setSwdlDeviceInfoDSI((DSISwdlDeviceInfo)object);
                    log.log(1000000, 1114300);
                    return SwdlActivator.swdlApp.getDeviceInfoDSIHandler().dsi;
                }
                if (this.deviceName.equals((org.dsi.ifc.swdlselection.DSISwdlSelection.class).getName())) {
                    swdlApp.setSwdlSelectionDSI((DSISwdlSelection)object);
                    log.log(1000000, 1114301);
                    return SwdlActivator.swdlApp.getSelectionDSIHandler().dsi;
                }
                if (this.deviceName.equals((org.dsi.ifc.swdlprogress.DSISwdlProgress.class).getName())) {
                    swdlApp.setSwdlProgressDSI((DSISwdlProgress)object);
                    log.log(1000000, 1114302);
                    return SwdlActivator.swdlApp.getProgressDSIHandler().dsi;
                }
                if (this.deviceName.equals((org.dsi.ifc.swdllogging.DSISwdlLogging.class).getName())) {
                    swdlApp.setSwdlLoggingDSI((DSISwdlLogging)object);
                    log.log(1000000, 1114303);
                    return SwdlActivator.swdlApp.getLoggingDSIHandler().dsi;
                }
                if (this.deviceName.equals((org.dsi.ifc.audiomanagement.DSIAudioManagement.class).getName())) {
                    swdlApp.setAudioManagementDSI((DSIAudioManagement)object);
                    log.log(1000000, 0x1100C0);
                    return SwdlActivator.swdlApp.audioHandler.audioDSI;
                }
                return object;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                dsiInstances.remove(object);
                SwdlActivator.this.bundleContext.ungetService(serviceReference);
                if (object == SwdlActivator.swdlApp.getDeviceInfoDSIHandler().dsi) {
                    log.log(1000000, 0x1100C1);
                    swdlApp.setSwdlDeviceInfoDSI(null);
                } else if (object == SwdlActivator.swdlApp.getSelectionDSIHandler().dsi) {
                    log.log(1000000, 1114306);
                    swdlApp.setSwdlSelectionDSI(null);
                } else if (object == SwdlActivator.swdlApp.getProgressDSIHandler().dsi) {
                    log.log(1000000, 1114307);
                    swdlApp.setSwdlProgressDSI(null);
                } else if (object == SwdlActivator.swdlApp.getLoggingDSIHandler().dsi) {
                    log.log(1000000, 1114308);
                    swdlApp.setSwdlLoggingDSI(null);
                } else if (object.equals(SwdlActivator.swdlApp.audioHandler.audioDSI)) {
                    log.log(1000000, 1114309);
                    SwdlActivator.swdlApp.audioHandler.audioDSI = null;
                }
            }
        });
        this.tracker.open();
    }

    static {
        log = null;
        dsiInstances = new ArrayList(20);
    }
}

