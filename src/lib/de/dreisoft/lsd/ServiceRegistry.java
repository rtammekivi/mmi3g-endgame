// 
// Decompiled by Procyon v0.6.0
// 

package de.dreisoft.lsd;

import java.util.Collection;
import java.util.HashSet;
import java.util.Set;
import java.util.Iterator;
import org.osgi.framework.ServiceListener;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceEvent;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public final class ServiceRegistry
{
    static final String GENERAL_SERVICE = "*";
    private final LSDWatchdog watchdog;
    private final ServiceListenerAlarmHandler svcListenerAlarmHandler;
    private Map svcMap;
    private boolean changingRegistry;
    private List newServices;
    private List obsoleteServices;
    private List newObservers;
    private List obsoleteObservers;
    private List serviceListeners;
    private List newServiceListeners;
    private List obsoleteServiceListeners;
    
    private ServiceRegistry() {
        this.watchdog = new LSDWatchdog("Service Registry");
        this.svcListenerAlarmHandler = new ServiceListenerAlarmHandler();
        this.svcMap = new HashMap();
        this.changingRegistry = false;
        this.newServices = new ArrayList();
        this.obsoleteServices = new ArrayList();
        this.newObservers = new ArrayList();
        this.obsoleteObservers = new ArrayList();
        this.serviceListeners = new ArrayList();
        this.newServiceListeners = new ArrayList();
        this.obsoleteServiceListeners = new ArrayList();
        ServiceInfo.setServiceRegistry(this);
        new Thread(this.watchdog).start();
    }
    
    static ServiceRegistry getInstance() {
        return SingletonHolder.instance;
    }
    
    public void registerService(final ServiceInfo serviceInfo) {
        synchronized (this) {
            if (this.changingRegistry) {
                this.newServices.add(serviceInfo);
                return;
            }
            this.changingRegistry = true;
        }
        this.registerServiceInternal(serviceInfo);
        this.releaseChangeLock();
    }
    
    private void registerServiceInternal(final ServiceInfo serviceInfo) {
        final String[] serviceInterfaces = serviceInfo.getServiceInterfaces();
        for (int i = 0; i < serviceInterfaces.length; ++i) {
            this.getEntry(serviceInterfaces[i]).addService(serviceInfo);
        }
        this.getEntry("*").addService(serviceInfo);
        final ServiceEvent serviceEvent = new ServiceEvent(1, serviceInfo);
        final Iterator iterator = this.serviceListeners.iterator();
        while (iterator.hasNext()) {
            this.notifySvcListener((ServiceListener)iterator.next(), serviceEvent);
        }
    }
    
    public void unregisterService(final ServiceInfo serviceInfo) {
        synchronized (this) {
            if (this.changingRegistry) {
                this.obsoleteServices.add(serviceInfo);
                return;
            }
            this.changingRegistry = true;
        }
        this.unregisterServiceInternal(serviceInfo);
        this.releaseChangeLock();
    }
    
    private void unregisterServiceInternal(final ServiceInfo serviceInfo) {
        final String[] serviceInterfaces = serviceInfo.getServiceInterfaces();
        for (int i = 0; i < serviceInterfaces.length; ++i) {
            this.getEntry(serviceInterfaces[i]).removeService(serviceInfo);
        }
        this.getEntry("*").removeService(serviceInfo);
        final ServiceEvent serviceEvent = new ServiceEvent(4, serviceInfo);
        final Iterator iterator = this.serviceListeners.iterator();
        while (iterator.hasNext()) {
            this.notifySvcListener((ServiceListener)iterator.next(), serviceEvent);
        }
    }
    
    public ServiceInfo getServiceInfo(final String s) {
        synchronized (this.svcMap) {
            if (this.hasEntry(s)) {
                return this.getEntry(s).getRandomService();
            }
        }
        return null;
    }
    
    public List getServiceInfos(final String s) {
        synchronized (this.svcMap) {
            if (this.hasEntry(s)) {
                return this.getEntry(s).getServices();
            }
        }
        return new ArrayList(0);
    }
    
    public Set getServiceInterfaces() {
        final HashSet set;
        synchronized (this.svcMap) {
            set = new HashSet(this.svcMap.keySet());
        }
        set.remove("*");
        return set;
    }
    
    public void addObserver(final ServiceObserver serviceObserver) {
        synchronized (this) {
            if (this.changingRegistry) {
                this.newObservers.add(serviceObserver);
                return;
            }
            this.changingRegistry = true;
        }
        this.addObserverInternal(serviceObserver);
        this.releaseChangeLock();
    }
    
    private void addObserverInternal(final ServiceObserver serviceObserver) {
        final String[] observedClasses = serviceObserver.getObservedClasses();
        if (observedClasses.length == 0) {
            this.getEntry("*").addObserver(serviceObserver);
        }
        else {
            for (int i = 0; i < observedClasses.length; ++i) {
                this.getEntry(observedClasses[i]).addObserver(serviceObserver);
            }
        }
    }
    
    public void removeObserver(final ServiceObserver serviceObserver) {
        synchronized (this) {
            if (this.changingRegistry) {
                this.obsoleteObservers.add(serviceObserver);
                return;
            }
            this.changingRegistry = true;
        }
        this.removeObserverInternal(serviceObserver);
        this.releaseChangeLock();
    }
    
    private void removeObserverInternal(final ServiceObserver serviceObserver) {
        final String[] observedClasses = serviceObserver.getObservedClasses();
        if (observedClasses.length == 0) {
            this.getEntry("*").removeObserver(serviceObserver);
        }
        else {
            for (int i = 0; i < observedClasses.length; ++i) {
                this.getEntry(observedClasses[i]).removeObserver(serviceObserver);
            }
        }
    }
    
    public List getObservers(final String s) {
        synchronized (this.svcMap) {
            if (this.hasEntry(s)) {
                return this.getEntry(s).getObservers();
            }
        }
        return new ArrayList(0);
    }
    
    public void addServiceListener(final ServiceListener serviceListener) {
        synchronized (this) {
            if (this.changingRegistry) {
                this.newServiceListeners.add(serviceListener);
                return;
            }
            this.addServiceListenerInternal(serviceListener);
        }
    }
    
    private void addServiceListenerInternal(final ServiceListener serviceListener) {
        this.serviceListeners.add(serviceListener);
    }
    
    public void removeServiceListener(final ServiceListener serviceListener) {
        synchronized (this) {
            if (this.changingRegistry) {
                this.obsoleteServiceListeners.add(serviceListener);
                return;
            }
            this.removeServiceListenerInernal(serviceListener);
        }
    }
    
    private void removeServiceListenerInernal(final ServiceListener serviceListener) {
        this.serviceListeners.remove(serviceListener);
    }
    
    private void notifySvcListener(final ServiceListener serviceListener, final ServiceEvent serviceEvent) {
        try {
            this.svcListenerAlarmHandler.setData(serviceListener, serviceEvent);
            this.watchdog.setAlarm(2000L, "call of ServiceListener.serviceChanged timed out", this.svcListenerAlarmHandler);
            serviceListener.serviceChanged(serviceEvent);
            this.watchdog.cancelAlarm();
        }
        catch (final Exception ex) {
            final StringBuffer sb = new StringBuffer(64);
            sb.append("exception sending service event (t");
            sb.append(serviceEvent.getType());
            sb.append(") to service listener ");
            sb.append(serviceListener.getClass());
            LSDFramework.logService.log(serviceEvent.getServiceReference(), 1, sb.toString(), ex);
        }
    }
    
    private synchronized boolean hasDelayedChanges() {
        return !this.newServices.isEmpty() || !this.obsoleteServices.isEmpty() || !this.newObservers.isEmpty() || !this.obsoleteObservers.isEmpty() || !this.newServiceListeners.isEmpty() || !this.obsoleteServiceListeners.isEmpty();
    }
    
    private void processDelayedChanges() {
        while (!this.newServices.isEmpty()) {
            final Object o;
            synchronized (this) {
                o = this.newServices.remove(0);
            }
            this.registerServiceInternal((ServiceInfo)o);
        }
        while (!this.obsoleteServices.isEmpty()) {
            final Object o;
            synchronized (this) {
                o = this.obsoleteServices.remove(0);
            }
            this.unregisterServiceInternal((ServiceInfo)o);
        }
        while (!this.newObservers.isEmpty()) {
            final Object o;
            synchronized (this) {
                o = this.newObservers.remove(0);
            }
            this.addObserverInternal((ServiceObserver)o);
        }
        while (!this.obsoleteObservers.isEmpty()) {
            final Object o;
            synchronized (this) {
                o = this.obsoleteObservers.remove(0);
            }
            this.removeObserverInternal((ServiceObserver)o);
        }
        while (!this.newServiceListeners.isEmpty()) {
            synchronized (this) {
                this.addServiceListenerInternal((ServiceListener)this.newServiceListeners.remove(0));
            }
        }
        while (!this.obsoleteServiceListeners.isEmpty()) {
            synchronized (this) {
                this.removeServiceListenerInernal((ServiceListener)this.obsoleteServiceListeners.remove(0));
            }
        }
    }
    
    private void releaseChangeLock() {
        while (this.hasDelayedChanges()) {
            this.processDelayedChanges();
        }
        synchronized (this) {
            this.changingRegistry = false;
        }
    }
    
    private boolean hasEntry(final String s) {
        return this.svcMap.containsKey(s);
    }
    
    private Entry getEntry(final String s) {
        synchronized (this.svcMap) {
            Entry entry = (Entry)this.svcMap.get(s);
            if (entry == null) {
                if (s.equals("*")) {
                    entry = new WildcardEntry();
                }
                else {
                    entry = new Entry(s);
                }
                this.svcMap.put(s, entry);
            }
            return entry;
        }
    }
    
    private static class Entry
    {
        private String svcInterface;
        protected List svcList;
        protected List observerList;
        
        public Entry(final String svcInterface) {
            this.svcList = new ArrayList();
            this.observerList = new ArrayList();
            this.svcInterface = svcInterface;
        }
        
        public synchronized void addService(final ServiceInfo serviceInfo) {
            this.svcList.add(serviceInfo);
            final Iterator iterator = this.observerList.iterator();
            while (iterator.hasNext()) {
                ((ServiceObserver)iterator.next()).addingService(serviceInfo);
            }
        }
        
        public synchronized void removeService(final ServiceInfo serviceInfo) {
            this.svcList.remove(serviceInfo);
            final Iterator iterator = this.observerList.iterator();
            while (iterator.hasNext()) {
                ((ServiceObserver)iterator.next()).removedService(serviceInfo);
            }
        }
        
        public synchronized List getServices() {
            return new ArrayList(this.svcList);
        }
        
        public synchronized ServiceInfo getRandomService() {
            if (this.svcList.isEmpty()) {
                return null;
            }
            return (ServiceInfo)this.svcList.get(0);
        }
        
        public synchronized void addObserver(final ServiceObserver serviceObserver) {
            this.observerList.add(serviceObserver);
            final Iterator iterator = this.svcList.iterator();
            while (iterator.hasNext()) {
                serviceObserver.addingService((ServiceInfo)iterator.next());
            }
        }
        
        public synchronized void removeObserver(final ServiceObserver serviceObserver) {
            this.observerList.remove(serviceObserver);
            final Iterator iterator = this.svcList.iterator();
            while (iterator.hasNext()) {
                serviceObserver.removedService((ServiceInfo)iterator.next());
            }
        }
        
        public synchronized List getObservers() {
            return new ArrayList(this.observerList);
        }
    }
    
    private class WildcardEntry extends Entry
    {
        public WildcardEntry() {
            super("*");
        }
        
        public void addService(final ServiceInfo serviceInfo) {
            final Iterator iterator = super.observerList.iterator();
            while (iterator.hasNext()) {
                ((ServiceObserver)iterator.next()).addingService(serviceInfo);
            }
        }
        
        public void removeService(final ServiceInfo serviceInfo) {
            final Iterator iterator = super.observerList.iterator();
            while (iterator.hasNext()) {
                ((ServiceObserver)iterator.next()).removedService(serviceInfo);
            }
        }
        
        public synchronized List getServices() {
            final ArrayList list = new ArrayList();
            final Iterator iterator = ServiceRegistry.this.svcMap.values().iterator();
            while (iterator.hasNext()) {
                list.addAll(((Entry)iterator.next()).svcList);
            }
            return list;
        }
        
        public synchronized void addObserver(final ServiceObserver serviceObserver) {
            super.observerList.add(serviceObserver);
            final Iterator iterator = ServiceRegistry.this.svcMap.values().iterator();
            while (iterator.hasNext()) {
                final Iterator iterator2 = ((Entry)iterator.next()).svcList.iterator();
                while (iterator2.hasNext()) {
                    serviceObserver.addingService((ServiceInfo)iterator2.next());
                }
            }
        }
        
        public void removeObserver(final ServiceObserver serviceObserver) {
            super.observerList.remove(serviceObserver);
            final Iterator iterator = ServiceRegistry.this.svcMap.values().iterator();
            while (iterator.hasNext()) {
                final Iterator iterator2 = ((Entry)iterator.next()).svcList.iterator();
                while (iterator2.hasNext()) {
                    serviceObserver.removedService((ServiceInfo)iterator2.next());
                }
            }
        }
    }
    
    private static class SingletonHolder
    {
        static final ServiceRegistry instance;
        
        static {
            instance = new ServiceRegistry();
        }
    }
    
    private class ServiceListenerAlarmHandler implements Runnable
    {
        ServiceEvent svcEvent;
        ServiceListener svcListener;
        
        private ServiceListenerAlarmHandler() {
            this.svcEvent = null;
            this.svcListener = null;
        }
        
        public void setData(final ServiceListener svcListener, final ServiceEvent svcEvent) {
            this.svcListener = svcListener;
            this.svcEvent = svcEvent;
        }
        
        public void run() {
            String s = null;
            switch (this.svcEvent.getType()) {
                case 1: {
                    s = "registered";
                    break;
                }
                case 2: {
                    s = "modified";
                    break;
                }
                case 4: {
                    s = "unregistering";
                    break;
                }
                default: {
                    s = "undefined";
                    break;
                }
            }
            final ServiceInfo serviceInfo = (ServiceInfo)this.svcEvent.getServiceReference();
            final long serviceID = serviceInfo.getServiceID();
            final String[] serviceInterfaces = serviceInfo.getServiceInterfaces();
            final BundleInfo bundleInfo = (BundleInfo)serviceInfo.getBundle();
            System.err.println("sent service event '" + s + "' for service (" + serviceID + ") of bundle " + bundleInfo.getBundleName() + " (" + bundleInfo.getBundleId() + ") to service listener" + this.svcListener.getClass());
            for (int i = 0; i < serviceInterfaces.length; ++i) {
                System.err.print("  ");
                System.err.print(serviceInterfaces[i]);
            }
        }
    }
}
