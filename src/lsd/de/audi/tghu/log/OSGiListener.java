/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.log;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.log.LogServImpl;
import org.osgi.framework.BundleEvent;
import org.osgi.framework.BundleListener;
import org.osgi.framework.FrameworkEvent;
import org.osgi.framework.FrameworkListener;
import org.osgi.framework.ServiceEvent;
import org.osgi.framework.ServiceListener;
import org.osgi.framework.ServiceReference;
import org.osgi.service.log.LogService;

public class OSGiListener
implements ServiceListener,
FrameworkListener,
BundleListener,
LogService {
    private LogChannel logCh = LogServImpl.getInstance().getLogChannel("Fw.OSGI");

    public void bundleChanged(BundleEvent bundleEvent) {
        String string;
        switch (bundleEvent.getType()) {
            case 1: {
                string = "INSTALLED";
                break;
            }
            case 2: {
                string = "STARTED";
                break;
            }
            case 4: {
                string = "STOPPED";
                break;
            }
            case 16: {
                string = "UNINSTALLED";
                break;
            }
            case 8: {
                string = "UPDATED";
                break;
            }
            default: {
                string = "unknown bundle event";
            }
        }
        this.log(3, bundleEvent.getBundle().toString() + ": " + string);
    }

    public void frameworkEvent(FrameworkEvent frameworkEvent) {
        String string;
        switch (frameworkEvent.getType()) {
            case 1: {
                string = "FRAMEWORK: STARTED";
                break;
            }
            case 8: {
                string = "FRAMEWORK: STARTLEVEL CHANGED";
                break;
            }
            case 4: {
                string = "FRAMEWORK: PACKAGES REFRESHED";
                break;
            }
            case 2: {
                string = "FRAMEWORK: ERROR";
                this.log(1, frameworkEvent.getBundle().toString() + ": " + string, frameworkEvent.getThrowable());
                return;
            }
            default: {
                string = "unknown framework event";
            }
        }
        this.log(3, frameworkEvent.getBundle().toString() + ": " + string);
    }

    public void log(int n, String string) {
        this.logCh.log(this.convertOSGiLogLevel(n), string);
    }

    public void log(int n, String string, Throwable throwable) {
        this.logCh.log(this.convertOSGiLogLevel(n), string, throwable);
    }

    public void log(ServiceReference serviceReference, int n, String string) {
        this.logCh.log(this.convertOSGiLogLevel(n), 2032629, (Object)serviceReference.getBundle(), (Object)string);
    }

    public void log(ServiceReference serviceReference, int n, String string, Throwable throwable) {
        this.logCh.log(this.convertOSGiLogLevel(n), 2032629, (Object)serviceReference.getBundle(), (Object)string, throwable);
    }

    public void serviceChanged(ServiceEvent serviceEvent) {
        String string;
        switch (serviceEvent.getType()) {
            case 2: {
                string = "MODIFIED";
                break;
            }
            case 1: {
                string = "REGISTERED";
                break;
            }
            case 4: {
                string = "UNREGISTERING";
                break;
            }
            default: {
                string = "unknown service event";
            }
        }
        this.log(serviceEvent.getServiceReference(), 3, string);
    }

    private int convertOSGiLogLevel(int n) {
        switch (n) {
            case 1: {
                return 10000;
            }
            case 2: {
                return 100000;
            }
            case 3: {
                return 1000000;
            }
            case 4: {
                return 10000000;
            }
        }
        return 100000000;
    }
}

