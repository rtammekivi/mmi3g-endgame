/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.osgi.framework.BundleContext
 *  org.osgi.util.tracker.ServiceTracker
 */
package de.audi.tghu.emulator;

import de.audi.tghu.emulator.ISimulationController;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.osgi.framework.BundleContext;
import org.osgi.util.tracker.ServiceTracker;

public interface DSIListenerAdapter {
    public void configure(DSIListener var1, Dictionary var2) throws Exception;

    public Object getConfigProperty(String var1);

    public String getDeviceName();

    public boolean hasFilteredService();

    public ServiceTracker getServiceTracker(BundleContext var1);

    public void addController(ISimulationController var1);

    public void removeController(ISimulationController var1);
}

