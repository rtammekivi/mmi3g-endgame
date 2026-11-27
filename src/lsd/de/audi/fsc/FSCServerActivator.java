/*
 * Decompiled with CFR 0.152.
 */
package de.audi.fsc;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.fsc.FSCServer;
import org.osgi.framework.BundleContext;

public class FSCServerActivator
extends AbstractFrameworkActivator {
    private static Thread t;
    private static FSCServer fscServer;

    public FSCServerActivator() {
        super("FSCServer");
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("Before Activator.");
        fscServer = new FSCServer();
        t = new Thread(fscServer);
        t.start();
        this.logTimestamp("After Activator.");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        System.out.println("In Stop method...");
        if (fscServer != null) {
            System.out.println("FSCServer is NOT null...");
            fscServer.close();
            System.out.println("FSCServer is now interrupted...");
        }
        super.stop(bundleContext);
    }

    public Object getServiceInstance() {
        return fscServer;
    }
}

