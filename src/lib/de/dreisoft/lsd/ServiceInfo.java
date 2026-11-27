// 
// Decompiled by Procyon v0.6.0
// 

package de.dreisoft.lsd;

import org.osgi.framework.Bundle;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Dictionary;
import org.osgi.framework.ServiceRegistration;
import org.osgi.framework.ServiceReference;

public class ServiceInfo implements ServiceReference, ServiceRegistration
{
    private static ServiceRegistry svcRegistry;
    private static long highestSvcID;
    private BundleInfo bdlInfo;
    private long svcID;
    private String[] svcInterfaces;
    private Dictionary svcProperties;
    private Object svcObject;
    private boolean registered;
    
    static void setServiceRegistry(final ServiceRegistry svcRegistry) {
        ServiceInfo.svcRegistry = svcRegistry;
    }
    
    public ServiceInfo(final BundleInfo bundleInfo, final String s, final Object o, final Dictionary dictionary) {
        this(bundleInfo, new String[] { s }, o, dictionary);
    }
    
    public ServiceInfo(final BundleInfo bdlInfo, final String[] svcInterfaces, final Object svcObject, final Dictionary svcProperties) {
        this.registered = false;
        this.bdlInfo = bdlInfo;
        this.svcID = ++ServiceInfo.highestSvcID;
        this.svcInterfaces = svcInterfaces;
        this.svcProperties = svcProperties;
        if (this.svcProperties == null) {
            this.svcProperties = new Hashtable();
        }
        this.svcObject = svcObject;
        this.svcProperties.put("service.id", new Long(this.svcID));
        this.svcProperties.put("objectClass", this.svcInterfaces);
        if (this.bdlInfo != null) {
            this.bdlInfo.addService(this);
        }
        ServiceInfo.svcRegistry.registerService(this);
        this.registered = true;
    }
    
    public long getServiceID() {
        return this.svcID;
    }
    
    public Object getService() {
        return this.svcObject;
    }
    
    public String[] getServiceInterfaces() {
        return this.svcInterfaces;
    }
    
    public Dictionary getProperties() {
        return this.svcProperties;
    }
    
    public String[] getPropertyKeys() {
        final String[] array = new String[this.svcProperties.size()];
        final Enumeration keys = this.svcProperties.keys();
        int n = 0;
        while (keys.hasMoreElements()) {
            array[n] = (String)keys.nextElement();
            ++n;
        }
        return array;
    }
    
    public Object getProperty(final String s) {
        return this.svcProperties.get(s);
    }
    
    public Bundle getBundle() {
        return this.bdlInfo;
    }
    
    public Bundle[] getUsingBundles() {
        throw new UnsupportedOperationException("ServiceReference.getUsingBundles is not supported");
    }
    
    public ServiceReference getReference() {
        return this;
    }
    
    public void setProperties(final Dictionary dictionary) {
        throw new UnsupportedOperationException("ServiceRegistration.setProperties is not supported");
    }
    
    public void unregister() {
        if (!this.registered) {
            throw new IllegalStateException("service already unregistered");
        }
        if (this.bdlInfo != null) {
            this.bdlInfo.removeService(this);
        }
        ServiceInfo.svcRegistry.unregisterService(this);
        this.registered = false;
        this.svcObject = null;
    }
    
    public String toString() {
        final StringBuffer sb = new StringBuffer();
        sb.append("[").append(this.svcID).append("] ");
        sb.append(this.svcObject.getClass().getName());
        sb.append("( ");
        for (int i = 0; i < this.svcInterfaces.length; ++i) {
            if (i > 0) {
                sb.append(", ");
            }
            sb.append("Interface=");
            sb.append(this.svcInterfaces[i]);
        }
        final Enumeration keys = this.svcProperties.keys();
        while (keys.hasMoreElements()) {
            final String s = (String)keys.nextElement();
            if (!s.equals("objectClass")) {
                sb.append(" | ");
                sb.append(s).append("=").append(this.svcProperties.get(s));
            }
        }
        sb.append(" )");
        return sb.toString();
    }
    
    public int hashCode() {
        return super.hashCode();
    }
    
    static {
        ServiceInfo.highestSvcID = -1L;
    }
}
