/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tools.profiling;

import de.audi.tghu.log.LogEntryImpl;
import de.audi.tghu.tools.profiling.ProfilingSink;
import de.audi.tghu.tools.profiling.SlogSink;
import de.audi.tghu.tools.profiling.TraceClientLogSink;
import de.audi.tghu.tools.profiling.TraceSink;
import java.util.HashMap;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceRegistration;

public class Activator
implements BundleActivator {
    private static ServiceRegistration profReg;
    private static ServiceRegistration traceReg;
    private static ServiceRegistration hbReg;
    private static ServiceRegistration slogReg;
    private static TraceSink traceSink;
    private static SlogSink slogSink;
    private static ProfilingSink profSink;
    private static TraceClientLogSink hbSink;
    private static BundleContext bc;
    private static final int[] logLevelValues;

    public void start(BundleContext bundleContext) throws Exception {
        bc = bundleContext;
        if (System.getProperty("NoTraceClient") == null) {
            hbSink = new TraceClientLogSink();
            hbReg = bc.registerService((de.audi.atip.log.LogSink.class).getName(), (Object)hbSink, null);
        }
        if (System.getProperty("os.name").indexOf("QNX") >= 0) {
            slogSink = new SlogSink();
        }
        if (System.getProperty("os.name").indexOf("QNX") >= 0) {
            if (System.getProperty("Prof") != null) {
                profSink = new ProfilingSink();
                profSink.setConfiguration(this.decodeLogConfig(System.getProperty("KLOG")));
            }
            if (System.getProperty("Trace") != null) {
                traceSink = new TraceSink();
                traceReg = bc.registerService((de.audi.atip.log.LogSink.class).getName(), (Object)traceSink, null);
            }
        }
        if (profSink != null) {
            try {
                Activator.profSink.adapter.createKernelUserEvent("3Soft Bundle Start");
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            profReg = bc.registerService((de.audi.atip.log.LogSink.class).getName(), (Object)profSink, null);
        }
        if (slogSink != null) {
            slogSink.writeLog(new LogEntryImpl("Profiling", 1000000, "Java_StartUpMgr :: 3Soft Bundle Start", null, null, null, null, 0L, 0L, 0L, 0, null, null));
            slogSink.setConfiguration(this.decodeLogConfig(System.getProperty("SLOG")));
            slogReg = bc.registerService((de.audi.atip.log.LogSink.class).getName(), (Object)slogSink, null);
        }
    }

    public void stop(BundleContext bundleContext) throws Exception {
        Activator.unregisterProfSink();
        Activator.unregisterTraceSink();
        Activator.unregisterSlogSink();
        Activator.unregisterTraceClientSink();
    }

    static void unregisterTraceSink() {
        if (traceSink != null) {
            traceSink.closeTraceFile();
        }
        if (traceReg != null) {
            traceReg.unregister();
            traceReg = null;
        }
        traceSink = null;
    }

    static void unregisterTraceClientSink() {
        if (hbReg != null) {
            hbReg.unregister();
            hbReg = null;
        }
        hbSink = null;
    }

    static void unregisterSlogSink() {
        if (slogReg != null) {
            slogReg.unregister();
            slogReg = null;
        }
        slogSink = null;
    }

    static void unregisterProfSink() {
        if (profReg != null) {
            profReg.unregister();
            profReg = null;
        }
        profSink = null;
    }

    private HashMap decodeLogConfig(String string) {
        HashMap hashMap = new HashMap();
        if (string != null) {
            int n = 0;
            boolean bl = true;
            int n2 = 0;
            int n3;
            int n4;
            String string2;
            try {
                while (bl) {
                    n3 = string.indexOf("=", n2);
                    if (n3 == -1) {
                        bl = false;
                        break;
                    }
                    n4 = string.indexOf(",", n3);
                    string2 = string.substring(n2, n3);
                    if (n4 != -1) {
                        n = Integer.parseInt(string.substring(n3 + 1, n4));
                    } else {
                        n = Integer.parseInt(string.substring(n3 + 1));
                        bl = false;
                    }
                    if (n >= 0 && n < logLevelValues.length) {
                        n = logLevelValues[n];
                        hashMap.put(string2, new Integer(n));
                        n2 = n4 + 1;
                        n4 = 0;
                    }
                }
            }
            catch (NumberFormatException numberFormatException) {
                numberFormatException.printStackTrace();
            }
        }
        return hashMap;
    }

    static {
        logLevelValues = new int[]{0, 1000, 10000, 100000, 1000000, 10000000, 100000000};
    }
}

