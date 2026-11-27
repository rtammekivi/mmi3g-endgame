// 
// Decompiled by Procyon v0.6.0
// 

package de.dreisoft.lsd.benchmark.mmi3g;

import de.dreisoft.lsd.ServiceInfo;
import org.osgi.framework.ServiceReference;
import java.util.Iterator;
import java.util.Set;
import de.dreisoft.lsd.ServiceRegistry;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceRegistration;
import java.util.Dictionary;
import java.util.Hashtable;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.Filter;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import org.osgi.util.tracker.ServiceTracker;

public class BasicBenchmarkSuite extends MMI3gBenchmarkSuite
{
    private BasicBenchmarkSuite() {
        super("MMI3g Basic Suite");
    }
    
    public static BasicBenchmarkSuite getInstance() {
        return Suite.instance;
    }
    
    public void runTests() {
        System.out.println("run " + super.name + " tests");
        if (MMI3gBenchmarkSuite.bundle != null) {
            final BundleContext context = MMI3gBenchmarkSuite.bundle.getContext();
            final ServiceRegistry serviceRegistry = LSDFramework.getServiceRegistry();
            final Set serviceInterfaces = serviceRegistry.getServiceInterfaces();
            this.setCountTag(10, serviceRegistry.getObservers("*").size(), "*");
            final Iterator iterator = serviceInterfaces.iterator();
            while (iterator.hasNext()) {
                final String s = (String)iterator.next();
                this.setCountTag(9, serviceRegistry.getServiceInfos(s).size(), s);
                this.setCountTag(10, serviceRegistry.getObservers(s).size(), s);
            }
            final int n = 1 * MMI3gBenchmarkSuite.SAMPLE_MULTIPLIER;
            System.out.println("benchmark " + n + " simple trackers");
            final ServiceTracker[] array = new ServiceTracker[n];
            final String s2 = "mx simple DSIListener tracker";
            this.setStartTag(6, n, s2);
            for (int i = 0; i < n; ++i) {
                array[i] = new ServiceTracker(context, "org.dsi.ifc.base.DSIListener", new DummyServiceTrackerCustomizer(s2 + " no" + i, false));
            }
            this.setEndTag(6, n, s2);
            this.setStartTag(7, n, s2);
            for (int j = 0; j < n; ++j) {
                array[j].open();
            }
            this.setEndTag(7, n, s2);
            for (int k = 0; k < n; ++k) {
                array[k].close();
            }
            final int n2 = 10 * MMI3gBenchmarkSuite.SAMPLE_MULTIPLIER;
            System.out.println("benchmark " + n2 + " filter");
            final Filter[] array2 = new Filter[n2];
            final String s3 = "(& (objectClass = org.dsi.ifc.*.DSIListener) (DEVICE_NAME = *))";
            this.setStartTag(4, n2, s3);
            for (int l = 0; l < n2; ++l) {
                try {
                    array2[l] = context.createFilter(s3);
                }
                catch (final InvalidSyntaxException ex) {
                    ex.printStackTrace();
                }
            }
            this.setEndTag(4, n2, s3);
            final Hashtable hashtable = new Hashtable();
            hashtable.put("objectClass", new String[] { "org.dsi.ifc.base.DSIListener" });
            hashtable.put("DEVICE_NAME", "org.dsi.ifc.mediaplayer.DSIMediaPlayerListener");
            this.setStartTag(5, n2, s3);
            for (int n3 = 0; n3 < n2; ++n3) {
                array2[n3].match(hashtable);
            }
            this.setEndTag(5, n2, s3);
            final ServiceTracker[] array3 = new ServiceTracker[25];
            for (int n4 = 0; n4 < 25; ++n4) {
                (array3[n4] = new ServiceTracker(context, BenchmarkTestService.class.getName(), new DummyServiceTrackerCustomizer("tracker no" + n4, false))).open();
            }
            final int n5 = 1 * MMI3gBenchmarkSuite.SAMPLE_MULTIPLIER;
            System.out.println("benchmark " + n5 + " service registrations");
            final ServiceRegistration[] array4 = new ServiceRegistration[n5];
            this.setStartTag(2, n5);
            for (int n6 = 0; n6 < n5; ++n6) {
                array4[n6] = context.registerService(BenchmarkTestService.class.getName(), new BenchmarkTestService(), null);
            }
            this.setEndTag(2, n5);
            this.setStartTag(3, n5);
            for (int n7 = 0; n7 < n5; ++n7) {
                array4[n7].unregister();
            }
            this.setEndTag(3, n5);
            for (int n8 = 0; n8 < 25; ++n8) {
                array3[n8].close();
            }
        }
    }
    
    private static class Suite
    {
        public static BasicBenchmarkSuite instance;
        
        static {
            Suite.instance = new BasicBenchmarkSuite();
        }
    }
    
    private class DummyServiceTrackerCustomizer implements ServiceTrackerCustomizer
    {
        private final String name;
        private final boolean setTags;
        
        public DummyServiceTrackerCustomizer(final String name, final boolean setTags) {
            this.name = name;
            this.setTags = setTags;
        }
        
        public Object addingService(final ServiceReference serviceReference) {
            final ServiceInfo serviceInfo = (ServiceInfo)serviceReference;
            serviceInfo.getServiceInterfaces();
            final long serviceID = serviceInfo.getServiceID();
            if (this.setTags) {
                BasicBenchmarkSuite.this.setTag(8, this.name + ": service s" + serviceID + " added");
            }
            return null;
        }
        
        public void modifiedService(final ServiceReference serviceReference, final Object o) {
        }
        
        public void removedService(final ServiceReference serviceReference, final Object o) {
        }
    }
}
