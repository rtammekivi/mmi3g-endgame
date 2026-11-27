// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view.combi;

import de.audi.atip.hmi.combi.CombiConnector;
import org.osgi.framework.ServiceReference;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.atip.hmi.HMITerminal;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.atip.base.Framework;
import org.osgi.framework.BundleContext;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import de.audi.atip.base.AbstractActivator;

public class WidgetsActivatorCombi extends AbstractActivator implements ServiceTrackerCustomizer
{
    private ServiceTracker combiConnectorServiceTracker;
    
    public void start(final BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.combiConnectorServiceTracker = new ServiceTracker(this.getBundleContext(), CombiConnector.class.getName(), this);
        this.combiConnectorServiceTracker.open();
        this.registerTerminals();
        CombiUtil.setLogChannel(Framework.getLogChannel("Fw.Widgets.Combi"));
    }
    
    protected void registerTerminals() {
        HMITerminalImpl hmiTerminalImpl;
        if (Framework.isWindows()) {
            hmiTerminalImpl = new HMITerminalImplClusterWin(1, 0, 0);
        }
        else {
            hmiTerminalImpl = new HMITerminalImplClusterQNX(1, 0, 0);
        }
        HMITerminalRegistry.registerTerminal(1, "Classic", hmiTerminalImpl);
        HMITerminalRegistry.registerTerminal(1, "Evolution", hmiTerminalImpl);
        HMITerminalRegistry.registerTerminal(1, "Basic", hmiTerminalImpl);
    }
    
    public Object addingService(final ServiceReference serviceReference) {
        final CombiConnector combiConnector = (CombiConnector)this.getBundleContext().getService(serviceReference);
        CombiScreen.setCombiConnector(combiConnector);
        return combiConnector;
    }
    
    public void modifiedService(final ServiceReference serviceReference, final Object o) {
    }
    
    public void removedService(final ServiceReference serviceReference, final Object o) {
        if (o instanceof CombiConnector) {
            this.getBundleContext().ungetService(serviceReference);
        }
    }
}
