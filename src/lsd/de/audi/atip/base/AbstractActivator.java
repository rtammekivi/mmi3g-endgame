/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.base;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import java.io.InputStream;
import java.util.Dictionary;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;

public abstract class AbstractActivator
implements BundleActivator {
    private static final String MNFST_HDR_BUNDLE_NAME = "Bundle-Name";
    private static final String LOG_CH_BENCHMARK = "Ext.Benchmark";
    private LogChannel logChBenchmark;
    protected LogChannelFactory logChannelFactory;
    protected BundleContext bundleContext;
    protected String bundleName;

    protected ClassLoader getResourceClassLoader() {
        return this.getClass().getClassLoader() != null ? this.getClass().getClassLoader() : ClassLoader.getSystemClassLoader();
    }

    protected void initLogMessages(int n) {
        this.logTimestamp("initLogMessages( " + this.getName() + " )");
        InputStream inputStream = this.getResourceClassLoader().getResourceAsStream("resources/" + this.getName() + "/message.data");
        if (inputStream != null) {
            Framework.getMessageFactory().initLogMessagesFromData(inputStream, n, "resources/" + this.getName() + "/message.data");
        } else {
            InputStream inputStream2 = this.getResourceClassLoader().getResourceAsStream("resources/" + this.getName() + "/message.properties");
            if (inputStream2 != null) {
                Framework.getMessageFactory().initLogMessagesFromProperties(inputStream2, n);
            }
        }
        this.logTimestamp("initLogMessages( " + this.getName() + " ) done!");
        Framework.getLogChannel("Fw.Log.Main").log(1000000, n << 16);
    }

    public void start(BundleContext bundleContext) throws Exception {
        this.bundleContext = bundleContext;
        this.logChannelFactory = Framework.getLogChannelFactory();
        this.logChBenchmark = Framework.getLogChannel(LOG_CH_BENCHMARK);
        Dictionary dictionary = this.bundleContext.getBundle().getHeaders();
        this.bundleName = (String)dictionary.get(MNFST_HDR_BUNDLE_NAME);
    }

    public void stop(BundleContext bundleContext) throws Exception {
        this.logChannelFactory = null;
        this.logChBenchmark = null;
        this.bundleContext = null;
        this.bundleName = null;
    }

    public BundleContext getBundleContext() {
        return this.bundleContext;
    }

    public LogChannelFactory getLogChannelFactory() {
        return Framework.getLogChannelFactory();
    }

    public void logTimestamp(String string) {
        long l = System.currentTimeMillis();
        if (this.logChBenchmark != null) {
            this.logChBenchmark.log(1000000, 2031770, (Object)this.bundleName, (Object)string, l);
        }
    }

    public String getName() {
        return this.bundleName;
    }
}

