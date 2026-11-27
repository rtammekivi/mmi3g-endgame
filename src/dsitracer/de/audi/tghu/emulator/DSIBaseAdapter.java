/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIBase
 *  org.dsi.ifc.base.DSIListener
 *  org.osgi.framework.BundleContext
 *  org.osgi.util.tracker.ServiceTracker
 */
package de.audi.tghu.emulator;

import de.audi.tghu.emulator.ISimulationController;
import java.util.Dictionary;
import java.util.Enumeration;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIListener;
import org.osgi.framework.BundleContext;
import org.osgi.util.tracker.ServiceTracker;

public interface DSIBaseAdapter {
    public void configure(int var1, DSIBase var2, Dictionary var3) throws Exception;

    public Object getConfigProperty(String var1);

    public int getInstanceId();

    public String getDeviceName();

    public boolean hasFilteredService();

    public Enumeration getDSIListener(Class var1);

    public boolean addDSIListener(DSIListener var1);

    public boolean removeDSIListener(DSIListener var1);

    public ServiceTracker getServiceTracker(BundleContext var1);

    public void addController(ISimulationController var1);

    public void removeController(ISimulationController var1);

    public void invokeSendMethod(String var1, Object[] var2) throws Exception;
}

