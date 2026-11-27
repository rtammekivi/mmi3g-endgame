// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.jdsi;

import org.dsi.ifc.shell.DSIShellListener;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.admin.JDSIAdmin;
import java.util.Enumeration;
import com.harmanbecker.jdsi.impl.JDSIEvent;
import org.dsi.ifc.base.DSIListener;
import org.osgi.framework.ServiceRegistration;
import java.util.Dictionary;
import java.util.Properties;
import com.harmanbecker.dsi.base.DSIBaseImpl;
import org.dsi.ifc.base.DSINonFatalException;
import org.osgi.framework.InvalidSyntaxException;
import org.dsi.ifc.base.DSIFatalException;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.jdsi.impl.JDSIProperties;
import com.harmanbecker.jdsi.impl.JDSIDispatcher;
import com.harmanbecker.jdsi.impl.WatchDog;
import java.util.Hashtable;
import org.osgi.framework.ServiceReference;
import org.dsi.ifc.shell.DSIShell;
import com.harmanbecker.jdsi.impl.JDSIAdminImpl;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.framework.BundleContext;
import com.harmanbecker.jdsi.impl.JDSIShellListener;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import org.osgi.framework.BundleActivator;
import com.harmanbecker.jdsi.IDSIActivator;
import com.harmanbecker.jdsi.JDSIAnalysis;
import com.harmanbecker.jdsi.JDSIManager;
import org.osgi.framework.Filter;

public class JDSIActivator implements BundleActivator, ServiceTrackerCustomizer, IDSIActivator
{
    private boolean USEWATCHDOG;
    private int modeVersionVerification;
    private JDSIShellListener shellListener;
    private JDSIShellListener shellExtAListener;
    private static String SCOPE;
    BundleContext ctx;
    ServiceTracker serviceTracker;
    JDSIAdminImpl admin;
    private JDSIManager manager;
    DSIShell shell;
    DSIShell shellExtA;
    ServiceReference logRef;
    Hashtable adapters;
    Hashtable listeners;
    Hashtable registrations;
    WatchDog watchDog;
    boolean use3SoftOSGi;
    boolean noStateReflection;
    private int propertyUseDispatcher;
    private JDSIDispatcher dispatcher;
    
    public void X(final String s, final String s2) {
        System.out.println("[JDSI] (" + s + ") " + s2);
    }
    
    public JDSIActivator() {
        this.USEWATCHDOG = false;
        this.modeVersionVerification = -1;
        this.shellListener = null;
        this.shellExtAListener = null;
        this.noStateReflection = false;
        this.propertyUseDispatcher = -1;
        this.ctx = null;
        this.serviceTracker = null;
        this.adapters = new Hashtable();
        this.listeners = new Hashtable();
        this.registrations = new Hashtable();
        this.logRef = null;
        this.manager = null;
        this.shell = null;
        this.shellExtA = null;
        this.watchDog = null;
        this.use3SoftOSGi = JDSIProperties.isPropertyUse3SoftOsgi();
        this.noStateReflection = JDSIProperties.isPropertyNoStateReflection();
    }
    
    private boolean useDispatcher() {
        if (-1 == this.propertyUseDispatcher) {
            if (JDSIProperties.isPropertyNoDispatcher()) {
                this.propertyUseDispatcher = 0;
            }
            else {
                this.propertyUseDispatcher = 1;
            }
        }
        return 1 == this.propertyUseDispatcher;
    }
    
    private void startWatchDog() {
        if (this.USEWATCHDOG) {
            if (null != this.watchDog) {
                this.stopWatchDog();
            }
            this.watchDog = new WatchDog(this);
            this.watchDog.start();
        }
    }
    
    private void stopWatchDog() {
        if (null != this.watchDog) {
            this.watchDog.interrupt();
            this.watchDog = null;
        }
    }
    
    private void ERR(final String s) {
        DSILog.getInstance().write(1, JDSIActivator.SCOPE, s);
    }
    
    private void ERR(final Throwable t) {
        DSILog.getInstance().write(1, JDSIActivator.SCOPE, t.getMessage());
    }
    
    private void WARNING(final String s) {
        DSILog.getInstance().write(2, JDSIActivator.SCOPE, s);
    }
    
    private void INFO(final String s) {
        DSILog.getInstance().write(3, JDSIActivator.SCOPE, s);
    }
    
    private void DBG(final String s) {
        DSILog.getInstance().write(4, JDSIActivator.SCOPE, s);
    }
    
    private String getServiceName(final String s, final Integer n) {
        String string = "";
        if (null != n && null != s) {
            string = s + ":" + n.intValue();
        }
        return string;
    }
    
    public boolean isServiceAdapterRegistered(String string, Integer n) throws DSIFatalException {
        int n2 = 0;
        try {
            ServiceReference[] serviceReferenceArray = null;
            if (this.use3SoftOSGi) {
                serviceReferenceArray = this.ctx.getServiceReferences(string, "(& (DEVICE_INSTANCE=" + n + ") (DEVICE_NAME=" + string + "))");
            }
            else {
                serviceReferenceArray = this.ctx.getServiceReferences(DSIBase.class.getName(), "(& (DEVICE_INSTANCE=" + n + ") (DEVICE_NAME=" + string + "))");
            }
            if (null != serviceReferenceArray) {
                n2 = serviceReferenceArray.length;
            }
            else {
                n2 = 0;
            }
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            throw new DSIFatalException("failed start service adapter '" + this.getServiceName(string, n) + "' (InvalidSyntaxException in OSGi filter" + invalidSyntaxException.getMessage() + ")");
        }
        return 0 != n2;
    }
    
    public boolean startServiceAdapter(String string, Integer n) throws DSIFatalException, DSINonFatalException {
        boolean bl = false;
        String string2 = this.getServiceName((String)string, (Integer)n);
        DSIBaseImpl dSIBaseImpl = this.getManager().getServiceAdapter((String)string, (int)n.intValue());
        if (null != dSIBaseImpl) {
            if (false == this.isServiceAdapterRegistered((String)string, (Integer)n)) {
                if (this.noStateReflection) {
                    this.registerServiceAdapter((DSIBaseImpl)dSIBaseImpl);
                }
                this.startMoccaComponent((DSIBaseImpl)dSIBaseImpl, (String)string2);
            }
            else {
                throw new DSINonFatalException((String)("starting service - service '" + string2 + "' already started"));
            }
            bl = true;
        }
        else {
            throw new DSIFatalException((String)("undefined service adapter '" + string2 + "'!"));
        }
        return bl;
    }
    
    private DSIShell getShell(final DSIBaseImpl dsiBaseImpl) {
        DSIShell dsiShell = this.shell;
        if (1 == dsiBaseImpl.getChannelNumber()) {
            dsiShell = this.shellExtA;
        }
        return dsiShell;
    }
    
    private void startMoccaComponent(final DSIBaseImpl dsiBaseImpl, final String s) throws DSINonFatalException, DSIFatalException {
        final DSIShell shell = this.getShell(dsiBaseImpl);
        if (null != shell) {
            try {
                if (this.isVersionVerificationDisabled()) {
                    shell.startComponent(dsiBaseImpl.getComponentType(), dsiBaseImpl.getInstanceNumber(), "*");
                }
                else {
                    shell.startComponent(dsiBaseImpl.getComponentType(), dsiBaseImpl.getInstanceNumber(), dsiBaseImpl.getServiceAdapterVersion());
                }
            }
            catch (final DSINonFatalException ex) {
                throw new DSIFatalException("failed starting MoCCA component '" + s + "' - " + ex.getMessage());
            }
        }
        else {
            throw new DSIFatalException("no DSI shell available!");
        }
    }
    
    public void registerServiceAdapter(final short n, final int n2) {
        final DSIBaseImpl serviceAdapter = this.getManager().getServiceAdapter(n, n2);
        if (null != serviceAdapter) {
            try {
                this.registerServiceAdapter(serviceAdapter);
            }
            catch (final DSIFatalException ex) {
                ex.printStackTrace();
            }
        }
    }
    
    public void unregisterServiceAdapter(final short n, final int n2) {
        final DSIBaseImpl serviceAdapter = this.getManager().getServiceAdapter(n, n2);
        if (null != serviceAdapter) {
            try {
                this.unregisterServiceAdapter(serviceAdapter);
            }
            catch (final DSIFatalException ex) {
                ex.printStackTrace();
            }
        }
    }
    
    public void registerServiceAdapter(final DSIBaseImpl dsiBaseImpl) throws DSIFatalException {
        if (null == dsiBaseImpl) {
            return;
        }
        final String name = dsiBaseImpl.getServiceAdapterInterfaceClass().getName();
        final Integer n = new Integer(dsiBaseImpl.getInstanceNumber());
        final String serviceName = this.getServiceName(name, n);
        this.INFO("register DSI service adapter '" + serviceName + "'");
        if (false == this.isServiceAdapterRegistered(name, n)) {
            final Properties properties = new Properties();
            properties.put("DEVICE_NAME", name);
            properties.put("DEVICE_INSTANCE", n);
            ServiceRegistration serviceRegistration = null;
            if (this.use3SoftOSGi) {
                serviceRegistration = this.ctx.registerService(name, dsiBaseImpl, properties);
            }
            else {
                serviceRegistration = this.ctx.registerService(DSIBase.class.getName(), dsiBaseImpl, properties);
            }
            this.adapters.put(serviceName, dsiBaseImpl);
            this.registrations.put(dsiBaseImpl, serviceRegistration);
        }
    }
    
    public void unregisterServiceAdapter(final DSIBaseImpl dsiBaseImpl) throws DSIFatalException {
        if (null == dsiBaseImpl) {
            return;
        }
        final ServiceRegistration serviceRegistration = (ServiceRegistration)this.registrations.get(dsiBaseImpl);
        if (null != serviceRegistration) {
            final String serviceName = this.getServiceName(dsiBaseImpl.getServiceAdapterInterfaceClass().getName(), new Integer(dsiBaseImpl.getInstanceNumber()));
            this.INFO("unregister DSI service adapter '" + serviceName + "'");
            serviceRegistration.unregister();
            this.listeners.remove(serviceName);
            dsiBaseImpl.close();
            this.adapters.remove(serviceName);
            this.registrations.remove(dsiBaseImpl);
        }
    }
    
    public boolean stopServiceAdapter(String string, Integer n) throws DSIFatalException, DSINonFatalException {
        String string2 = this.getServiceName((String)string, (Integer)n);
        DSIBaseImpl dSIBaseImpl = (DSIBaseImpl)this.adapters.get((Object)string2);
        if (null != dSIBaseImpl) {
            ServiceRegistration serviceRegistration;
            (serviceRegistration = (ServiceRegistration)this.registrations.get((Object)dSIBaseImpl)).unregister();
            this.registrations.remove((Object)dSIBaseImpl);
            try {
                DSIListener dSIListener = (DSIListener)this.listeners.get((Object)string2);
                if (null != dSIListener) {
                    dSIBaseImpl.clearNotification((DSIListener)this.listeners.get((Object)string2));
                } else {
                    this.WARNING((String)"listener not found for clearing notifications");
                }
            }
            catch (DSINonFatalException dSINonFatalException) {
                throw new DSIFatalException((String)dSINonFatalException.getMessage());
            }
            this.adapters.remove((Object)string2);
            this.listeners.remove((Object)string2);
        }
        else {
            throw new DSINonFatalException((String)("stopping service (adapter '" + string2 + "' not available)"));
        }
        return true;
    }
    
    private boolean startInternal() {
        this.startWatchDog();
        this.getManager();
        if (null == this.manager) {
            System.err.println("error : unable to start JDSIManager!");
            this.ERR("error : unable to start JDSIManager!");
            return true;
        }
        this.shellListener = new JDSIShellListener(this);
        this.shellExtAListener = new JDSIShellListener(this);
        try {
            this.manager.addListener(DSIShellListener.class.getName(), 0, this.shellListener);
            if (JDSIProperties.useChannelExtA()) {
                this.manager.addListener(DSIShellListener.class.getName(), 1, this.shellExtAListener);
            }
        }
        catch (final DSINonFatalException ex) {
            ex.printStackTrace();
        }
        this.admin = new JDSIAdminImpl(this);
        if (null != this.admin) {
            final Properties properties = new Properties();
            properties.put("DEVICE_NAME", JDSIAdmin.class.getName());
            properties.put("DEVICE_INSTANCE", new Integer(0));
            this.ctx.registerService(JDSIAdmin.class.getName(), this.admin, properties);
            this.shell = (DSIShell)this.getManager().getServiceAdapter(DSIShell.class.getName(), 0);
            if (null == this.shell) {
                System.err.println("error : unable to start service adapter DSIShell!");
                this.ERR("error : unable to start service adapter DSIShell!");
            }
            this.shellExtA = null;
            if (JDSIProperties.useChannelExtA()) {
                this.shellExtA = (DSIShell)this.getManager().getServiceAdapter(DSIShell.class.getName(), 1);
                if (null == this.shellExtA) {
                    System.err.println("error : unable to start service adapter DSIShell for external application A!");
                    this.ERR("error : unable to start service adapter DSIShell for external application A!");
                }
            }
        }
        else {
            System.err.println("error : unable to start JDSIAdmin!");
            this.ERR("error : unable to start JDSIAdmin!");
        }
        if (this.use3SoftOSGi) {
            this.serviceTracker = new ServiceTracker(this.ctx, DSIListener.class.getName(), this);
        }
        else {
            try {
                this.serviceTracker = new ServiceTracker(this.ctx, this.ctx.createFilter("(objectClass=org.dsi.ifc.*Listener)"), this);
            }
            catch (final InvalidSyntaxException ex2) {
                ex2.printStackTrace();
            }
        }
        if (null != this.serviceTracker) {
            this.serviceTracker.open();
        }
        return true;
    }
    
    public void start(final BundleContext ctx) throws Exception {
        final long currentTimeMillis = System.currentTimeMillis();
        System.out.println("start JDSI bundle");
        this.INFO("start JDSI bundle");
        this.ctx = ctx;
        if (this.useDispatcher()) {
            this.sendEvent(new JDSIEvent(1));
        }
        else {
            this.startInternal();
        }
        System.out.println("Duration of starting JDSIBundle : " + String.valueOf(System.currentTimeMillis() - currentTimeMillis) + "ms");
    }
    
    public void stop(BundleContext bundleContext) throws Exception {
        final Enumeration elements = this.adapters.elements();
        if (null != elements) {
            while (elements.hasMoreElements()) {
                final DSIBaseImpl dsiBaseImpl = (DSIBaseImpl)elements.nextElement();
                if (null != dsiBaseImpl) {
                    this.stopServiceAdapter(dsiBaseImpl.getClass().getName(), new Integer(dsiBaseImpl.getInstanceNumber()));
                }
            }
        }
        this.getManager().close();
        this.manager = null;
        this.adapters.clear();
        this.listeners.clear();
        this.registrations.clear();
        this.stopWatchDog();
        this.admin = null;
        bundleContext = null;
    }
    
    public Object addingService(final ServiceReference serviceReference) {
        final Object service = this.ctx.getService(serviceReference);
        this.DBG("JDSIActivator::addingService(" + ((null != serviceReference) ? serviceReference.toString() : "null") + ")");
        final String s = (String)serviceReference.getProperty("DEVICE_NAME");
        final Integer n = (Integer)serviceReference.getProperty("DEVICE_INSTANCE");
        if (null != s && null != n) {
            String substring = s;
            if (s.endsWith("Listener")) {
                substring = s.substring(0, s.length() - 8);
            }
            final String serviceName = this.getServiceName(substring, n);
            this.INFO("added external service listener for '" + serviceName + "' (" + service.getClass().getName() + ")");
            this.INFO("received service registration DSI device '" + s + ":" + n + "' (" + service.getClass().getName() + ")");
            if (s.startsWith("org.dsi.ifc.") && s.endsWith("Listener")) {
                try {
                    this.listeners.put(serviceName, (DSIListener)service);
                    this.getManager().addListener(s, n.intValue(), (DSIListener)service);
                }
                catch (final DSINonFatalException ex) {
                    this.ERR(ex);
                }
                catch (final ClassCastException ex2) {
                    this.ERR("error : failed adding listener " + s + " - class cast exception!");
                }
                this.DBG("added DSI listener");
                return service;
            }
            this.WARNING("DSI service is not a listener '" + s + ":" + n + "'");
            return service;
        }
        else {
            final Object[] array = (Object[])serviceReference.getProperty("objectClass");
            if (null != array && 0 < array.length) {
                this.DBG("received service registration");
                for (int i = 0; i < array.length; ++i) {}
                String s2;
                for (int j = 0; j < array.length; ++j) {
                    s2 = (String)array[j];
                    if (this.use3SoftOSGi) {
                        if (s2.equals("org.dsi.ifc.DSIListener")) {
                            this.WARNING("DSI listener '" + array[j] + "' registered without DEVICE_NAME and DEVICE_INSTANCE");
                            return service;
                        }
                        this.DBG("registration not handled : OSGi service '" + array[j] + "'");
                    }
                    else {
                        if (s2.startsWith("org.dsi.ifc.") && s2.endsWith("Listener")) {
                            this.WARNING("DSI listener '" + array[j] + "' registered without DEVICE_NAME and DEVICE_INSTANCE");
                            return service;
                        }
                        this.DBG("registration not handled : OSGi service '" + array[j] + "'");
                    }
                }
                this.WARNING("service registration could not be handled");
                return service;
            }
            this.WARNING("tried to add OSGi service without OBJECTCLASS and DEVICE_NAME / DEVICE_INSTANCE");
            return service;
        }
    }
    
    public void modifiedService(final ServiceReference serviceReference, final Object o) {
        this.DBG("public void processModifiedService(ServiceReference ref := '" + serviceReference + "', Object obj := '" + o + "')");
        final String s = (String)serviceReference.getProperty("DEVICE_NAME");
        final Integer n = (Integer)serviceReference.getProperty("DEVICE_INSTANCE");
        if (null != s && null != n) {
            String substring = s;
            if (s.endsWith("Listener")) {
                substring = s.substring(0, s.length() - 8);
            }
            if (s.startsWith("org.dsi.ifc.") && s.endsWith("Listener")) {
                this.INFO("modified external service listener for '" + this.getServiceName(substring, n) + "' (" + o.getClass().getName() + ")");
            }
        }
    }
    
    public void removedService(final ServiceReference serviceReference, final Object o) {
        final Object property = serviceReference.getProperty("objectClass");
        final String s = (String)serviceReference.getProperty("DEVICE_NAME");
        final Integer n = (Integer)serviceReference.getProperty("DEVICE_INSTANCE");
        if (null != s && null != n) {
            String substring = s;
            if (s.endsWith("Listener")) {
                substring = s.substring(0, s.length() - 8);
            }
            final String serviceName = this.getServiceName(substring, n);
            if (s.startsWith("org.dsi.ifc.") && s.endsWith("Listener")) {
                this.INFO("removed external service listener for '" + serviceName + "' (" + o.getClass().getName() + ")");
                final DSIListener dsiListener = (DSIListener)this.listeners.get(serviceName);
                final DSIBaseImpl dsiBaseImpl = (DSIBaseImpl)this.adapters.get(serviceName);
                try {
                    if (null != dsiBaseImpl) {
                        dsiBaseImpl.clearNotification(dsiListener);
                    }
                    if (null != dsiListener) {
                        this.getManager().removeListener(s, n.intValue(), dsiListener);
                    }
                }
                catch (final DSIFatalException ex) {
                    this.ERR(ex);
                }
                catch (final DSINonFatalException ex2) {
                    this.ERR(ex2);
                }
                this.listeners.remove(serviceName);
                if (null != dsiBaseImpl) {
                    dsiBaseImpl.close();
                }
                this.adapters.remove(serviceName);
                return;
            }
        }
        final Object[] array = (Object[])serviceReference.getProperty("objectClass");
        if (null != array) {
            for (int i = 0; i < array.length; ++i) {}
        }
        this.WARNING("try to remove unknown OSGi service '" + property + "'");
    }
    
    public JDSIManager getManager() {
        if (null == this.manager) {
            this.manager = new JDSIManager(this);
            this.manager.open();
        }
        return this.manager;
    }
    
    public JDSIAnalysis getAnalysis() {
        return null;
    }
    
    public JDSIAdmin getAdmin() {
        return this.admin;
    }
    
    public DSIShell getShell() {
        return this.shell;
    }
    
    public DSIShell getShellExtA() {
        return this.shellExtA;
    }
    
    public BundleContext getBundleContext() {
        return this.ctx;
    }
    
    public boolean processEvent(final JDSIEvent jdsiEvent) {
        boolean startInternal = false;
        if (null != jdsiEvent) {
            switch (jdsiEvent.id) {
                case 1: {
                    startInternal = this.startInternal();
                    break;
                }
                default: {
                    this.WARNING("error : unhandled event type " + jdsiEvent.id);
                    System.err.println("error : unhandled event type " + jdsiEvent.id);
                    break;
                }
            }
        }
        return startInternal;
    }
    
    public void sendEvent(JDSIEvent jDSIEvent) {
        if (null == this.dispatcher) {
            this.dispatcher = new JDSIDispatcher(this);
            this.dispatcher.start();
        }
        this.dispatcher.addEvent(jDSIEvent);
    }
    
    private boolean isVersionVerificationDisabled() {
        if (-1 == this.modeVersionVerification) {
            if (JDSIProperties.isVersionVerificationDisabled()) {
                this.modeVersionVerification = 2;
            }
            else {
                this.modeVersionVerification = 1;
            }
        }
        return 2 == this.modeVersionVerification;
    }
    
    static {
        JDSIActivator.SCOPE = "JDSI_Activator";
    }
}
