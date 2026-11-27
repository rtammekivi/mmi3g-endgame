/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.log;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.AbstractModelBank;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.log.LogSink;
import de.audi.atip.msg.MessageListener;
import de.audi.tghu.log.LogServImpl;
import de.audi.tghu.log.OSGiListener;
import de.audi.tghu.log.StandardConsoleSink;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class LogActivator
extends AbstractFrameworkActivator {
    private static LogActivator activator = null;
    static final String LOGCH_NAME = "LogService_Main";
    private static final boolean STD_CONSOLE_SINK_ACTIVE = true;
    private static ServiceRegistration sregLogService;
    private ServiceTracker tracker;
    private LogSink stdConsoleSink;
    private OSGiListener osgiLis;

    private LogActivator() {
        super("FwLog");
    }

    public static synchronized LogActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new LogActivator();
            activator.startLastMode(Framework.getBundleContext());
            AbstractModelBank.initLogging(LogServImpl.getInstance());
        }
        return activator;
    }

    public static synchronized LogChannelFactory getService() throws Exception {
        return (LogChannelFactory)LogActivator.getActivator().getServiceInstance();
    }

    public Object getServiceInstance() {
        return LogServImpl.getInstance();
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        Framework.getMessageDistributor().addListener((MessageListener)((Object)this.stdConsoleSink));
        this.logTimestamp("After Activator");
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        if ((this.bc = bundleContext) == null) {
            return;
        }
        this.osgiLis = new OSGiListener();
        AbstractFrameworkActivator.logChBenchmark = LogServImpl.getInstance().getLogChannel("Ext.Benchmark");
        this.initTracker();
        super.startLastMode(bundleContext);
        this.stdConsoleSink = new StandardConsoleSink();
        LogServImpl.getInstance().addLogSink(this.stdConsoleSink);
        this.stdConsoleSink.setConfiguration(LogServImpl.decodeLogConfig(System.getProperty("LOG")));
        sregLogService = bundleContext.registerService((org.osgi.service.log.LogService.class).getName(), (Object)this.osgiLis, null);
        this.logTimestamp("After LastMode-Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (sregLogService != null) {
            sregLogService.unregister();
        }
        LogServImpl.getInstance().removeLogSink(this.stdConsoleSink);
        LogServImpl.getInstance().deinit();
        this.tracker.close();
        super.stop(bundleContext);
    }

    protected void initTracker() {
        this.tracker = new ServiceTracker(this.bc, (de.audi.atip.log.LogSink.class).getName(), new ServiceTrackerCustomizer(){

            public Object addingService(ServiceReference serviceReference) {
                return LogServImpl.getInstance().addLogSink((LogSink)LogActivator.this.bc.getService(serviceReference));
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                LogServImpl.getInstance().removeLogSink((LogSink)object);
            }
        });
        this.tracker.open();
    }

}

