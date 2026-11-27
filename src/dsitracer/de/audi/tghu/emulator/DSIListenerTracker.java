// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.emulator;

import org.dsi.ifc.base.DSIListener;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.BundleContext;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class DSIListenerTracker implements ServiceTrackerCustomizer
{
    private String deviceName;
    private int instanceId;
    private BundleContext context;
    private DSIBaseAdapter serviceAdapter;
    
    public DSIListenerTracker(final DSIBaseAdapter serviceAdapter, final BundleContext context, final String deviceName, final int instanceId) {
        this.deviceName = deviceName;
        this.instanceId = instanceId;
        this.context = context;
        this.serviceAdapter = serviceAdapter;
    }
    
    private boolean isTrackingReference(final ServiceReference serviceReference) {
        final Object property = serviceReference.getProperty("DEVICE_NAME");
        final Object property2 = serviceReference.getProperty("DEVICE_INSTANCE");
        if (property != null && property2 != null && this.deviceName.equals(property) && property2 instanceof Integer) {
            if (((Integer)property2).intValue() == this.instanceId) {
                return true;
            }
            try {
                int n = Integer.parseInt((String)property2);
                if (n == this.instanceId) {
                    return true;
                }
            }
            catch (final Exception ex) {}
        }
        return false;
    }
    
    public Object addingService(final ServiceReference serviceReference) {
        if (this.isTrackingReference(serviceReference)) {
            final DSIListener dsiListener = (DSIListener)this.context.getService(serviceReference);
            this.serviceAdapter.addDSIListener(dsiListener);
            return dsiListener;
        }
        return null;
    }
    
    public void modifiedService(final ServiceReference serviceReference, final Object o) {
    }
    
    public void removedService(final ServiceReference serviceReference, final Object o) {
        if (this.isTrackingReference(serviceReference)) {
            this.serviceAdapter.removeDSIListener((DSIListener)o);
            this.context.ungetService(serviceReference);
        }
    }
}
