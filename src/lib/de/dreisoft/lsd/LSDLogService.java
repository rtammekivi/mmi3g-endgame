// 
// Decompiled by Procyon v0.6.0
// 

package de.dreisoft.lsd;

import org.osgi.framework.ServiceReference;
import org.osgi.service.log.LogService;

final class LSDLogService implements LogService
{
    private static final String[] LOG_SERVICE_CLASS;
    private LogService logService;
    private ServiceObserver logServiceObserver;
    
    private LSDLogService() {
        this.logService = null;
        this.logServiceObserver = new LogServiceObserver();
        ServiceRegistry.getInstance().addObserver(this.logServiceObserver);
    }
    
    static LSDLogService getInstance() {
        return SingletonHolder.instance;
    }
    
    public void log(final int n, final String s) {
        if (this.logService != null) {
            this.logService.log(n, s);
        }
        else {
            this.logInternal(null, n, s, null);
        }
    }
    
    public void log(final int n, final String s, final Throwable t) {
        if (this.logService != null) {
            this.logService.log(n, s, t);
        }
        else {
            this.logInternal(null, n, s, t);
        }
    }
    
    public void log(final ServiceReference serviceReference, final int n, final String s) {
        if (this.logService != null) {
            this.logService.log(serviceReference, n, s);
        }
        else {
            this.logInternal(serviceReference, n, s, null);
        }
    }
    
    public void log(final ServiceReference serviceReference, final int n, final String s, final Throwable t) {
        if (this.logService != null) {
            this.logService.log(serviceReference, n, s, t);
        }
        else {
            this.logInternal(serviceReference, n, s, t);
        }
    }
    
    private void logInternal(final ServiceReference serviceReference, final int n, final String s, final Throwable t) {
        final StringBuffer sb = new StringBuffer(64);
        sb.append("<LSD> ");
        switch (n) {
            case 1: {
                sb.append("error: ");
                break;
            }
            case 2: {
                sb.append("warning: ");
                break;
            }
            case 3: {
                sb.append("info: ");
                break;
            }
            case 4: {
                sb.append("debug: ");
                break;
            }
            default: {
                sb.append("level ").append(n).append(": ");
                break;
            }
        }
        sb.append(s);
        System.err.println(sb.toString());
        if (serviceReference != null) {
            System.err.print("service:");
            System.err.println(serviceReference);
        }
        if (t != null) {
            System.err.print("exception: ");
            System.err.println(t.getMessage());
            t.printStackTrace(System.err);
        }
    }
    
    static {
        LOG_SERVICE_CLASS = new String[] { LogService.class.toString() };
    }
    
    private static class SingletonHolder
    {
        static final LSDLogService instance;
        
        static {
            instance = new LSDLogService();
        }
    }
    
    private class LogServiceObserver implements ServiceObserver
    {
        public String[] getObservedClasses() {
            return LSDLogService.LOG_SERVICE_CLASS;
        }
        
        public boolean addingService(final ServiceInfo serviceInfo) {
            LSDLogService.this.logService = (LogService)serviceInfo.getService();
            return true;
        }
        
        public void removedService(final ServiceInfo serviceInfo) {
            if (LSDLogService.this.logService == serviceInfo.getService()) {
                LSDLogService.this.logService = null;
            }
        }
    }
}
