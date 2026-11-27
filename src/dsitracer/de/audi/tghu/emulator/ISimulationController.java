/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.osgi.framework.BundleContext
 */
package de.audi.tghu.emulator;

import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import java.util.Dictionary;
import org.osgi.framework.BundleContext;

public interface ISimulationController {
    public static final int INSTALLED = 2;
    public static final int RESOLVED = 4;
    public static final int ACTIVE = 32;

    public void configureController(IExtensionPointRegistry var1, Dictionary var2) throws Exception;

    public void asyncExec(Runnable var1);

    public int getState();

    public void start(BundleContext var1) throws Exception;

    public void stop(BundleContext var1) throws Exception;
}

