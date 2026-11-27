/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.EngineeringApp;
import de.audi.tghu.redengineering.app.EngineeringDiagnosisGateway;
import de.audi.tghu.redengineering.app.ie.IEActivator;
import de.audi.tghu.swdl.app.SwdlApp;
import java.util.ArrayList;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder;
import org.dsi.ifc.mostinfo.DSIMOSTInfo;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class EngineeringActivator
extends AbstractActivator {
    private static EngineeringActivator instance;
    static BundleContext context;
    static EngineeringApp engApp;
    ServiceTracker tracker;
    public static final ArrayList dsiInstances;
    private IEActivator ieActivator;
    private ServiceRegistration sRegHMIApplication;
    private ServiceRegistration sRegDSISwDownload;
    private ServiceRegistration sRegDSIAudioMgmt;
    private ServiceRegistration sRegSwDiagProxy;
    private ServiceRegistration sRegIRC;

    public static EngineeringActivator getInstance() {
        if (instance == null) {
            instance = new EngineeringActivator();
        }
        return instance;
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("Before Activator.");
        context = bundleContext;
        engApp = new EngineeringApp(bundleContext);
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", (de.audi.tghu.redengineering.app.EngineeringApp.class).getName());
        hashtable.put("moduleID", new Integer(13));
        this.sRegHMIApplication = this.bundleContext.registerService(new String[]{(de.audi.atip.msg.MessageListener.class).getName(), (de.audi.atip.statemachine.ActionProxy.class).getName(), (de.audi.atip.power.PowerEventListener.class).getName()}, (Object)engApp, (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.mostinfo.DSIMOSTInfoListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegDSIAudioMgmt = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)EngineeringActivator.engApp.mostHandler.getDsiHandler(), (Dictionary)hashtable);
        hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegIRC = this.bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)EngineeringActivator.engApp.irc.getDsiHandler(), (Dictionary)hashtable);
        this.initTracker();
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.mostinfo.DSIMOSTInfo.class).getName(), 0);
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder.class).getName(), 0);
        if (this.ieActivator == null) {
            this.ieActivator = new IEActivator(this.bundleContext, SwdlApp.modelPool);
        }
        this.ieActivator.start();
        this.sRegSwDiagProxy = this.bundleContext.registerService((de.audi.atip.diag.sw.SwDiagnosisGateway.class).getName(), (Object)new EngineeringDiagnosisGateway(engApp), null);
        engApp.startMemPollTimer();
        this.logTimestamp("After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.sRegHMIApplication != null) {
            this.sRegHMIApplication.unregister();
            this.sRegHMIApplication = null;
        }
        if (this.sRegDSISwDownload != null) {
            this.sRegDSISwDownload.unregister();
            this.sRegDSISwDownload = null;
        }
        if (this.sRegDSIAudioMgmt != null) {
            this.sRegDSIAudioMgmt.unregister();
            this.sRegDSIAudioMgmt = null;
        }
        if (this.sRegSwDiagProxy != null) {
            this.sRegSwDiagProxy.unregister();
            this.sRegSwDiagProxy = null;
        }
        if (this.sRegIRC != null) {
            this.sRegIRC.unregister();
            this.sRegIRC = null;
        }
        if (this.ieActivator != null) {
            this.ieActivator.stop();
            this.ieActivator = null;
        }
        context = null;
        super.stop(bundleContext);
    }

    protected void initTracker() {
        Filter filter = null;
        try {
            filter = context.createFilter("(&(objectClass=org.dsi.ifc.*) (!(objectClass=*Listener)))");
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            invalidSyntaxException.printStackTrace();
        }
        this.tracker = new ServiceTracker(context, filter, new ServiceTrackerCustomizer(){
            Object deviceName;

            public Object addingService(ServiceReference serviceReference) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                Object object = context.getService(serviceReference);
                dsiInstances.add(object);
                if (this.deviceName.equals((org.dsi.ifc.mostinfo.DSIMOSTInfo.class).getName())) {
                    EngineeringActivator.engApp.mostHandler.getDsiHandler().setDSIMost((DSIMOSTInfo)object);
                    EngineeringActivator.getLogChannel("App.Engineering.DSI").log(1000000, 0x110001);
                }
                if (this.deviceName.equals((org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder.class).getName())) {
                    EngineeringActivator.engApp.irc.getDsiHandler().setDSI((DSIInfotainmentRecorder)object);
                    EngineeringActivator.getLogChannel("App.Engineering.DSI").log(1000000, 0x110002);
                }
                return object;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                dsiInstances.remove(object);
                context.ungetService(serviceReference);
                if (this.deviceName.equals((org.dsi.ifc.mostinfo.DSIMOSTInfo.class).getName())) {
                    EngineeringActivator.getLogChannel("App.Engineering.DSI").log(1000000, 0x110003);
                    EngineeringActivator.engApp.mostHandler.getDsiHandler().setDSIMost(null);
                }
            }
        });
        this.tracker.open();
    }

    public static LogChannel getLogChannel(String string) {
        return Framework.getLogChannel(string);
    }

    static {
        dsiInstances = new ArrayList(504);
    }
}

