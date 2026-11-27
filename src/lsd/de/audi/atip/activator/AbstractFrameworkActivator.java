/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.activator;

import de.audi.atip.log.LogChannel;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;

public abstract class AbstractFrameworkActivator
implements BundleActivator {
    protected static final String LOG_CH_BENCHMARK = "Ext.Benchmark";
    protected static LogChannel logChBenchmark;
    protected BundleContext bc;
    protected final String bundleName;
    private boolean lastmodecalled = false;
    private boolean active = false;

    public AbstractFrameworkActivator(String string) {
        this.bundleName = string;
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        this.bc = bundleContext;
        if (this.lastmodecalled && logChBenchmark != null) {
            logChBenchmark.log(10000, 0x1E0001, (Object)this.bundleName);
        }
        this.lastmodecalled = true;
        this.logTimestamp("Before LastMode-Activator");
    }

    public void start(BundleContext bundleContext) throws Exception {
        if (!this.lastmodecalled) {
            this.startLastMode(this.bc);
        }
        this.logTimestamp("Before Activator");
        if (this.active && logChBenchmark != null) {
            logChBenchmark.log(10000, 1966082, (Object)this.bundleName);
        }
        this.active = true;
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.bc = null;
        this.lastmodecalled = false;
        this.active = false;
        this.logTimestamp("Shutdown done.");
    }

    public abstract Object getServiceInstance();

    public void logTimestamp(String string) {
        if (logChBenchmark != null) {
            logChBenchmark.log(1000000, 1966083, (Object)this.bundleName, (Object)string, System.currentTimeMillis());
        }
    }
}

