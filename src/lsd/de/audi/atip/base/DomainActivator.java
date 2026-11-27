/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.base;

import de.audi.atip.base.DomainHandler;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import java.util.Dictionary;
import java.util.Hashtable;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.startup.DSIStartup;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Filter;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class DomainActivator {
    DomainHandler domainHandler;
    BundleContext bundleContext;
    ServiceTracker tracker;
    ServiceRegistration sRegDSIStartup;
    LogChannel log;
    private Object syncDomain = new Object();
    private boolean domainAvailable = false;

    public void start(BundleContext bundleContext) throws Exception {
        this.bundleContext = bundleContext;
        this.log = Framework.getLogChannel("Fw.Domain");
        this.domainHandler = new DomainHandler(this.log);
        Hashtable hashtable = new Hashtable();
        hashtable.put("DEVICE_NAME", (org.dsi.ifc.startup.DSIStartupListener.class).getName());
        hashtable.put("DEVICE_INSTANCE", new Integer(0));
        this.sRegDSIStartup = bundleContext.registerService((org.dsi.ifc.base.DSIListener.class).getName(), (Object)this.domainHandler, (Dictionary)hashtable);
        this.initTracker();
        Framework.getJDSIAdmin().startDSIService((org.dsi.ifc.startup.DSIStartup.class).getName(), 0);
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.sRegDSIStartup != null) {
            this.sRegDSIStartup.unregister();
            this.sRegDSIStartup = null;
        }
    }

    void setNotification(short[] sArray) {
        if (this.domainHandler.getDSI() != null) {
            try {
                for (int i = 0; i < sArray.length; ++i) {
                    this.log.log(1000000, 2031815, (long)sArray[i]);
                }
                this.domainHandler.getDSI().setNotification(sArray, (DSIListener)this.domainHandler);
            }
            catch (DSIFatalException dSIFatalException) {
                this.log.log(10000, 2031816, (Object)sArray, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.log.log(1000, 2031816, (Object)sArray, (Throwable)dSINonFatalException);
            }
        }
    }

    void clearNotification(short[] sArray) {
        if (this.domainHandler.getDSI() != null) {
            try {
                for (int i = 0; i < sArray.length; ++i) {
                    this.log.log(1000000, 2031817, (long)sArray[i]);
                }
                this.domainHandler.getDSI().clearNotification(sArray, (DSIListener)this.domainHandler);
            }
            catch (DSIFatalException dSIFatalException) {
                this.log.log(10000, 2031818, (Object)sArray, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.log.log(10000, 2031818, (Object)sArray, (Throwable)dSINonFatalException);
            }
        }
    }

    protected void initTracker() {
        Filter filter = null;
        try {
            filter = this.bundleContext.createFilter("(&(objectClass=org.dsi.ifc.startup.*) (!(objectClass=*Listener)))");
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            invalidSyntaxException.printStackTrace();
        }
        this.tracker = new ServiceTracker(this.bundleContext, filter, new ServiceTrackerCustomizer(){
            Object deviceName;

            public Object addingService(ServiceReference serviceReference) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                Object object = DomainActivator.this.bundleContext.getService(serviceReference);
                if (this.deviceName.equals((org.dsi.ifc.startup.DSIStartup.class).getName())) {
                    DomainActivator.this.domainHandler.initDSI((DSIStartup)object);
                    DomainActivator.this.setNotification(new short[]{2, 3, 4, 5, 6, 7, 8, 10, 11});
                    DomainActivator.this.domainIsAvailable();
                }
                return object;
            }

            public void modifiedService(ServiceReference serviceReference, Object object) {
            }

            public void removedService(ServiceReference serviceReference, Object object) {
                this.deviceName = serviceReference.getProperty("DEVICE_NAME");
                DomainActivator.this.bundleContext.ungetService(serviceReference);
                if (object == DomainActivator.this.domainHandler.getDSI()) {
                    DomainActivator.this.domainHandler.initDSI(null);
                }
            }
        });
        this.tracker.open();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void domainIsAvailable() {
        synchronized (this.syncDomain) {
            this.domainAvailable = true;
            this.syncDomain.notifyAll();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void waitForDSIStartup() {
        this.log.log(1000000, 2031819);
        synchronized (this.syncDomain) {
            if (!this.domainAvailable) {
                this.log.log(1000000, 2031820);
                try {
                    this.syncDomain.wait(5000L);
                }
                catch (InterruptedException interruptedException) {
                    Thread.interrupted();
                }
            }
        }
        if (this.domainAvailable) {
            this.log.log(1000000, 2031821);
        } else {
            this.log.log(1000, 2031822);
        }
    }

}

