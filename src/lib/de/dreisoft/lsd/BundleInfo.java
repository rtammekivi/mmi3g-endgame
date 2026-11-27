// 
// Decompiled by Procyon v0.6.0
// 

package de.dreisoft.lsd;

import org.osgi.framework.Filter;
import java.io.File;
import java.util.List;
import org.osgi.framework.ServiceRegistration;
import org.osgi.framework.FrameworkListener;
import org.osgi.framework.BundleListener;
import org.osgi.framework.InvalidSyntaxException;
import org.osgi.framework.ServiceListener;
import java.net.URL;
import org.osgi.framework.ServiceReference;
import java.io.InputStream;
import org.osgi.framework.BundleException;
import org.osgi.framework.BundleActivator;
import java.util.Dictionary;
import java.util.ArrayList;
import org.osgi.framework.BundleContext;
import org.osgi.framework.Bundle;

public class BundleInfo implements Bundle, BundleContext
{
    private final ArrayList registeredServices;
    private final ArrayList servicesInUse;
    private final Dictionary headers;
    private final String activator;
    private final String name;
    private final int id;
    private BundleActivator bundleActivator;
    private int state;
    
    public BundleInfo(final int id, final Dictionary headers) {
        this.registeredServices = new ArrayList();
        this.servicesInUse = new ArrayList();
        this.state = 4;
        this.id = id;
        this.headers = headers;
        this.name = (String)headers.get("Bundle-Name");
        this.activator = (String)headers.get("Bundle-Activator");
    }
    
    public void addService(final ServiceInfo serviceInfo) {
        this.registeredServices.add(serviceInfo);
    }
    
    public void removeService(final ServiceInfo serviceInfo) {
        this.registeredServices.remove(serviceInfo);
    }
    
    public int getState() {
        return this.state;
    }
    
    public void start() throws BundleException {
        this.state = 8;
        try {
            this.bundleActivator = (BundleActivator)Class.forName(this.activator).newInstance();
        }
        catch (final ClassNotFoundException ex) {
            this.state = 4;
            throw new BundleException("Bundle " + this.name + " (" + this.id + ") activator not found", ex);
        }
        catch (final InstantiationException ex2) {
            this.state = 4;
            throw new BundleException("Bundle " + this.name + " (" + this.id + ") activator invalid", ex2);
        }
        catch (final IllegalAccessException ex3) {
            this.state = 4;
            throw new BundleException("Bundle " + this.name + " (" + this.id + ") activator invalid", ex3);
        }
        catch (final Exception ex4) {
            this.state = 4;
            throw new BundleException("Bundle " + this.name + " (" + this.id + ") unexpected exception loading activator", ex4);
        }
        try {
            this.bundleActivator.start(this);
        }
        catch (final Exception ex5) {
            this.bundleActivator = null;
            this.state = 4;
            throw new BundleException("[bundle " + this.id + "] exception starting bundle", ex5);
        }
        this.state = 32;
    }
    
    public void stop() throws BundleException {
        if (this.bundleActivator == null) {
            this.state = 4;
            return;
        }
        this.state = 16;
        try {
            this.bundleActivator.stop(this);
        }
        catch (final Exception ex) {
            throw new BundleException("[bundle " + this.id + "] exception stopping bundle", ex);
        }
        finally {
            this.bundleActivator = null;
            this.state = 4;
        }
    }
    
    public void update() throws BundleException {
        System.err.println("Bundle#update() not supported!");
    }
    
    public void update(final InputStream inputStream) throws BundleException {
        System.err.println("Bundle#update(InputStream) not supported!");
    }
    
    public void uninstall() throws BundleException {
        System.err.println("Bundle#uninstall() not supported!");
    }
    
    public Dictionary getHeaders() {
        return this.headers;
    }
    
    public long getBundleId() {
        return this.id;
    }
    
    public String getBundleName() {
        return this.name;
    }
    
    public String getLocation() {
        return this.id + "-" + this.name;
    }
    
    public ServiceReference[] getRegisteredServices() {
        final ServiceReference[] array = new ServiceReference[this.registeredServices.size()];
        this.registeredServices.toArray(array);
        return array;
    }
    
    public synchronized ServiceReference[] getServicesInUse() {
        final ServiceReference[] array = new ServiceReference[this.servicesInUse.size()];
        this.servicesInUse.toArray(array);
        return array;
    }
    
    public boolean hasPermission(final Object o) {
        return true;
    }
    
    public URL getResource(final String s) {
        return ClassLoader.getSystemResource(s);
    }
    
    public String getProperty(final String s) {
        return (String)this.headers.get(s);
    }
    
    public Bundle getBundle() {
        return this;
    }
    
    public Bundle installBundle(final String s) throws BundleException {
        throw new UnsupportedOperationException("BundleContext#installBundle(String) not supported!");
    }
    
    public Bundle installBundle(final String s, final InputStream inputStream) throws BundleException {
        throw new UnsupportedOperationException("BundleContext#installBundle(String, InputStream) not supported!");
    }
    
    public Bundle getBundle(final long n) {
        if (n < 2147483647L) {
            return BundleRegistry.getInstance().getBundle((int)n);
        }
        return null;
    }
    
    public Bundle[] getBundles() {
        return BundleRegistry.getInstance().getBundles();
    }
    
    public void addServiceListener(final ServiceListener serviceListener, final String s) throws InvalidSyntaxException {
        System.err.println("BundleContext#addServiceListener(ServiceListener, String) in future version");
    }
    
    public void addServiceListener(final ServiceListener serviceListener) {
        ServiceRegistry.getInstance().addServiceListener(serviceListener);
    }
    
    public void removeServiceListener(final ServiceListener serviceListener) {
        ServiceRegistry.getInstance().removeServiceListener(serviceListener);
    }
    
    public void addBundleListener(final BundleListener bundleListener) {
        throw new UnsupportedOperationException("BundleContext#addBundleListener(BundleListener) not supported!");
    }
    
    public void removeBundleListener(final BundleListener bundleListener) {
        throw new UnsupportedOperationException("BundleContext#removeBundleListener(BundleListener) not supported!");
    }
    
    public void addFrameworkListener(final FrameworkListener frameworkListener) {
        System.err.println("BundleContext#addFrameworkListener(FrameworkListener) not supported!");
    }
    
    public void removeFrameworkListener(final FrameworkListener frameworkListener) {
        throw new UnsupportedOperationException("BundleContext#removeFrameworkListener(FrameworkListener) not supported!");
    }
    
    public ServiceRegistration registerService(final String[] array, final Object o, final Dictionary dictionary) {
        return ServiceDelegator.getServiceInfo(this, array, o, dictionary);
    }
    
    public ServiceRegistration registerService(final String s, final Object o, final Dictionary dictionary) {
        return ServiceDelegator.getServiceInfo(this, s, o, dictionary);
    }
    
    public ServiceReference[] getServiceReferences(String s, final String s2) throws InvalidSyntaxException {
        if (s == null) {
            s = "*";
        }
        List list;
        if (s2 != null) {
            final ServiceFilter serviceFilter = new ServiceFilter(s2);
            list = ServiceRegistry.getInstance().getServiceInfos(s);
            for (int i = list.size() - 1; i >= 0; --i) {
                if (!serviceFilter.match((ServiceReference)list.get(i))) {
                    list.remove(i);
                }
            }
        }
        else {
            list = ServiceRegistry.getInstance().getServiceInfos(s);
        }
        ServiceInfo[] array = new ServiceInfo[list.size()];
        if (!list.isEmpty()) {
            array = (ServiceInfo[])list.toArray(array);
        }
        return array;
    }
    
    public ServiceReference getServiceReference(final String s) {
        return ServiceRegistry.getInstance().getServiceInfo(s);
    }
    
    public synchronized Object getService(final ServiceReference serviceReference) {
        this.servicesInUse.add(serviceReference);
        return ((ServiceInfo)serviceReference).getService();
    }
    
    public synchronized boolean ungetService(final ServiceReference serviceReference) {
        this.servicesInUse.remove(serviceReference);
        return true;
    }
    
    public File getDataFile(final String s) {
        return null;
    }
    
    public Filter createFilter(final String s) throws InvalidSyntaxException {
        return new ServiceFilter(s);
    }
    
    public String toString() {
        final StringBuffer sb = new StringBuffer();
        sb.append("[" + this.id + "] ");
        sb.append(this.name);
        switch (this.state) {
            case 32: {
                sb.append(" (ACTIVE)");
                break;
            }
            case 2: {
                sb.append(" (INSTALLED)");
                break;
            }
            case 4: {
                sb.append(" (RESOLVED)");
                break;
            }
            case 8: {
                sb.append(" (STARTING)");
                break;
            }
            case 16: {
                sb.append(" (STOPPING)");
                break;
            }
            case 1: {
                sb.append(" (UNINSTALLED)");
                break;
            }
            default: {
                sb.append(" (Unknown " + this.state + ")");
                break;
            }
        }
        sb.append(" (" + this.activator + ")");
        final int size = this.registeredServices.size();
        final int size2 = this.servicesInUse.size();
        sb.append("\n     Registered Services (" + size + "):");
        if (size == 0) {
            sb.append(" NONE");
        }
        for (int i = 0; i < size; ++i) {
            sb.append('\n');
            sb.append("          -> ");
            sb.append(this.registeredServices.get(i));
        }
        sb.append("\n     Services in use (" + size2 + "):");
        if (size2 == 0) {
            sb.append(" NONE");
        }
        for (int j = 0; j < size2; ++j) {
            sb.append('\n');
            sb.append("          -> ");
            sb.append(this.servicesInUse.get(j));
        }
        sb.append('\n');
        return sb.toString();
    }
    
    public boolean equals(final Object o) {
        return o != null && o instanceof BundleInfo && ((BundleInfo)o).getBundleId() == this.id;
    }
}
