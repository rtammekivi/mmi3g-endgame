/*
 * Decompiled with CFR 0.152.
 */
package de.dreisoft.lsd.benchmark.mmi3g;

import de.dreisoft.lsd.ServiceInfo;
import de.dreisoft.lsd.benchmark.mmi3g.MMI3gBenchmarkSuite;
import java.util.Dictionary;
import java.util.Hashtable;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class FilterBenchmarkSuite
extends MMI3gBenchmarkSuite {
    private FilterBenchmarkSuite() {
        super("MMI3g Filter Suite");
    }

    public static FilterBenchmarkSuite getInstance() {
        return Suite.instance;
    }

    public void runTests() {
        System.out.println("run " + this.name + " tests");
        if (MMI3gBenchmarkSuite.bundle != null) {
            int n;
            BundleContext bundleContext = MMI3gBenchmarkSuite.bundle.getContext();
            Filter filter = null;
            Filter[] filterArray = null;
            int n2 = 10 * MMI3gBenchmarkSuite.SAMPLE_MULTIPLIER;
            System.out.println("benchmark " + n2 + " filter");
            filterArray = new Filter[n2];
            String string = "(& (objectClass = org.dsi.ifc.base.DSIListener) (|(DEVICE_NAME = org.dsi.ifc.mediaplayer.DSIMediaPlayerListener)  (DEVICE_NAME = org.dsi.ifc.tvtuner.DSITVTunerListener)  (DEVICE_NAME = org.dsi.ifc.amfmtuner.DSIAmFmTunerListener)  (DEVICE_NAME = org.dsi.ifc.audiomanagement.DSIAudioManagementListener)  (DEVICE_NAME = org.dsi.ifc.sound.DSISoundListener)))";
            this.setStartTag(4, n2, string);
            for (int i = 0; i < n2; ++i) {
                try {
                    filterArray[i] = bundleContext.createFilter(string);
                    continue;
                }
                catch (InvalidSyntaxException invalidSyntaxException) {
                    invalidSyntaxException.printStackTrace();
                }
            }
            this.setEndTag(4, n2, string);
            Hashtable hashtable = new Hashtable();
            ((Dictionary)hashtable).put("objectClass", new String[]{"org.dsi.ifc.base.DSIListener"});
            ((Dictionary)hashtable).put("DEVICE_NAME", "org.dsi.ifc.mediaplayer.DSIMediaPlayerListener");
            this.setStartTag(5, n2, string);
            for (int i = 0; i < n2; ++i) {
                filterArray[i].match(hashtable);
            }
            this.setEndTag(5, n2, string);
            n2 = 1 * MMI3gBenchmarkSuite.SAMPLE_MULTIPLIER;
            System.out.println("benchmark " + n2 + " filtered trackers");
            ServiceTracker[] serviceTrackerArray = new ServiceTracker[n2];
            String string2 = "mx filtered DSIListener tracker";
            string = "(& (objectClass = org.dsi.ifc.base.DSIListener) (|(DEVICE_NAME = org.dsi.ifc.mediaplayer.DSIMediaPlayerListener)  (DEVICE_NAME = org.dsi.ifc.tvtuner.DSITVTunerListener)  (DEVICE_NAME = org.dsi.ifc.amfmtuner.DSIAmFmTunerListener)  (DEVICE_NAME = org.dsi.ifc.audiomanagement.DSIAudioManagementListener)  (DEVICE_NAME = org.dsi.ifc.sound.DSISoundListener)))";
            try {
                filter = bundleContext.createFilter(string);
            }
            catch (InvalidSyntaxException invalidSyntaxException) {
                invalidSyntaxException.printStackTrace();
            }
            this.setStartTag(6, n2, string2);
            for (n = 0; n < n2; ++n) {
                serviceTrackerArray[n] = new ServiceTracker(bundleContext, filter, (ServiceTrackerCustomizer)new DummyServiceTrackerCustomizer(string2 + " no" + n, false));
            }
            this.setEndTag(6, n2, string2);
            this.setStartTag(7, n2, string2);
            for (n = 0; n < n2; ++n) {
                serviceTrackerArray[n].open();
            }
            this.setEndTag(7, n2, string2);
            for (n = 0; n < n2; ++n) {
                serviceTrackerArray[n].close();
            }
        }
    }

    private static class Suite {
        public static FilterBenchmarkSuite instance = new FilterBenchmarkSuite();

        private Suite() {
        }
    }

    private class DummyServiceTrackerCustomizer
    implements ServiceTrackerCustomizer {
        private final String name;
        private final boolean setTags;

        public DummyServiceTrackerCustomizer(String string, boolean bl) {
            this.name = string;
            this.setTags = bl;
        }

        public Object addingService(ServiceReference serviceReference) {
            ServiceInfo serviceInfo = (ServiceInfo)serviceReference;
            serviceInfo.getServiceInterfaces();
            long l = serviceInfo.getServiceID();
            if (this.setTags) {
                FilterBenchmarkSuite.this.setTag(8, this.name + ": service s" + l + " added");
            }
            return null;
        }

        public void modifiedService(ServiceReference serviceReference, Object object) {
        }

        public void removedService(ServiceReference serviceReference, Object object) {
        }
    }
}

