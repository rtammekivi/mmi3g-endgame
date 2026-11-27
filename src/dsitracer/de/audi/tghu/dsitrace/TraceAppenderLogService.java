// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace;

import java.net.URL;
import java.util.Dictionary;
import java.io.InputStream;
import org.osgi.framework.BundleException;
import java.util.Properties;
import java.util.Hashtable;
import org.osgi.framework.Bundle;
import java.io.Writer;
import java.io.PrintWriter;
import java.io.StringWriter;
import org.osgi.framework.ServiceReference;
import org.osgi.service.log.LogService;

public class TraceAppenderLogService implements LogService
{
    public static final String SERVICE_NAME = "de.audi.tghu.LogService";
    private ITraceRegistry registry;
    private static String DEFAULT_CHANNEL_NAME;
    private static String LOG_EVENT_MARKER;
    private static String THROWABLE_MARKER;
    private static final String[] LEVELS;
    
    public TraceAppenderLogService(final ITraceRegistry registry) {
        this.registry = registry;
    }
    
    public void log(final int n, final String s) {
        this.log(null, n, s, null);
    }
    
    public void log(final int n, final String s, final Throwable t) {
        this.log(null, n, s, t);
    }
    
    public void log(final ServiceReference serviceReference, final int n, final String s) {
        this.log(serviceReference, n, s, null);
    }
    
    public void log(final ServiceReference serviceReference, final int n, final String s, final Throwable t) {
        final String channelName = this.getChannelName(serviceReference);
        final String content = this.buildLogEventContent(channelName, n, s, t);
        this.callAppenders(content);
    }
    
    private String buildLogEventContent(final String x, final int n, final String x2, final Throwable t) {
        final StringWriter out = new StringWriter(60);
        final PrintWriter s = new PrintWriter(out);
        s.print(TraceAppenderLogService.LOG_EVENT_MARKER);
        s.println(x);
        this.writeLevel(s, n);
        s.println(x2);
        if (t != null) {
            s.print(TraceAppenderLogService.THROWABLE_MARKER);
            t.printStackTrace(s);
        }
        s.flush();
        final String string = out.toString();
        s.close();
        return string;
    }
    
    private String getChannelName(final ServiceReference serviceReference) {
        if (serviceReference == null) {
            return TraceAppenderLogService.DEFAULT_CHANNEL_NAME;
        }
        if (serviceReference instanceof LogChannel) {
            final LogChannel logChannel = (LogChannel)serviceReference;
            return (String)logChannel.bundle.getHeaders().get("Channel-Name");
        }
        final Bundle bundle = serviceReference.getBundle();
        if (bundle != null) {
            return "Bundle-" + bundle.getBundleId();
        }
        return serviceReference.toString();
    }
    
    private void writeLevel(final PrintWriter printWriter, final int n) {
        switch (n) {
            case 1: {
                printWriter.println(TraceAppenderLogService.LEVELS[1]);
                break;
            }
            case 2: {
                printWriter.println(TraceAppenderLogService.LEVELS[2]);
                break;
            }
            case 3: {
                printWriter.println(TraceAppenderLogService.LEVELS[3]);
                break;
            }
            case 4: {
                printWriter.println(TraceAppenderLogService.LEVELS[4]);
                break;
            }
            default: {
                printWriter.println(TraceAppenderLogService.LEVELS[0]);
                break;
            }
        }
    }
    
    private void callAppenders(final String s) {
        if (this.registry != null) {
            this.registry.callAppenders(this.registry.newInternalEvent(s));
        }
    }
    
    public static ServiceReference newLogChannelServiceReference(final String s) {
        return (ServiceReference)new LogChannel(s);
    }
    
    static {
        TraceAppenderLogService.DEFAULT_CHANNEL_NAME = "RootLogChannel";
        TraceAppenderLogService.LOG_EVENT_MARKER = "$@";
        TraceAppenderLogService.THROWABLE_MARKER = "~";
        LEVELS = new String[] { "-", "ERROR", "WARN", "INFO", "DEBUG" };
    }
    
    static final class LogChannel implements ServiceReference
    {
        private Properties serviceProps;
        private Bundle bundle;
        static final String CHANNEL_NAME = "Channel-Name";
        
        public LogChannel(final String value) {
            final Properties properties = new Properties();
            properties.setProperty("Channel-Name", value);
            this.serviceProps = new Properties();
            this.bundle = (Bundle)new ChannelBundle(properties);
        }
        
        public LogChannel(final Properties defaults, final Properties properties) {
            this.serviceProps = new Properties(defaults);
            this.bundle = (Bundle)new ChannelBundle(properties);
        }
        
        public Object getProperty(final String key) {
            return this.serviceProps.getProperty(key);
        }
        
        public String[] getPropertyKeys() {
            return (String[])((Hashtable)this.serviceProps).keySet().toArray(new String[0]);
        }
        
        public Bundle getBundle() {
            return this.bundle;
        }
        
        public Bundle[] getUsingBundles() {
            return null;
        }
    }

    static final class ChannelBundle implements Bundle
    {
        private Hashtable header;
        
        public ChannelBundle(final Properties properties) {
            this.header = (Hashtable)properties.clone();
        }
        
        public int getState() {
            return 32;
        }
        
        public void start() throws BundleException {
        }
        
        public void stop() throws BundleException {
        }
        
        public void update() throws BundleException {
        }
        
        public void update(final InputStream inputStream) throws BundleException {
        }
        
        public void uninstall() throws BundleException {
        }
        
        public Dictionary getHeaders() {
            return this.header;
        }
        
        public long getBundleId() {
            return -1L;
        }
        
        public String getLocation() {
            return null;
        }
        
        public ServiceReference[] getRegisteredServices() {
            return null;
        }
        
        public ServiceReference[] getServicesInUse() {
            return null;
        }
        
        public boolean hasPermission(final Object o) {
            return false;
        }
        
        public URL getResource(final String s) {
            return null;
        }
    }
    
}
