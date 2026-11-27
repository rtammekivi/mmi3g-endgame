// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace;

import org.dsi.ifc.base.DSIBase;
import org.osgi.service.log.LogService;
import java.io.OutputStream;
import java.io.IOException;
import de.audi.tghu.emulator.DSIBaseAdapter;
import java.lang.reflect.Method;
import java.util.Iterator;
import de.audi.tghu.dsitrace.appender.AppenderSkeleton;
import org.dsi.ifc.base.DSIListener;
import java.lang.reflect.Constructor;
import de.audi.tghu.dsitrace.appender.DefaultAppenderDelegate;
import de.audi.tghu.dsitrace.appender.AsyncAppenderDelegate;
import java.util.Properties;
import java.io.Writer;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.util.Dictionary;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import java.util.ArrayList;
import org.osgi.framework.BundleContext;
import java.util.Hashtable;
import java.util.Enumeration;
import org.osgi.framework.ServiceRegistration;
import java.util.Vector;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.framework.BundleActivator;

public class TraceActivator implements BundleActivator, ITraceRegistry, IExtensionPointRegistry
{
    private String DELEGATED_SERVICE_FILTER;
    private ServiceTracker m_DelegatedServiceTracker;
    private Vector m_ProxyList;
    private Maptable m_FacadeTable;
    private ITraceAppender[] m_Appenders;
    private ITraceAppenderDelegate m_AppenderDelegate;
    private ServiceRegistration m_LogServiceRegistration;
    private ServiceRegistration m_ExtensionPointServiceRegistration;
    private Enumeration m_Extensions;
    private TraceConfigurator m_Config;
    private TraceStats stats;
    private Object proxyServiceRegistrationMapLock;
    private HashtableOfInt proxyServiceRegistrationMap;
    private Hashtable m_ExtensionPoints;
    private static final IDGenerator IDGEN;
    
    public TraceActivator() {
        this.DELEGATED_SERVICE_FILTER = "(objectClass=delegated.*)";
        this.m_ProxyList = new Vector(32);
        this.m_FacadeTable = new Maptable(32);
        this.stats = null;
        this.proxyServiceRegistrationMapLock = new Object();
        this.proxyServiceRegistrationMap = new HashtableOfInt();
        this.m_ExtensionPoints = new Hashtable();
    }
    
    public void start(final BundleContext context) throws Exception {
        long currentTimeMillis = -1L;
        if (TraceServerLog.VERBOSE) {
            currentTimeMillis = System.currentTimeMillis();
            TraceServerLog.verbose("STARTING bundle " + context.getBundle().getLocation());
        }
        this.m_Appenders = null;
        this.m_AppenderDelegate = null;
        this.m_Config = new TraceConfigurator();
        final Enumeration allAppenders = this.m_Config.getAllAppenders();
        if (allAppenders != null) {
            final ArrayList list = new ArrayList();
            while (allAppenders.hasMoreElements()) {
                final ITraceAppender traceAppender = (ITraceAppender)allAppenders.nextElement();
                list.add(traceAppender);
            }
            ITraceAppender[] array = new ITraceAppender[list.size()];
            array = (ITraceAppender[])list.toArray(array);
            this.m_Appenders = array;
        }
        if (TraceConfigurator.DEACTIVATED) {
            if (TraceServerLog.VERBOSE) {
                final long n = System.currentTimeMillis() - currentTimeMillis;
                TraceServerLog.verbose("Trace deactivated!\nBundleActivator duration: " + n + " ms");
            }
            return;
        }
        this.registerExtensionPoint(LogService.class, new TraceAppenderLogService(this));
        this.registerExtensionPoint(ITraceExtensionPoint.class, new TraceExtensionPoint(this));
        this.m_Extensions = this.m_Config.startExtensions(this);
        if (this.m_Appenders != null) {
            if (this.m_Config.getBooleanOption("option.TraceStats")) {
                this.stats = new TraceStats();
            }
            this.m_AppenderDelegate = this.createDelegate(this.m_Appenders, this.stats);
            final ServiceTrackerCustomizer serviceTrackerCustomizer = new ServiceTrackerCustomizer() {
                public Object addingService(final ServiceReference serviceReference) {
                    final Object service = context.getService(serviceReference);
                    try {
                        TraceActivator.this.registerTraceService(context, serviceReference, service);
                        return service;
                    }
                    catch (final Throwable t) {
                        TraceActivator.this.logError("registerTraceService failed", t);
                        return null;
                    }
                }
                
                public void modifiedService(final ServiceReference serviceReference, final Object o) {
                }
                
                public void removedService(final ServiceReference serviceReference, final Object o) {
                    TraceActivator.this.unregisterTraceService(context, serviceReference);
                    context.ungetService(serviceReference);
                }
            };
            this.m_DelegatedServiceTracker = new ServiceTracker(context, context.createFilter(this.DELEGATED_SERVICE_FILTER), serviceTrackerCustomizer);
            this.m_DelegatedServiceTracker.open();
        }
        if (this.m_Config.getBooleanOption("option.ExtensionPointService")) {
            this.log("register ITraceExtensionPoint as OSGi service");
            this.m_ExtensionPointServiceRegistration = context.registerService(ITraceExtensionPoint.class.getName(), this, null);
        }
        this.setExtensionPointRegistryOnAppenders(this);
        if (this.m_Config.isEnabled_PrintingConfiguration()) {
            final StringWriter out = new StringWriter(512);
            final PrintWriter printWriter = new PrintWriter(out);
            this.printConfiguration(printWriter);
            printWriter.flush();
            System.out.println(out.toString());
        }
        final String string = Version.asString();
        System.out.println(string + " started");
        if (TraceServerLog.VERBOSE) {
            final long n2 = System.currentTimeMillis() - currentTimeMillis;
            TraceServerLog.verbose("DSITracer (BundleActivator) started in " + n2 + " ms.");
        }
    }
    
    void printSysProperties(final PrintWriter printWriter) {
        final Properties properties = System.getProperties();
        final Enumeration propertyNames = properties.propertyNames();
        while (propertyNames.hasMoreElements()) {
            final String s = (String)propertyNames.nextElement();
            printWriter.print(s);
            printWriter.print('=');
            final String s2 = (String)((Hashtable)properties).get(s);
            printWriter.println(s2);
        }
    }
    
    public TraceStats getTraceStats() {
        if (this.stats == null) {
            return null;
        }
        return this.stats.getSnapshot();
    }
    
    private ITraceAppenderDelegate createDelegate(final ITraceAppender[] array, final TraceStats traceStats) throws Exception {
        final boolean booleanOption = this.m_Config.getBooleanOption("option.AsyncTransportAppender");
        ITraceAppenderDelegate traceAppenderDelegate;
        if (booleanOption) {
            traceAppenderDelegate = ((traceStats == null) ? new AsyncAppenderDelegate() : new StatsAsyncAppenderDelegate(traceStats));
        }
        else {
            traceAppenderDelegate = ((traceStats == null) ? new DefaultAppenderDelegate() : new StatsDefaultAppenderDelegate(traceStats));
        }
        this.log("using ITraceAppenderDelegate: " + traceAppenderDelegate.getClass().getName());
        for (int i = 0, length = array.length; i < length; ++i) {
            traceAppenderDelegate.addAppender(array[i]);
        }
        traceAppenderDelegate.activateOptions(null);
        return traceAppenderDelegate;
    }
    
    protected void unregisterTraceService(final BundleContext bundleContext, final ServiceReference obj) {
        this.log("unregisterTraceService start ref=" + obj);
        try {
            String s = (String)obj.getProperty("trace.proxyId");
            final int int1 = Integer.parseInt(s);
            if (int1 > 0) {
                final ServiceRegistration obj2;
                synchronized (this.proxyServiceRegistrationMapLock) {
                    obj2 = (ServiceRegistration)this.proxyServiceRegistrationMap.removeKey(int1);
                }
                if (obj2 != null) {
                    obj2.unregister();
                    s = String.valueOf(obj2);
                    final String string = "service unregistered:\n" + s;
                    this.logInternalToAppenders(string);
                }
            }
        }
        catch (final Throwable t) {
            final String value = String.valueOf(obj);
            this.logError("cannot unregister TraceProxy for " + value, null);
        }
        this.log("unregisterTraceService end ref=" + obj);
    }
    
    protected void registerTraceService(final BundleContext bundleContext, final ServiceReference obj, final Object o) {
        this.log("registerTraceService start ref=" + obj);
        final ArrayList list = new ArrayList();
        final Hashtable hashtable = new Hashtable();
        final String[] propertyKeys = obj.getPropertyKeys();
        for (int i = 0; i < propertyKeys.length; ++i) {
            final String s = propertyKeys[i];
            if ("objectClass".equals(s)) {
                final String[] array = (String[])obj.getProperty(s);
                for (int j = 0; j < array.length; ++j) {
                    final String s2 = array[j];
                    if (s2.startsWith("delegated.")) {
                        list.add(s2.substring("delegated.".length()));
                    }
                }
            }
            else if ("service.id".equals(s)) {
            }
            else if ("service.pid".equals(s)) {
            }
            else {
                final Object property = obj.getProperty(s);
                hashtable.put(s, property);
            }
        }
        final int size = list.size();
        if (size == 1) {
            final String str = (String)list.get(0);
            final Object traceProxy = this.getTraceProxy(o, hashtable);
            if (traceProxy != null) {
                this.log("try to register proxy " + str);
                final ServiceRegistration registerService = bundleContext.registerService(str, traceProxy, (Dictionary)hashtable);
                try {
                    final String s3 = (String)obj.getProperty("trace.proxyId");
                    final int int1 = Integer.parseInt(s3);
                    if (int1 > 0) {
                        synchronized (this.proxyServiceRegistrationMapLock) {
                            this.proxyServiceRegistrationMap.put(int1, registerService);
                        }
                    }
                }
                catch (final Throwable t) {
                    this.logError("cannot store ServiceRegistration map of TraceProxy " + str, null);
                }
                if (traceProxy instanceof ILifecycleOwner) {
                    final ILifecycleOwner lifecycleOwner = (ILifecycleOwner)traceProxy;
                    try {
                        lifecycleOwner.start(bundleContext);
                    }
                    catch (final Exception ex) {
                        this.error("ILifecycleOwner start failed", ex);
                    }
                }
            }
            else {
                final String string = "no TraceProxy for " + str;
                this.error(string, null);
                this.logInternalToAppenders(string);
            }
        }
        else {
            final String string2 = "registerTraceService is special (unsupported operation!!! call the developer) - delegatedClassesCount=" + size + ": " + list.toString();
            TraceServerLog.warn(string2);
            this.logInternalToAppenders(string2);
        }
        this.log("registerTraceService end");
    }
    
    public synchronized Object getTraceProxy(final Object o, final Dictionary dictionary) {
        this.log("getTraceProxy start");
        final Object value = dictionary.get("DEVICE_NAME");
        final String s = (String)value;
        final AbstractTraceProxy traceProxy = this.createTraceProxy(s, o, dictionary);
        if (traceProxy != null) {
            this.m_ProxyList.add(traceProxy);
            if (traceProxy instanceof IDSIListenerFacade) {
                this.registerListenerFacade((IDSIListenerFacade)traceProxy);
            }
        }
        this.log("getTraceProxy end");
        return traceProxy;
    }
    
    private AbstractTraceProxy createTraceProxy(final String s, final Object o, final Dictionary dictionary) {
        final String string = "de.audi.tghu.dsitrace." + s.substring(s.lastIndexOf(46) + 1) + "Proxy";
        this.log("Try to load " + string);
        Class forName = null;
        try {
            forName = Class.forName(string);
        }
        catch (final Exception ex) {
            this.logError("create Proxy failed", ex);
        }
        if (forName != null && AbstractTraceProxy.class.isAssignableFrom(forName)) {
            try {
                this.log("try to create Proxy " + string);
                final Constructor constructor = forName.getConstructor(AbstractTraceProxy.YY_CONSTRUCTOR_SIGNATUR);
                if (constructor != null) {
                    final Object value = dictionary.get("DEVICE_INSTANCE");
                    if (value != null) {
                        Integer integer;
                        if (value instanceof Integer) {
                            integer = (Integer)value;
                        }
                        else {
                            integer = Integer.getInteger((String)value);
                        }
                        dictionary.put("service.delegate", "off");
                        final AbstractTraceProxy abstractTraceProxy = (AbstractTraceProxy)constructor.newInstance(new Object[] { this, integer, o, dictionary });
                        this.log("Proxy created " + string);
                        return abstractTraceProxy;
                    }
                }
            }
            catch (final Throwable t) {
                this.logError("create Proxy '" + forName.getName() + "' failed", t);
            }
        }
        return null;
    }
    
    public void stop(final BundleContext bundleContext) throws Exception {
        if (this.m_Extensions != null) {
            while (this.m_Extensions.hasMoreElements()) {
                final IRunnableExtension runnableExtension = (IRunnableExtension)this.m_Extensions.nextElement();
                try {
                    runnableExtension.stop(this);
                }
                catch (final Throwable t) {}
            }
            this.m_Extensions = null;
        }
        if (this.m_LogServiceRegistration != null) {
            this.m_LogServiceRegistration.unregister();
            this.m_LogServiceRegistration = null;
        }
        if (this.m_ExtensionPointServiceRegistration != null) {
            this.m_ExtensionPointServiceRegistration.unregister();
            this.m_ExtensionPointServiceRegistration = null;
        }
        this.m_ExtensionPoints.clear();
        this.removeAllAppenders();
        this.closeTracker(bundleContext, this.m_DelegatedServiceTracker);
        System.out.println("DSITracer stopped");
    }
    
    protected void closeTracker(final BundleContext bundleContext, final ServiceTracker serviceTracker) {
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
    
    private void logError(final String s, final Throwable t) {
        TraceServerLog.error(s, t);
    }
    
    private void error(final String message, final Throwable t) {
        this.logError(message, t);
        throw new RuntimeException(message);
    }
    
    private void log(final String s) {
        TraceServerLog.debug(s);
    }
    
    public IDSIListenerFacade getListenerFacade(final DSIListener dsiListener, final String s) {
        synchronized (this.m_FacadeTable) {
            final Object value = this.m_FacadeTable.get(s);
            if (value != null) {
                final Maptable maptable = (Maptable)value;
                synchronized (maptable) {
                    return (IDSIListenerFacade)maptable.get(dsiListener);
                }
            }
            return null;
        }
    }
    
    public void registerListenerFacade(final IDSIListenerFacade idsiListenerFacade) {
        ((AbstractListenerTraceProxy)idsiListenerFacade).yyUuid = TraceActivator.IDGEN.newID();
        synchronized (this.m_FacadeTable) {
            final Object value = this.m_FacadeTable.get(idsiListenerFacade.yyGetListenerType());
            Maptable maptable;
            if (value == null) {
                maptable = new Maptable();
                this.m_FacadeTable.put(idsiListenerFacade.yyGetListenerType(), maptable);
            }
            else {
                maptable = (Maptable)value;
            }
            synchronized (maptable) {
                maptable.put(idsiListenerFacade.yyGetListenerObject(), idsiListenerFacade);
            }
        }
    }
    
    private void setExtensionPointRegistryOnAppenders(final IExtensionPointRegistry extensionPointRegistry) {
        if (this.m_Appenders != null) {
            final int length = this.m_Appenders.length;
            ITraceAppender traceAppender;
            for (int i = 0; i < length; ++i) {
                traceAppender = this.m_Appenders[i];
                if (traceAppender instanceof AppenderSkeleton) {
                    ((AppenderSkeleton)traceAppender).setExtensionPointRegistry(extensionPointRegistry);
                }
            }
        }
    }
    
    public void callAppenders(final ITraceEvent traceEvent) {
        if (this.m_AppenderDelegate != null) {
            this.m_AppenderDelegate.doAppend(traceEvent);
        }
    }
    
    public void removeAllAppenders() {
        if (this.m_AppenderDelegate != null) {
            this.m_AppenderDelegate.close();
        }
        this.m_Appenders = null;
    }
    
    void logInternalToAppenders(final String s) {
        this.callAppenders(new InternalTraceEvent(s));
    }
    
    public ITraceEvent newInternalEvent(final String s) {
        return new InternalTraceEvent(s);
    }
    
    public static ITraceEvent createInternalEvent(final String s) {
        return new InternalTraceEvent(s);
    }
    
    public synchronized ITraceEvent registryToEvent() {
        final Buffer buffer = new Buffer(16384);
        if (this.m_ProxyList != null) {
            buffer.append("ServiceProxyTable size=" + this.m_ProxyList.size() + "\n");
            for (int i = 0; i < this.m_ProxyList.size(); ++i) {
                buffer.append(String.valueOf(this.m_ProxyList.elementAt(i)) + "\n");
            }
        }
        if (this.m_FacadeTable != null) {
            synchronized (this.m_FacadeTable) {
                buffer.append("ListenerFacadeTable size=" + this.m_FacadeTable.size() + "\n");
                buffer.append(this.m_FacadeTable.toStringTable());
            }
        }
        return buffer;
    }
    
    public void setTraceScopes(final String[] array) {
        if (array == null) {
            final Iterator iterator = this.m_ProxyList.iterator();
            while (iterator.hasNext()) {
                final AbstractTraceProxy abstractTraceProxy = (AbstractTraceProxy)iterator.next();
                abstractTraceProxy.yySetTraceMode(0);
            }
            synchronized (this.m_FacadeTable) {
                final Object[] values = this.m_FacadeTable.values();
                for (int i = 0; i < values.length; ++i) {
                    final Object o = values[i];
                    if (o != null) {
                        final Maptable maptable = (Maptable)o;
                        final Object[] values2 = maptable.values();
                        for (int j = 0; j < values2.length; ++j) {
                            final Object o2 = values2[j];
                            if (o2 instanceof AbstractTraceProxy) {
                                ((AbstractTraceProxy)o2).yySetTraceMode(0);
                            }
                        }
                    }
                }
            }
        }
        else {
            for (int k = 0; k < array.length; ++k) {
                final String s = array[k];
                if (s != null && s.length() > 0) {
                    final int index = s.indexOf(61);
                    if (index != -1) {
                        try {
                            final String substring = s.substring(0, index);
                            final int format = TraceConfigurator.Settings.parse(s.substring(index + 1)).getFormat(0);
                            this.setTraceScope(substring, format);
                        }
                        catch (final Exception ex) {}
                    }
                }
            }
        }
    }
    
    private void setTraceScope(final String className, final int n) {
        Class forName = null;
        boolean assignable = false;
        try {
            forName = Class.forName(className);
            assignable = DSIListener.class.isAssignableFrom(forName);
            if (!assignable && !DSIBase.class.isAssignableFrom(forName)) {
                forName = null;
            }
        }
        catch (final Exception ex) {
            forName = null;
        }
        if (forName != null) {
            final Iterator iterator = this.m_ProxyList.iterator();
            while (iterator.hasNext()) {
                final AbstractTraceProxy abstractTraceProxy = (AbstractTraceProxy)iterator.next();
                if (forName.isInstance(abstractTraceProxy)) {
                    abstractTraceProxy.yySetTraceMode(n);
                }
            }
            if (assignable) {
                synchronized (this.m_FacadeTable) {
                    final Object value = this.m_FacadeTable.get(forName.getName());
                    if (value != null) {
                        final Maptable maptable = (Maptable)value;
                        final Object[] values = maptable.values();
                        for (int i = 0; i < values.length; ++i) {
                            final Object o = values[i];
                            if (o instanceof AbstractTraceProxy) {
                                ((AbstractTraceProxy)o).yySetTraceMode(n);
                            }
                        }
                    }
                }
            }
        }
    }
    
    public boolean registerExtensionPoint(final Class clazz, final Object value) {
        if (clazz == null || !clazz.isInterface()) {
            return false;
        }
        if (!clazz.isInstance(value)) {
            return false;
        }
        if (this.m_ExtensionPoints.containsKey(clazz)) {
            return false;
        }
        this.m_ExtensionPoints.put(clazz, value);
        return true;
    }
    
    public Object getExtensionPoint(final Class key) {
        if (key != null) {
            return this.m_ExtensionPoints.get(key);
        }
        return null;
    }
    
    public IRunnableExtension getExtension(final String s, final Class clazz) {
        if (this.m_Config != null) {
            return this.m_Config.getExtension(s, clazz);
        }
        return null;
    }
    
    public void printConfiguration(final PrintWriter printWriter) {
        printWriter.println("==========[DSITracer.Settings]==========");
        if (this.m_Appenders != null) {
            ITraceAppender traceAppender;
            for (int i = 0; i < this.m_Appenders.length; ++i) {
                traceAppender = this.m_Appenders[i];
                printWriter.print("appender.");
                printWriter.print(traceAppender.getName());
                printWriter.print("=");
                printWriter.println(traceAppender.getClass().getName());
            }
        }
        else {
            printWriter.println("no appenders");
        }
        if (this.m_Extensions != null) {
            IRunnableExtension obj;
            int n = 0;
            while (this.m_Extensions.hasMoreElements()) {
                obj = (IRunnableExtension)this.m_Extensions.nextElement();
                String s = obj.getClass().getName();
                try {
                    final Method method = obj.getClass().getMethod("getExtensionDetails", null);
                    if (method != null) {
                        final String str = (String)method.invoke(obj, null);
                        if (str != null && str.length() > 0) {
                            s = s + "\n    " + str;
                        }
                    }
                }
                catch (final Throwable t) {}
                printWriter.print("extension.");
                printWriter.print(++n);
                printWriter.print("=");
                printWriter.println(s);
            }
        }
        else {
            printWriter.println("no extensions");
        }
        if (this.stats != null) {
            printWriter.println("collecting trace statistics");
        }
        printWriter.flush();
    }
    
    static {
        IDGEN = new IDGenerator();
    }
    
    static final class IDGenerator
    {
        private int nId;
        
        public IDGenerator() {
            this.nId = 0;
        }
        
        public synchronized int newID() throws IndexOutOfBoundsException {
            if (this.nId >= Integer.MAX_VALUE) {
                throw new IndexOutOfBoundsException("ID on max value");
            }
            return ++this.nId;
        }
    }
    
    static final class InternalTraceEvent implements ITraceEvent
    {
        static final String INTERNAL_MARKER = "#__INTERNAL__ ";
        static final String STRING_ENCODING = "UTF-8";
        Buffer buf;
        
        public InternalTraceEvent(final String s) {
            String s2 = null;
            try {
                s2 = new String(Base64.encodeBase64(s.getBytes("UTF-8")), "UTF-8");
            }
            catch (final Throwable t) {
                s2 = null;
            }
            if (s2 != null) {
                this.buf = new Buffer("#__INTERNAL__ ".length() + s2.length());
                this.buf.append("#__INTERNAL__ ");
                this.buf.append(s2);
            }
            else {
                this.buf = new Buffer("#__INTERNAL__ ".length());
                this.buf.append("#__INTERNAL__ ");
            }
        }
        
        public void writeTo(final Writer writer, final String s) throws IOException {
            this.buf.writeTo(writer, s);
        }
        
        public void getChars(final char[] array, final int n) {
            this.buf.getChars(array, n);
        }
        
        public int length() {
            return this.buf.length();
        }
        
        public String toString() {
            return this.buf.toString();
        }
        
        public void writeBytesTo(final OutputStream outputStream) throws IOException {
            this.buf.writeBytesTo(outputStream);
        }
    }
    
    private class TraceExtensionPoint implements ITraceExtensionPoint
    {
        private ITraceRegistry reg;
        private Maptable adapterTable;
        
        public TraceExtensionPoint(final ITraceRegistry reg) {
            this.reg = reg;
            this.adapterTable = new Maptable();
        }
        
        public ITraceRegistry getTraceRegistry() {
            return this.reg;
        }
        
        public void registerAdapter(final String str, final Object o) {
            TraceActivator.this.log("registerAdapter name=" + str);
            final Object value = this.adapterTable.get(str);
            if (value == null) {
                final Vector vector = new Vector(3);
                vector.addElement(o);
                this.adapterTable.put(str, vector);
            }
            else {
                Vector vector = (Vector)value;
                vector.addElement(o);
            }
        }
        
        public Object getAdapter(final String s, final int n) {
            final Vector vector = (Vector)this.adapterTable.get(s);
            if (vector != null) {
                for (int i = 0; i < vector.size(); ++i) {
                    final Object element = vector.elementAt(i);
                    if (element instanceof DSIBaseAdapter) {
                        final DSIBaseAdapter dsiBaseAdapter = (DSIBaseAdapter)element;
                        if (dsiBaseAdapter.getInstanceId() == n) {
                            return dsiBaseAdapter;
                        }
                    }
                }
            }
            return null;
        }
        
        public Object[] getAdapter(final String s) {
            final Vector vector = (Vector)this.adapterTable.get(s);
            if (vector != null) {
                return vector.toArray();
            }
            return null;
        }
    }
}
