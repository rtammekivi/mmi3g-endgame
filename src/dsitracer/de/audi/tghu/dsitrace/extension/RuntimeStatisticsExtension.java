// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.extension;

import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.TraceAppenderLogService;
import java.util.Properties;
import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import org.osgi.framework.ServiceReference;
import org.osgi.service.log.LogService;
import de.audi.tghu.dsitrace.IRunnableExtension;

public class RuntimeStatisticsExtension implements IRunnableExtension
{
    private static final String PROP_UPDATE_DELAY = "updateDelay";
    private static final String PROP_PROFILER = "profiler";
    private static final Runtime RUNTIME;
    private LogService fLog;
    private ServiceReference fLogChannel;
    private int fUpdateDelayMillis;
    private boolean fStartProfiler;
    private static final String PROFILER = "org.cougaar.profiler.servlet.ProfilerHTTPServer";
    
    public RuntimeStatisticsExtension() {
        this.fUpdateDelayMillis = 0;
        this.fStartProfiler = false;
    }
    
    public void start(final IExtensionPointRegistry extensionPointRegistry, final Properties properties) throws Exception {
        final LogService fLog = (LogService)extensionPointRegistry.getExtensionPoint(LogService.class);
        if (fLog != null && fLog instanceof TraceAppenderLogService) {
            this.fLogChannel = TraceAppenderLogService.newLogChannelServiceReference("rtstats");
            if (this.fLogChannel != null) {
                this.fLog = fLog;
            }
        }
        this.fStartProfiler = toBoolean(properties.getProperty("profiler"), false);
        if (this.fStartProfiler) {
            this.startProfiler();
        }
        final int int1 = toInt(properties.getProperty("updateDelay"), 0);
        if (int1 > 0) {
            this.fUpdateDelayMillis = int1 * 1000;
        }
        if (this.fUpdateDelayMillis > 0) {
            this.log(3, "activate VM RuntimeStats");
            final Thread thread = new Thread(new Runnable() {
                public void run() {
                    while (true) {
                        try {
                            Thread.sleep(RuntimeStatisticsExtension.this.fUpdateDelayMillis);
                        }
                        catch (final InterruptedException ex) {}
                        RuntimeStatisticsExtension.this.updateStats();
                    }
                }
            });
            thread.start();
        }
    }
    
    public void stop(final IExtensionPointRegistry extensionPointRegistry) throws Exception {
        this.fLog = null;
        this.fLogChannel = null;
    }
    
    protected void updateStats() {
        final char[] value = new char[50];
        int n = 0;
        n += addHexString(System.currentTimeMillis(), value, n);
        value[n] = ':';
        n++;
        n += addHexString(this.totalMemory(), value, n);
        value[n] = ':';
        n++;
        n += addHexString(this.freeMemory(), value, n);
        this.log(3, new String(value, 0, n));
    }
    
    public final long usedMemory() {
        return RuntimeStatisticsExtension.RUNTIME.totalMemory() - RuntimeStatisticsExtension.RUNTIME.freeMemory();
    }
    
    public final long totalMemory() {
        return RuntimeStatisticsExtension.RUNTIME.totalMemory();
    }
    
    public final long freeMemory() {
        return RuntimeStatisticsExtension.RUNTIME.freeMemory();
    }
    
    public void log(final int n, final String s) {
        if (this.fLog != null) {
            this.fLog.log(this.fLogChannel, n, s);
        }
    }
    
    public void log(final int n, final String s, final Throwable t) {
        if (this.fLog != null) {
            this.fLog.log(this.fLogChannel, n, s, t);
        }
    }
    
    static int toInt(final String s, final int n) {
        if (s != null) {
            final String trim = s.trim();
            try {
                return Integer.valueOf(trim).intValue();
            }
            catch (final NumberFormatException ex) {
                TraceServerLog.error("[" + trim + "] is not in proper int form.");
                ex.printStackTrace();
            }
        }
        return n;
    }
    
    static boolean toBoolean(final String s, final boolean b) {
        if (s == null) {
            return b;
        }
        final String trim = s.trim();
        if ("true".equalsIgnoreCase(trim)) {
            return true;
        }
        if ("false".equalsIgnoreCase(trim)) {
            return false;
        }
        return b;
    }
    
    public static int addHexString(long n, final char[] array, final int n2) {
        int i = 1;
        long n3 = n;
        if (n < 0L) {
            i = 16;
        }
        else {
            while ((n3 >>= 4) != 0L) {
                ++i;
            }
        }
        final int n4 = i;
        do {
            int n5 = (int)(n & 0xFL);
            if (n5 > 9) {
                n5 = n5 - 10 + 97;
            }
            else {
                n5 += 48;
            }
            array[n2 + --i] = (char)n5;
            n >>= 4;
        } while (i > 0);
        return n4;
    }
    
    private void startProfiler() {
        try {
            final Class forName = Class.forName("org.cougaar.profiler.servlet.ProfilerHTTPServer");
            if (forName != null) {
                final Object instance = forName.newInstance();
                if (instance != null) {
                    this.log(3, "Profiler started");
                }
            }
        }
        catch (final Exception ex) {
            this.log(3, "No Profiler available");
        }
    }
    
    static {
        RUNTIME = Runtime.getRuntime();
    }
}
