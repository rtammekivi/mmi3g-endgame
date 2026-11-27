// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.extension;

import de.audi.tghu.dsitrace.TraceServerLog;
import org.osgi.framework.ServiceReference;
import de.audi.tghu.emulator.PlayerRunnable;
import org.osgi.framework.BundleContext;
import org.dsi.ifc.base.DSIListener;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIBase;
import java.net.URLClassLoader;
import java.net.URL;
import java.util.Map;
import de.audi.tghu.emulator.ISimulationController;
import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import de.audi.tghu.dsitrace.ITraceExtensionPoint;
import java.util.Properties;
import de.audi.tghu.emulator.DSIListenerAdapter;
import de.audi.tghu.emulator.DSIBaseAdapter;
import org.osgi.util.tracker.ServiceTracker;
import de.audi.tghu.dsitrace.ILifecycleOwner;
import de.audi.tghu.dsitrace.IRunnableExtension;

public class EmulatorExtension implements IRunnableExtension, ILifecycleOwner
{
    private ServiceTracker tracker;
    private ClassLoader loader;
    private String fDSIBaseAdapterClass;
    private String fDSIListenerAdapterClass;
    private String fPlayerRunnableClass;
    private String fSimulationControllerClass;
    private DSIBaseAdapter fBaseAdapter;
    private DSIListenerAdapter fListenerAdapter;
    private Properties fExtensionProperties;
    private ITraceExtensionPoint fTraceEP;
    private IExtensionPointRegistry fExReg;
    private ISimulationController fSimuCtrl;
    
    public void start(final IExtensionPointRegistry fExReg, final Properties t) throws Exception {
        log("[EmulatorExtension] IRunnableExtension.start");
        this.fExReg = fExReg;
        this.fExtensionProperties = new Properties();
        this.fExtensionProperties.putAll(t);
        final String property = t.getProperty("lib");
        if (property == null || property.length() == 0) {
            this.loader = ClassLoader.getSystemClassLoader();
        }
        else {
            final URL[] urls = new URL[] { new URL("file", "", property) };
            this.loader = URLClassLoader.newInstance(urls);
        }
        this.fDSIBaseAdapterClass = t.getProperty("DSIBaseAdapter");
        this.fDSIListenerAdapterClass = t.getProperty("DSIListenerAdapter");
        if (this.fDSIBaseAdapterClass == null || this.fDSIBaseAdapterClass.length() == 0) {
            this.fDSIBaseAdapterClass = null;
        }
        if (this.fDSIListenerAdapterClass == null || this.fDSIListenerAdapterClass.length() == 0) {
            this.fDSIListenerAdapterClass = null;
        }
        if (this.fDSIBaseAdapterClass != null && this.fDSIListenerAdapterClass != null) {
            String s = "Both Adapter defined. Please use only one.";
            logWarning(s, null);
            throw new IllegalArgumentException(s);
        }
        if (this.fDSIBaseAdapterClass == null && this.fDSIListenerAdapterClass == null) {
            String s2 = "No Adapter defined.";
            logWarning(s2, null);
            throw new IllegalArgumentException(s2);
        }
        this.fPlayerRunnableClass = t.getProperty("PlayerRunnable");
        if (this.fPlayerRunnableClass == null || this.fPlayerRunnableClass.length() == 0) {
            this.fPlayerRunnableClass = null;
        }
        this.fSimulationControllerClass = t.getProperty("SimulationController");
        if (this.fSimulationControllerClass == null || this.fSimulationControllerClass.length() == 0) {
            this.fSimulationControllerClass = null;
        }
        this.fTraceEP = (ITraceExtensionPoint)fExReg.getExtensionPoint(ITraceExtensionPoint.class);
        if (this.fTraceEP == null) {
            throw new IllegalArgumentException("No ITraceExtensionPoint");
        }
    }
    
    public void stop(final IExtensionPointRegistry extensionPointRegistry) throws Exception {
        log("[EmulatorExtension] IRunnableExtension.stop");
    }
    
    public DSIBase getFilterService(final int n, final DSIBase dsiBase) {
        log("[EmulatorExtension] getFilterService");
        try {
            final Class loadClass = this.loader.loadClass(this.fDSIBaseAdapterClass);
            if (DSIBaseAdapter.class.isAssignableFrom(loadClass)) {
                final DSIBaseAdapter fBaseAdapter = (DSIBaseAdapter)loadClass.newInstance();
                fBaseAdapter.configure(n, dsiBase, this.fExtensionProperties);
                this.fTraceEP.registerAdapter(fBaseAdapter.getDeviceName(), fBaseAdapter);
                this.fBaseAdapter = fBaseAdapter;
                return (DSIBase)this.fBaseAdapter;
            }
        }
        catch (final Exception ex) {
            logWarning("EmulatorExtension: failed to load DSIBaseAdapter, using orginal service.", ex);
            this.fBaseAdapter = null;
        }
        return null;
    }
    
    public DSIListener getFilterListener(final DSIListener dsiListener) {
        log("[EmulatorExtension] getFilterListener");
        try {
            final Class loadClass = this.loader.loadClass(this.fDSIListenerAdapterClass);
            if (DSIListenerAdapter.class.isAssignableFrom(loadClass)) {
                final DSIListenerAdapter fListenerAdapter = (DSIListenerAdapter)loadClass.newInstance();
                fListenerAdapter.configure(dsiListener, this.fExtensionProperties);
                this.fTraceEP.registerAdapter(fListenerAdapter.getDeviceName(), fListenerAdapter);
                this.fListenerAdapter = fListenerAdapter;
                return (DSIListener)this.fListenerAdapter;
            }
        }
        catch (final Exception ex) {
            logWarning("EmulatorExtension: failed to load DSIListenerAdapter, using orginal service.", ex);
            this.fListenerAdapter = null;
        }
        return null;
    }
    
    public void start(final BundleContext bundleContext) throws Exception {
        log("[EmulatorExtension] ILifecycleOwner.start");
        if (this.fBaseAdapter != null) {
            this.tracker = this.fBaseAdapter.getServiceTracker(bundleContext);
            if (this.tracker != null) {
                this.tracker.open();
            }
            if (this.fPlayerRunnableClass != null) {
                try {
                    final Class loadClass = this.loader.loadClass(this.fPlayerRunnableClass);
                    if (PlayerRunnable.class.isAssignableFrom(loadClass)) {
                        final PlayerRunnable task = (PlayerRunnable)loadClass.newInstance();
                        task.setAdapter(this.fBaseAdapter);
                        final Thread thread = new Thread(task);
                        thread.start();
                    }
                }
                catch (final Exception ex) {
                    throw new RuntimeException("EmulatorExtension: PlayerRunnable can not be started.");
                }
            }
            if (this.fSimulationControllerClass != null) {
                try {
                    final Class loadClass2 = this.loader.loadClass(this.fSimulationControllerClass);
                    if (ISimulationController.class.isAssignableFrom(loadClass2)) {
                        final ISimulationController fSimuCtrl = (ISimulationController)loadClass2.newInstance();
                        log("EmulatorExtension: configureController '" + this.fSimulationControllerClass + "'");
                        fSimuCtrl.configureController(this.fExReg, this.fExtensionProperties);
                        fSimuCtrl.start(bundleContext);
                        this.fSimuCtrl = fSimuCtrl;
                    }
                }
                catch (final Exception ex2) {
                    final String string = "EmulatorExtension: SimulationController '" + this.fSimulationControllerClass + "' can not be started.";
                    logWarning(string, ex2);
                    throw new RuntimeException(string);
                }
            }
        }
        if (this.fListenerAdapter != null) {
            this.tracker = this.fListenerAdapter.getServiceTracker(bundleContext);
            if (this.tracker != null) {
                this.tracker.open();
            }
            if (this.fSimulationControllerClass != null) {
                try {
                    final Class loadClass3 = this.loader.loadClass(this.fSimulationControllerClass);
                    if (ISimulationController.class.isAssignableFrom(loadClass3)) {
                        final ISimulationController fSimuCtrl2 = (ISimulationController)loadClass3.newInstance();
                        log("EmulatorExtension: configureController '" + this.fSimulationControllerClass + "'");
                        fSimuCtrl2.configureController(this.fExReg, this.fExtensionProperties);
                        fSimuCtrl2.start(bundleContext);
                        this.fSimuCtrl = fSimuCtrl2;
                    }
                }
                catch (final Exception ex3) {
                    throw new RuntimeException("EmulatorExtension: SimulationController can not be started.");
                }
            }
        }
    }
    
    public void stop(final BundleContext bundleContext) throws Exception {
        log("[EmulatorExtension] ILifecycleOwner.stop");
        closeTracker(bundleContext, this.tracker);
        if (this.fSimuCtrl != null) {
            this.fSimuCtrl.stop(bundleContext);
        }
    }
    
    public static void closeTracker(final BundleContext bundleContext, final ServiceTracker serviceTracker) {
        if (serviceTracker != null) {
            final ServiceReference[] serviceReferences = serviceTracker.getServiceReferences();
            if (serviceReferences != null) {
                for (int i = 0; i < serviceReferences.length; ++i) {
                    try {
                        bundleContext.ungetService(serviceReferences[i]);
                    }
                    catch (final IllegalStateException ex) {}
                }
            }
            serviceTracker.close();
        }
    }
    
    static void log(final String s) {
        TraceServerLog.debug(s);
    }
    
    static void logWarning(final String s, final Throwable t) {
        TraceServerLog.warn(s, t);
    }
    
    public String getExtensionDetails() {
        final StringBuffer sb = new StringBuffer();
        if (this.fDSIBaseAdapterClass != null) {
            sb.append("DSIBaseAdapter=" + this.fDSIBaseAdapterClass);
        }
        if (this.fDSIListenerAdapterClass != null) {
            sb.append("DSIListenerAdapter=" + this.fDSIListenerAdapterClass);
        }
        if (this.fPlayerRunnableClass != null) {
            sb.append(";PlayerRunnable=" + this.fPlayerRunnableClass);
        }
        if (this.fSimulationControllerClass != null) {
            sb.append(";SimulationController=" + this.fSimulationControllerClass);
        }
        return sb.toString();
    }
}
