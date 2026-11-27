/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.base;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.StartupManager;
import de.audi.atip.start.PhasedStartup;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;

public abstract class AbstractAppActivator
extends AbstractActivator
implements PhasedStartup {
    private ServiceReference regStartupManager = null;
    private int state = 0;
    private StartupManager startupManager = null;

    protected AbstractAppActivator() {
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.regStartupManager = bundleContext.getServiceReference((de.audi.atip.base.StartupManager.class).getName());
        if (this.regStartupManager != null) {
            this.startupManager = (StartupManager)bundleContext.getService(this.regStartupManager);
            this.startupManager.registerPhasedStartupHandler(this);
        } else {
            System.out.println("StartupManager not found!");
        }
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.regStartupManager != null) {
            bundleContext.ungetService(this.regStartupManager);
            this.regStartupManager = null;
            this.startupManager = null;
        }
        super.stop(bundleContext);
    }

    public int getState() {
        return this.state;
    }

    void setState(int n) {
        this.state = n;
    }

    public void startAudio() {
        this.setState(1);
    }

    public void startFull() {
        this.setState(3);
    }

    public void startLastmode() {
        this.setState(2);
    }

}

