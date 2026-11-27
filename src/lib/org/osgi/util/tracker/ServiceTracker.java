/*
 * Decompiled with CFR 0.152.
 */
package org.osgi.util.tracker;

import de.dreisoft.lsd.BundleInfo;
import de.dreisoft.lsd.LSDWatchdog;
import de.dreisoft.lsd.ServiceFilter;
import de.dreisoft.lsd.ServiceInfo;
import de.dreisoft.lsd.ServiceObserver;
import de.dreisoft.lsd.ServiceRegistry;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Vector;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.ServiceReference;
import org.osgi.service.log.LogService;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class ServiceTracker
implements ServiceTrackerCustomizer {
    private static final boolean DEBUG = false;
    private static final LSDWatchdog watchdog = new LSDWatchdog("Tracker");
    private AlarmHandler alarmHandler = new AlarmHandler();
    protected final BundleContext context;
    private Tracked tracked;
    private ServiceTrackerCustomizer customizer;
    private String[] svcInterfaces;
    private ServiceFilter svcFilter;

    public ServiceTracker(BundleContext bundleContext, ServiceReference serviceReference, ServiceTrackerCustomizer serviceTrackerCustomizer) {
        throw new UnsupportedOperationException("ServiceTracker constructor with service reference not supported");
    }

    public ServiceTracker(BundleContext bundleContext, String string, ServiceTrackerCustomizer serviceTrackerCustomizer) {
        if (string == null) {
            throw new NullPointerException("no class specified");
        }
        this.context = bundleContext;
        this.customizer = serviceTrackerCustomizer == null ? this : serviceTrackerCustomizer;
        this.svcInterfaces = new String[]{string};
    }

    public ServiceTracker(BundleContext bundleContext, Filter filter, ServiceTrackerCustomizer serviceTrackerCustomizer) {
        if (filter == null) {
            throw new NullPointerException("no filter specified");
        }
        this.context = bundleContext;
        this.customizer = serviceTrackerCustomizer == null ? this : serviceTrackerCustomizer;
        try {
            this.svcFilter = (ServiceFilter)filter;
        }
        catch (ClassCastException classCastException) {
            throw new IllegalArgumentException("Filter must be created by BundleContext.createFilter(String)");
        }
        this.svcInterfaces = this.svcFilter.getServiceInterfaces();
        if (this.svcFilter.isServiceInterfaceList()) {
            this.svcFilter = null;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public synchronized void open() {
        if (this.tracked == null) {
            Tracked tracked = this.tracked = new Tracked();
            synchronized (tracked) {
                LSDFramework.getServiceRegistry().addObserver(this.tracked);
            }
        }
    }

    public synchronized void close() {
        if (this.tracked != null) {
            this.tracked.close();
            Tracked tracked = this.tracked;
            this.tracked = null;
            LSDFramework.getServiceRegistry().removeObserver(tracked);
        }
    }

    public Object addingService(ServiceReference serviceReference) {
        return this.context.getService(serviceReference);
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        this.context.ungetService(serviceReference);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     * Enabled aggressive block sorting
     * Enabled unnecessary exception pruning
     * Enabled aggressive exception aggregation
     * Converted monitor instructions to comments
     * Lifted jumps to return sites
     */
    public Object waitForService(long l) throws InterruptedException {
        if (l < 0L) {
            throw new IllegalArgumentException("timeout value is negative");
        }
        Object object = this.getService();
        do {
            if (object != null) return object;
            Tracked tracked = this.tracked;
            if (tracked == null) {
                return null;
            }
            synchronized (tracked) {
                if (tracked.size() == 0) {
                    tracked.wait(l);
                }
            }
            object = this.getService();
        } while (l <= 0L);
        return object;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public ServiceReference[] getServiceReferences() {
        Tracked tracked = this.tracked;
        if (tracked == null) {
            return null;
        }
        Tracked tracked2 = tracked;
        synchronized (tracked) {
            int n = tracked.size();
            if (n == 0) {
                // ** MonitorExit[var2_2] (shouldn't be in output)
                return null;
            }
            ServiceReference[] serviceReferenceArray = new ServiceReference[n];
            Enumeration enumeration = tracked.keys();
            for (int i = 0; i < n; ++i) {
                serviceReferenceArray[i] = (ServiceReference)enumeration.nextElement();
            }
            // ** MonitorExit[var2_2] (shouldn't be in output)
            return serviceReferenceArray;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Object[] getServices() {
        Tracked tracked = this.tracked;
        if (tracked == null) {
            return null;
        }
        Tracked tracked2 = tracked;
        synchronized (tracked) {
            int n = tracked.size();
            if (n == 0) {
                // ** MonitorExit[var2_2] (shouldn't be in output)
                return null;
            }
            Object[] objectArray = new Object[n];
            Enumeration enumeration = tracked.elements();
            for (int i = 0; i < n; ++i) {
                objectArray[i] = enumeration.nextElement();
            }
            // ** MonitorExit[var2_2] (shouldn't be in output)
            return objectArray;
        }
    }

    public ServiceReference getServiceReference() {
        int n;
        ServiceReference[] serviceReferenceArray = this.getServiceReferences();
        int n2 = n = serviceReferenceArray == null ? 0 : serviceReferenceArray.length;
        if (n > 0) {
            int n3 = 0;
            if (n > 1) {
                int n4;
                int[] nArray = new int[n];
                int n5 = 0;
                int n6 = Integer.MIN_VALUE;
                for (int i = 0; i < n; ++i) {
                    Object object = serviceReferenceArray[i].getProperty("service.ranking");
                    nArray[i] = n4 = object instanceof Integer ? ((Integer)object).intValue() : 0;
                    if (n4 > n6) {
                        n3 = i;
                        n6 = n4;
                        n5 = 1;
                        continue;
                    }
                    if (n4 != n6) continue;
                    ++n5;
                }
                if (n5 > 1) {
                    long l = Long.MAX_VALUE;
                    for (n4 = 0; n4 < n; ++n4) {
                        long l2;
                        if (nArray[n4] != n6 || (l2 = ((Long)serviceReferenceArray[n4].getProperty("service.id")).longValue()) >= l) continue;
                        n3 = n4;
                        l = l2;
                    }
                }
            }
            return serviceReferenceArray[n3];
        }
        return null;
    }

    public Object getService(ServiceReference serviceReference) {
        Tracked tracked = this.tracked;
        if (tracked == null) {
            return null;
        }
        return tracked.get(serviceReference);
    }

    public Object getService() {
        ServiceReference serviceReference = this.getServiceReference();
        if (serviceReference != null) {
            return this.getService(serviceReference);
        }
        return null;
    }

    public void remove(ServiceReference serviceReference) {
        Tracked tracked = this.tracked;
        if (tracked == null) {
            return;
        }
        try {
            tracked.untrack(serviceReference);
        }
        catch (Exception exception) {
            StringBuffer stringBuffer = new StringBuffer(64);
            stringBuffer.append("exception removing service from ServiceTrackerCustomizer of bundle ");
            stringBuffer.append(((BundleInfo)this.context).getBundleId());
            stringBuffer.append(" '").append(((BundleInfo)this.context).getHeaders().get("Bundle-Name")).append("' ");
            LSDFramework.getLogService().log(serviceReference, 1, stringBuffer.toString(), exception);
        }
    }

    public int size() {
        Tracked tracked = this.tracked;
        if (tracked == null) {
            return 0;
        }
        return tracked.size();
    }

    public int getTrackingCount() {
        Tracked tracked = this.tracked;
        if (tracked == null) {
            return -1;
        }
        return tracked.getTrackingCount();
    }

    static {
        new Thread(watchdog).start();
    }

    private class Tracked
    extends Hashtable
    implements ServiceObserver {
        private Vector adding = new Vector(10, 10);
        private boolean closed = false;
        private int trackingCount = 0;

        protected Tracked() {
        }

        protected void close() {
            this.closed = true;
        }

        protected int getTrackingCount() {
            return this.trackingCount;
        }

        public String[] getObservedClasses() {
            return ServiceTracker.this.svcInterfaces;
        }

        public boolean addingService(ServiceInfo serviceInfo) {
            if (this.closed) {
                return false;
            }
            if (ServiceTracker.this.svcFilter != null && !ServiceTracker.this.svcFilter.match(serviceInfo)) {
                return false;
            }
            try {
                return this.track(serviceInfo);
            }
            catch (Exception exception) {
                StringBuffer stringBuffer = new StringBuffer(64);
                stringBuffer.append("exception adding service to ServiceTrackerCustomizer of bundle ");
                stringBuffer.append(((BundleInfo)ServiceTracker.this.context).getBundleId());
                stringBuffer.append(" '").append(((BundleInfo)ServiceTracker.this.context).getHeaders().get("Bundle-Name")).append("' ");
                LSDFramework.getLogService().log(serviceInfo, 1, stringBuffer.toString(), exception);
                return false;
            }
        }

        public void removedService(ServiceInfo serviceInfo) {
            if (ServiceTracker.this.svcFilter != null && !ServiceTracker.this.svcFilter.match(serviceInfo)) {
                return;
            }
            try {
                this.untrack(serviceInfo);
            }
            catch (Exception exception) {
                StringBuffer stringBuffer = new StringBuffer(64);
                stringBuffer.append("exception removing service from ServiceTrackerCustomizer of bundle ");
                stringBuffer.append(((BundleInfo)ServiceTracker.this.context).getBundleId());
                stringBuffer.append(" '").append(((BundleInfo)ServiceTracker.this.context).getHeaders().get("Bundle-Name")).append("' ");
                LSDFramework.getLogService().log(serviceInfo, 1, stringBuffer.toString(), exception);
            }
        }

        protected boolean track(ServiceReference serviceReference) throws Exception {
            Object object = this.get(serviceReference);
            if (object != null) {
                ServiceTracker.this.alarmHandler.setTrackedService(serviceReference);
                watchdog.setAlarm(2000L, "call of modifiedService timed out", ServiceTracker.this.alarmHandler);
                ServiceTracker.this.customizer.modifiedService(serviceReference, object);
                watchdog.cancelAlarm();
                return true;
            }
            synchronized (this) {
                if (this.adding.indexOf(serviceReference, 0) != -1) {
                    return false;
                }
                this.adding.addElement(serviceReference);
            }
            boolean bl2 = false;
            boolean bl = true;
            try {
                ServiceTracker.this.alarmHandler.setTrackedService(serviceReference);
                watchdog.setAlarm(2000L, "call of addingService timed out", ServiceTracker.this.alarmHandler);
                object = ServiceTracker.this.customizer.addingService(serviceReference);
                watchdog.cancelAlarm();
            }
            finally {
                synchronized (this) {
                    if (this.adding.removeElement(serviceReference)) {
                        if (object != null) {
                            this.put(serviceReference, object);
                            ++this.trackingCount;
                            this.notifyAll();
                        } else {
                            bl = false;
                        }
                    } else {
                        bl2 = true;
                    }
                }
            }
            if (bl2) {
                ServiceTracker.this.alarmHandler.setTrackedService(serviceReference);
                watchdog.setAlarm(2000L, "call of removedService timed out", ServiceTracker.this.alarmHandler);
                ServiceTracker.this.customizer.removedService(serviceReference, object);
                watchdog.cancelAlarm();
            }
            return bl;
        }

        protected void untrack(ServiceReference serviceReference) throws Exception {
            Object object;
            synchronized (this) {
                if (this.adding.removeElement(serviceReference)) {
                    return;
                }
                object = this.remove(serviceReference);
                if (object == null) {
                    return;
                }
                ++this.trackingCount;
            }
            ServiceTracker.this.alarmHandler.setTrackedService(serviceReference);
            watchdog.setAlarm(2000L, "call of removedService timed out", ServiceTracker.this.alarmHandler);
            ServiceTracker.this.customizer.removedService(serviceReference, object);
            watchdog.cancelAlarm();
        }

        public int hashCode() {
            return super.hashCode();
        }
    }

    private class AlarmHandler
    implements Runnable {
        ServiceInfo svcInfo = null;

        private AlarmHandler() {
        }

        public void setTrackedService(ServiceReference serviceReference) {
            this.svcInfo = (ServiceInfo)serviceReference;
        }

        public void run() {
            long l = this.svcInfo.getServiceID();
            String[] stringArray = this.svcInfo.getServiceInterfaces();
            BundleInfo bundleInfo = (BundleInfo)this.svcInfo.getBundle();
            long l2 = bundleInfo.getBundleId();
            String string = bundleInfo.getBundleName();
            long l3 = ((BundleInfo)ServiceTracker.this.context).getBundleId();
            String string2 = ((BundleInfo)ServiceTracker.this.context).getBundleName();
            System.err.println("bundle " + string2 + " (" + l3 + ") tracked service (" + l + ") of bundle " + string + " (" + l2 + ")");
            for (int i = 0; i < stringArray.length; ++i) {
                System.err.print("  ");
                System.err.print(stringArray[i]);
            }
        }
    }

    private static class LSDFramework
    extends de.dreisoft.lsd.LSDFramework {
        private LSDFramework() {
        }

        public static ServiceRegistry getServiceRegistry() {
            return de.dreisoft.lsd.LSDFramework.serviceRegistry;
        }

        public static LogService getLogService() {
            return de.dreisoft.lsd.LSDFramework.logService;
        }
    }
}

