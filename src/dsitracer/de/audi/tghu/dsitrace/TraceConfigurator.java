/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  de.dreisoft.lsd.IServiceDelegateConfigurator
 *  de.dreisoft.lsd.IServiceDelegator
 *  org.osgi.framework.ServiceRegistration
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractTraceProxy;
import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import de.audi.tghu.dsitrace.IRunnableExtension;
import de.audi.tghu.dsitrace.ITraceAppender;
import de.audi.tghu.dsitrace.Maptable;
import de.audi.tghu.dsitrace.TraceActivator;
import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.Version;
import de.dreisoft.lsd.IServiceDelegateConfigurator;
import de.dreisoft.lsd.IServiceDelegator;
import java.io.BufferedInputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.io.Writer;
import java.net.URL;
import java.net.URLClassLoader;
import java.util.Dictionary;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Iterator;
import java.util.Map;
import java.util.Properties;
import java.util.StringTokenizer;
import java.util.Vector;
import org.osgi.framework.ServiceRegistration;

public class TraceConfigurator
implements IServiceDelegateConfigurator {
    public static final String FILE_SPECIAL_CONFIG_FILE = "/HBpersistence/dsiTraceSettings.properties";
    public static final String PROP_KEY_TRACE_CONFIG_FILE = "de.audi.tghu.traceConfig";
    public static final String PROP_KEY_DELEGATE = "service.delegate";
    public static final String NO_DELEGATE = "off";
    public static final String PROP_KEY_TRACE_SETTINGS = "trace.settings";
    public static final String DELEGATED_SERVICE_NAME_PREFIX = "delegated.";
    public static final String PROP_KEY_TRACE_PROXY_ID = "trace.proxyId";
    private static final int KIND_UNKOWN = -1;
    private static final int KIND_NONDSI = 0;
    private static final int KIND_DSILISTENER = 1;
    private static final int KIND_DSISERVICE = 2;
    private static final String EMPTY_STRING = "";
    static final String TRUE = "true";
    static final String FALSE = "false";
    static final String CONFIG_APPENDER_PREFIX = "appender.";
    static final String CONFIG_USE_APPENDER = "use.appender";
    static final String CONFIG_EXTENSION_PREFIX = "extension.";
    static final String CONFIG_ACTIVATE_EXTENSION = "activate.extension";
    static final String CONFIG_VERSION_CHECK = "version.check";
    static final String CONFIG_PRINT_CONFIGURATION = "print.configuration";
    static final String OPTION_EXTENSION_POINT_SERVICE = "option.ExtensionPointService";
    static final String OPTION_TRACE_STATS = "option.TraceStats";
    static final String OPTION_ASYNC_TRANSPORT_APPENDER = "option.AsyncTransportAppender";
    private Maptable table;
    private Hashtable appenderRegistry;
    private Vector compatibleDSIList;
    private Hashtable extensionRegistry;
    private boolean enbaledVersionCheck = true;
    private boolean printConfig = true;
    private Properties options = null;
    private Properties configFileProperties = null;
    static volatile boolean DEACTIVATED = false;
    private static final TraceActivator.IDGenerator PROXY_IDGEN = new TraceActivator.IDGenerator();

    public void initConfigurator() throws Exception {
        long l = -1L;
        if (TraceServerLog.VERBOSE) {
            l = System.currentTimeMillis();
        }
        boolean bl = false;
        try {
            Properties properties = this.getConfig();
            this.doConfigureCore(properties);
            bl = DEACTIVATED;
            if (!bl) {
                this.doConfigureTraceServices(properties);
            }
        }
        catch (Exception exception) {
            this.logError("Trace configuration failed.", exception);
            throw exception;
        }
        if (bl) {
            String string = "Trace deactivated.";
            this.log(string);
            throw new IllegalStateException(string);
        }
        if (this.printConfig) {
            StringWriter stringWriter = new StringWriter(512);
            PrintWriter printWriter = new PrintWriter(stringWriter);
            this.printScopeConfiguration(printWriter);
            printWriter.flush();
            System.out.println(stringWriter.toString());
        }
        if (TraceServerLog.VERBOSE) {
            long l2 = System.currentTimeMillis() - l;
            TraceServerLog.verbose("DSITracer (TraceConfigurator) configured in " + l2 + " ms.");
        }
    }

    private Properties getConfig() throws IOException {
        if (this.configFileProperties == null) {
            this.configFileProperties = this.loadConfig();
        }
        return this.configFileProperties;
    }

    private Properties loadConfig() throws IOException {
        long l = -1L;
        if (TraceServerLog.VERBOSE) {
            l = System.currentTimeMillis();
        }
        Properties properties = new Properties();
        File file = new File(FILE_SPECIAL_CONFIG_FILE);
        if (file.exists() && file.canRead()) {
            InputStream inputStream = null;
            try {
                this.log("Try to use traceConfig from /HBpersistence/dsiTraceSettings.properties");
                inputStream = new BufferedInputStream(new FileInputStream(file));
                properties.load(inputStream);
                inputStream.close();
                return properties;
            }
            catch (Exception exception) {
                file = null;
                this.logError("Reading traceConfig from /HBpersistence/dsiTraceSettings.properties failed", exception);
            }
            finally {
                if (inputStream != null) {
                    try {
                        inputStream.close();
                    }
                    catch (IOException iOException) {}
                }
                if (TraceServerLog.VERBOSE) {
                    long l2 = System.currentTimeMillis() - l;
                    TraceServerLog.verbose("configuration loaded in " + l2 + " ms.");
                }
            }
        }
        String string = System.getProperty(PROP_KEY_TRACE_CONFIG_FILE);
        if (string != null) {
            if (string.equalsIgnoreCase(NO_DELEGATE)) {
                DEACTIVATED = true;
                return properties;
            }
            InputStream inputStream = null;
            try {
                inputStream = new BufferedInputStream(new FileInputStream(string));
                properties.load(inputStream);
                inputStream.close();
            }
            catch (Exception exception) {
                this.logError("Reading traceConfig from " + string + " failed", exception);
                string = null;
            }
            finally {
                if (inputStream != null) {
                    try {
                        inputStream.close();
                    }
                    catch (IOException iOException) {}
                }
            }
        }
        if (string == null) {
            this.log("Using default traceConfig");
            InputStream inputStream = TraceConfigurator.class.getResourceAsStream("traceConfig.properties");
            properties.load(inputStream);
            inputStream.close();
        }
        if (TraceServerLog.VERBOSE) {
            long l3 = System.currentTimeMillis() - l;
            TraceServerLog.verbose("configuration loaded in " + l3 + " ms.");
        }
        return properties;
    }

    private void doConfigureCore(Properties properties) {
        String string = properties.getProperty("dsitracer.debug");
        if (string != null) {
            TraceServerLog.setInternalDebugging(TraceServerLog.toBoolean(string, true));
        }
        String string2 = properties.getProperty(CONFIG_USE_APPENDER, EMPTY_STRING);
        string2 = string2.trim();
        DEACTIVATED = string2 == null || string2.length() == 0;
        this.enbaledVersionCheck = TraceConfigurator.toBoolean(properties.getProperty(CONFIG_VERSION_CHECK), true);
        this.printConfig = TraceConfigurator.toBoolean(properties.getProperty(CONFIG_PRINT_CONFIGURATION), true);
    }

    private void doInitOptions(Properties properties) {
        Properties properties2 = new Properties();
        properties2.setProperty(OPTION_EXTENSION_POINT_SERVICE, TRUE);
        properties2.setProperty(OPTION_ASYNC_TRANSPORT_APPENDER, TRUE);
        properties2.setProperty(OPTION_TRACE_STATS, FALSE);
        this.options = new Properties(properties2);
        Iterator iterator = ((Hashtable)properties).entrySet().iterator();
        while (iterator.hasNext()) {
            Map.Entry entry = (Map.Entry)iterator.next();
            String string = (String)entry.getKey();
            if (string.startsWith("option.")) {
                this.options.setProperty(string, (String)entry.getValue());
            }
        }
    }

    private void doConfigureTraceServices(Properties properties) {
        if (this.compatibleDSIList == null) {
            this.compatibleDSIList = new Vector(60);
            Version.isCompatible(this.compatibleDSIList);
        }
        this.table = new Maptable();
        Enumeration enumeration = ((Hashtable)properties).keys();
        while (enumeration.hasMoreElements()) {
            String string = (String)enumeration.nextElement();
            if (string.startsWith("org.dsi.ifc.")) {
                String string2 = properties.getProperty(string);
                if (this.enbaledVersionCheck) {
                    if (this.compatibleDSIList.contains(string)) {
                        this.table.put(string, new Settings(string2));
                        this.table.put(string + "Listener", new Settings(string2));
                    } else {
                        TraceServerLog.warn("Trace deactivated for " + string + ". - Incompatible DSI for DSITracer.");
                    }
                } else {
                    TraceServerLog.warn("Versioncheck disabled for " + string + ".");
                    this.table.put(string, new Settings(string2));
                    this.table.put(string + "Listener", new Settings(string2));
                }
            }
        }
    }

    public Enumeration getAllAppenders() {
        if (DEACTIVATED) {
            return null;
        }
        if (this.appenderRegistry == null) {
            try {
                Properties properties = this.getConfig();
                this.doConfigureCore(properties);
                this.doInitOptions(properties);
                this.doConfigureAppenders(properties);
            }
            catch (Exception exception) {
                this.appenderRegistry = null;
                this.logError("trace configuration of appenders failed", exception);
            }
        }
        if (this.appenderRegistry == null || this.appenderRegistry.isEmpty()) {
            return null;
        }
        return this.appenderRegistry.elements();
    }

    public boolean isEnabled_PrintingConfiguration() {
        return this.printConfig;
    }

    public boolean getBooleanOption(String string) {
        if (this.options != null) {
            return TraceConfigurator.toBoolean(this.options.getProperty(string), false);
        }
        return false;
    }

    static boolean toBoolean(String string, boolean bl) {
        if (string == null) {
            return bl;
        }
        String string2 = string.trim();
        if (TRUE.equalsIgnoreCase(string2)) {
            return true;
        }
        if (FALSE.equalsIgnoreCase(string2)) {
            return false;
        }
        return bl;
    }

    private void doConfigureAppenders(Properties properties) {
        this.appenderRegistry = new Hashtable();
        String string = properties.getProperty(CONFIG_USE_APPENDER, EMPTY_STRING);
        StringTokenizer stringTokenizer = new StringTokenizer(string, ",", false);
        while (stringTokenizer.hasMoreTokens()) {
            String string2 = stringTokenizer.nextToken().trim();
            if (string2 == null || string2.length() == 0) continue;
            TraceServerLog.debug("Parsing appender named \"" + string2 + "\".");
            this.parseAppender(properties, string2);
        }
    }

    private ITraceAppender parseAppender(Properties properties, String string) {
        ITraceAppender iTraceAppender = this.appenderRegistryGet(string);
        if (iTraceAppender != null) {
            TraceServerLog.debug("Appender \"" + string + "\" was already parsed.");
            return iTraceAppender;
        }
        String string2 = CONFIG_APPENDER_PREFIX + string;
        iTraceAppender = (ITraceAppender)OptionConverter.instantiateByKey(properties, string2, de.audi.tghu.dsitrace.ITraceAppender.class, null, null);
        if (iTraceAppender == null) {
            TraceServerLog.error("Could not instantiate appender named \"" + string + "\".");
            return null;
        }
        iTraceAppender.setName(string);
        try {
            this.setAppenderProperties(iTraceAppender, properties, string2 + ".");
            TraceServerLog.debug("Parsed \"" + string + "\" options.");
        }
        catch (Exception exception) {
            TraceServerLog.error("Could not activate appender named \"" + string + "\", execption thrown: " + exception.getClass().getName() + " - " + exception.getMessage());
            return null;
        }
        this.appenderRegistryPut(iTraceAppender);
        return iTraceAppender;
    }

    void appenderRegistryPut(ITraceAppender iTraceAppender) {
        this.appenderRegistry.put(iTraceAppender.getName(), iTraceAppender);
    }

    ITraceAppender appenderRegistryGet(String string) {
        return (ITraceAppender)this.appenderRegistry.get(string);
    }

    private void setAppenderProperties(ITraceAppender iTraceAppender, Properties properties, String string) throws Exception {
        Properties properties2 = new Properties();
        int n = string.length();
        Enumeration enumeration = properties.propertyNames();
        while (enumeration.hasMoreElements()) {
            String string2 = (String)enumeration.nextElement();
            if (string2.startsWith(string)) {
                if (string2.indexOf(46, n + 1) > 0) {
                    continue;
                }
                String string3 = OptionConverter.findAndSubst(string2, properties);
                string2 = string2.substring(n);
                properties2.setProperty(string2, string3);
            }
        }
        iTraceAppender.activateOptions(properties2);
    }

    public ServiceRegistration getServiceRegistration(IServiceDelegator iServiceDelegator, String[] stringArray, Object object, Dictionary dictionary) {
        if (dictionary != null) {
            Object v = dictionary.get(PROP_KEY_DELEGATE);
            if (v != null) {
                this.log("service is marked, skip delegate");
                return null;
            }
        }
        if (object instanceof AbstractTraceProxy) {
            this.log("service is proxy, skip delegate");
            return null;
        }
        int n = 0;
        int n2 = stringArray.length;
        for (int i = 0; i < n2; ++i) {
            String string = stringArray[i];
            if (string.equals(org.dsi.ifc.base.DSIListener.class.getName())) {
                n = 1;
                break;
            }
            if (string.startsWith("org.dsi.ifc.")) {
                try {
                    Class clazz = Class.forName(string);
                    if (org.dsi.ifc.base.DSIBase.class.isAssignableFrom(clazz)) {
                        n = 2;
                        break;
                    }
                }
                catch (Exception exception) {
                }
            }
        }
        if (n == 0) {
            return null;
        }
        if (n2 == 1) {
            if (this.isTraceActiveForService(stringArray[0], dictionary, n)) {
                this.log("delegate service " + stringArray[0]);
                String string = DELEGATED_SERVICE_NAME_PREFIX + stringArray[0];
                return iServiceDelegator.createServiceRegistration(string, object, dictionary);
            }
        } else {
            String[] stringArray2 = new String[n2];
            int n3 = 0;
            for (int i = 0; i < n2; ++i) {
                String string = stringArray[i];
                if (this.isTraceActiveForService(string, dictionary, -1)) {
                    this.log("special delegate service " + string);
                    stringArray2[i] = DELEGATED_SERVICE_NAME_PREFIX + string;
                    ++n3;
                } else {
                    stringArray2[i] = string;
                }
            }
            if (n3 > 0) {
                return iServiceDelegator.createServiceRegistration(stringArray2, object, dictionary);
            }
        }
        return null;
    }

    private boolean isTraceActiveForService(String string, Dictionary dictionary, int n) {
        if (dictionary == null) {
            return false;
        }
        String string2 = EMPTY_STRING;
        String string3 = EMPTY_STRING;
        Object v = dictionary.get("DEVICE_NAME");
        if (v != null && v instanceof String) {
            string2 = (String)v;
        }
        v = dictionary.get("DEVICE_INSTANCE");
        if (v != null) {
            if (v instanceof Integer) {
                string3 = ((Integer)v).toString();
            } else {
                string3 = (String)v;
            }
        }
        if (n == -1) {
            if (string.equals(org.dsi.ifc.base.DSIListener.class.getName())) {
                n = 1;
            }
            if (string.startsWith("org.dsi.ifc.")) {
                try {
                    Class clazz = Class.forName(string);
                    if (org.dsi.ifc.base.DSIBase.class.isAssignableFrom(clazz)) {
                        n = 2;
                    }
                }
                catch (Exception exception) {
                    // empty catch block
                }
            }
        }
        if (n == 2) {
            return this.isActive(string2, string3, dictionary, true);
        }
        if (n == 1) {
            return this.isActive(string2, string3, dictionary, true);
        }
        return false;
    }

    private boolean isActive(String string, String string2, Dictionary dictionary, boolean bl) {
        Object object = this.table.get(string);
        if (object != null && object instanceof Settings) {
            boolean bl2 = ((Settings)object).isActive(string2);
            if (bl2 && bl) {
                dictionary.put(PROP_KEY_TRACE_SETTINGS, ((Settings)object).toDefString());
                dictionary.put(PROP_KEY_TRACE_PROXY_ID, Integer.toString(PROXY_IDGEN.newID()));
            }
            return bl2;
        }
        return false;
    }

    public Enumeration startExtensions(IExtensionPointRegistry iExtensionPointRegistry) {
        if (this.extensionRegistry == null) {
            try {
                Properties properties = this.getConfig();
                this.doConfigureExtensions(iExtensionPointRegistry, properties);
            }
            catch (Exception exception) {
                this.extensionRegistry = null;
                this.logError("trace configuration of extensions failed", exception);
            }
        }
        if (this.extensionRegistry == null || this.extensionRegistry.isEmpty()) {
            return null;
        }
        return this.extensionRegistry.elements();
    }

    private void doConfigureExtensions(IExtensionPointRegistry iExtensionPointRegistry, Properties properties) {
        this.extensionRegistry = new Hashtable();
        String string = properties.getProperty("dsitracer.debug");
        if (string != null) {
            TraceServerLog.setInternalDebugging(TraceServerLog.toBoolean(string, true));
        }
        string = properties.getProperty(CONFIG_ACTIVATE_EXTENSION, EMPTY_STRING);
        StringTokenizer stringTokenizer = new StringTokenizer(string, ",", false);
        while (stringTokenizer.hasMoreTokens()) {
            String string2 = stringTokenizer.nextToken().trim();
            if (string2 == null || string2.length() == 0) continue;
            TraceServerLog.debug("Parsing extension named \"" + string2 + "\".");
            this.parseExtension(iExtensionPointRegistry, properties, string2);
        }
    }

    private IRunnableExtension parseExtension(IExtensionPointRegistry iExtensionPointRegistry, Properties properties, String string) {
        IRunnableExtension iRunnableExtension = this.extensionRegistryGet(string);
        if (iRunnableExtension != null) {
            TraceServerLog.debug("Extension \"" + string + "\" was already parsed.");
            return iRunnableExtension;
        }
        String string2 = CONFIG_EXTENSION_PREFIX + string;
        URLClassLoader uRLClassLoader = null;
        try {
            String string3 = OptionConverter.findAndSubst(string2 + ".jar", properties);
            if (string3 != null) {
                URL[] uRLArray = new URL[]{new URL("file", EMPTY_STRING, string3.trim())};
                uRLClassLoader = URLClassLoader.newInstance(uRLArray);
            }
        }
        catch (Exception exception) {
            TraceServerLog.warn("Opening extension library faild", exception);
            uRLClassLoader = null;
        }
        iRunnableExtension = (IRunnableExtension)OptionConverter.instantiateByKey(properties, string2, de.audi.tghu.dsitrace.IRunnableExtension.class, null, uRLClassLoader);
        if (iRunnableExtension == null) {
            TraceServerLog.error("Could not instantiate extension named \"" + string + "\".");
            return null;
        }
        try {
            this.setExtensionProperties(iExtensionPointRegistry, iRunnableExtension, properties, string2 + ".");
            TraceServerLog.debug("Extension named \"" + string + "\" activated.");
        }
        catch (Exception exception) {
            TraceServerLog.error("Could not start extension named \"" + string + "\", execption thrown: " + exception.getClass().getName() + " - " + exception.getMessage());
            return null;
        }
        this.extensionRegistryPut(iRunnableExtension, string);
        return iRunnableExtension;
    }

    void extensionRegistryPut(IRunnableExtension iRunnableExtension, String string) {
        this.extensionRegistry.put(string, iRunnableExtension);
    }

    IRunnableExtension extensionRegistryGet(String string) {
        return (IRunnableExtension)this.extensionRegistry.get(string);
    }

    public IRunnableExtension getExtension(String string, Class clazz) {
        IRunnableExtension iRunnableExtension = null;
        if (string != null) {
            iRunnableExtension = this.extensionRegistryGet(string);
        } else {
            Iterator iterator = this.extensionRegistry.values().iterator();
            while (iterator.hasNext()) {
                IRunnableExtension iRunnableExtension2 = (IRunnableExtension)iterator.next();
                if (clazz.isInstance(iRunnableExtension2)) {
                    return iRunnableExtension2;
                }
            }
        }
        if (iRunnableExtension != null && clazz.isInstance(iRunnableExtension)) {
            return iRunnableExtension;
        }
        return null;
    }

    private void setExtensionProperties(IExtensionPointRegistry iExtensionPointRegistry, IRunnableExtension iRunnableExtension, Properties properties, String string) throws Exception {
        Properties properties2 = new Properties();
        int n = string.length();
        Enumeration enumeration = properties.propertyNames();
        while (enumeration.hasMoreElements()) {
            String string2 = (String)enumeration.nextElement();
            if (string2.startsWith(string)) {
                if (string2.indexOf(46, n + 1) > 0) {
                    continue;
                }
                String string3 = OptionConverter.findAndSubst(string2, properties);
                string2 = string2.substring(n);
                properties2.setProperty(string2, string3);
            }
        }
        iRunnableExtension.start(iExtensionPointRegistry, properties2);
    }

    private void logError(String string, Throwable throwable) {
        TraceServerLog.error(string, throwable);
    }

    private void log(String string) {
        TraceServerLog.debug(string);
    }

    public void printScopeConfiguration(PrintWriter printWriter) {
        printWriter.println("==========[DSITracer.ScopeSettings]==========");
        if (this.table != null && this.table.size() > 0) {
            Object[] objectArray = this.table.keys();
            Object[] objectArray2 = this.table.values();
            for (int i = 0, n = objectArray.length; i < n; ++i) {
                printWriter.print((String)objectArray[i]);
                printWriter.print("=");
                printWriter.println(((Settings)objectArray2[i]).toDefString());
            }
        } else {
            printWriter.println("all scopes off");
        }
        printWriter.flush();
    }


    static final class Settings {
        static final String VALUE_OFF = "off";
        static final String VALUE_SMALL = "small";
        static final String VALUE_FULL = "full";
        public static final String[] VALUES = new String[]{"off", "small", "full"};
        public static final int FORMAT_OFF = 0;
        public static final int FORMAT_SMALL = 1;
        public static final int FORMAT_FULL = 2;
        private boolean bUseAllConfig;
        private int[] aIdFormatList;
        private String definitionString = "";

        public Settings(String string) {
            if (string != null) {
                this.definitionString = string;
                if (Character.isDigit(string.charAt(0))) {
                    this.bUseAllConfig = false;
                    StringTokenizer stringTokenizer = new StringTokenizer(string, ",", false);
                    this.aIdFormatList = new int[stringTokenizer.countTokens() * 2];
                    int n = 0;
                    while (stringTokenizer.hasMoreTokens()) {
                        String string2 = stringTokenizer.nextToken();
                        int n2 = string2.indexOf(58);
                        if (n2 != -1) {
                            this.aIdFormatList[n] = Integer.parseInt(string2.substring(0, n2));
                            this.aIdFormatList[n + 1] = this.toFormat(string2.substring(n2 + 1));
                        }
                        n += 2;
                    }
                } else {
                    this.bUseAllConfig = true;
                    this.aIdFormatList = new int[1];
                    this.aIdFormatList[0] = this.toFormat(string);
                }
            }
        }

        public static Settings parse(String string) throws Exception {
            Settings settings = new Settings(string);
            return settings;
        }

        public String toDefString() {
            return this.definitionString;
        }

        private int toFormat(String string) {
            if (VALUE_FULL.equals(string)) {
                return 2;
            }
            if (VALUE_SMALL.equals(string)) {
                return 1;
            }
            return 0;
        }

        public int getFormat(String string) {
            if (this.bUseAllConfig) {
                return this.aIdFormatList[0];
            }
            try {
                int n = Integer.parseInt(string);
                for (int i = 0; i < this.aIdFormatList.length; i += 2) {
                    if (this.aIdFormatList[i] == n) {
                        return this.aIdFormatList[i + 1];
                    }
                }
            }
            catch (Exception exception) {
                // empty catch block
            }
            return 0;
        }

        public int getFormat(int n) {
            if (this.bUseAllConfig) {
                return this.aIdFormatList[0];
            }
            for (int i = 0; i < this.aIdFormatList.length; i += 2) {
                if (this.aIdFormatList[i] == n) {
                    return this.aIdFormatList[i + 1];
                }
            }
            return 0;
        }

        public boolean isActive(String string) {
            return this.getFormat(string) != 0;
        }

        public String toString() {
            if (this.bUseAllConfig) {
                return "all=" + VALUES[this.aIdFormatList[0]];
            }
            StringBuffer stringBuffer = new StringBuffer();
            for (int i = 0; i < this.aIdFormatList.length; i += 2) {
                if (i > 0) {
                    stringBuffer.append(",");
                }
                stringBuffer.append(this.aIdFormatList[i]);
                stringBuffer.append("=");
                stringBuffer.append(VALUES[this.aIdFormatList[i + 1]]);
            }
            return stringBuffer.toString();
        }
    }

    static final class OptionConverter {
        static String DELIM_START = "${";
        static char DELIM_STOP = (char)125;
        static int DELIM_START_LEN = 2;
        static int DELIM_STOP_LEN = 1;

        private OptionConverter() {
        }

        public static String findAndSubst(String string, Properties properties) {
            String string2 = properties.getProperty(string);
            if (string2 == null) {
                return null;
            }
            try {
                return OptionConverter.substVars(string2, properties);
            }
            catch (IllegalArgumentException illegalArgumentException) {
                TraceServerLog.error("Bad option value [" + string2 + "].", illegalArgumentException);
                return string2;
            }
        }

        public static String substVars(String val, Properties props) throws IllegalArgumentException {
            StringBuffer sbuf = new StringBuffer();
            int i = 0;
            int j, k;
            while (true) {
                j = val.indexOf(DELIM_START, i);
                if (j == -1) {
                    if (i == 0) {
                        return val;
                    } else {
                        sbuf.append(val.substring(i, val.length()));
                        return sbuf.toString();
                    }
                } else {
                    sbuf.append(val.substring(i, j));
                    k = val.indexOf(DELIM_STOP, j);
                    if (k == -1) {
                        throw new IllegalArgumentException('"' + val + "\" has no closing brace. Opening brace at position " + j + '.');
                    } else {
                        j += DELIM_START_LEN;
                        String key = val.substring(j, k);
                        String replacement = getSystemProperty(key, null);
                        if (replacement == null && props != null) {
                            replacement = props.getProperty(key);
                        }
                        if (replacement != null) {
                            String recursiveReplacement = substVars(replacement, props);
                            sbuf.append(recursiveReplacement);
                        }
                        i = k + DELIM_STOP_LEN;
                    }
                }
            }
        }

        public static Object instantiateByKey(Properties properties, String string, Class clazz, Object object, ClassLoader classLoader) {
            String string2 = OptionConverter.findAndSubst(string, properties);
            if (string2 == null) {
                TraceServerLog.error("Could not find value for key " + string);
                return object;
            }
            return OptionConverter.instantiateByClassName(string2.trim(), clazz, object, classLoader);
        }

        public static Object instantiateByClassName(String string, Class clazz, Object object, ClassLoader classLoader) {
            if (string != null) {
                try {
                    Class clazz2;
                    if (classLoader != null) {
                        clazz2 = classLoader.loadClass(string);
                    } else {
                        clazz2 = Class.forName(string);
                    }
                    if (!clazz.isAssignableFrom(clazz2)) {
                        TraceServerLog.error("A \"" + string + "\" object is not assignable to a \"" + clazz.getName() + "\" variable.");
                        TraceServerLog.error("The class \"" + clazz.getName() + "\" was loaded by ");
                        TraceServerLog.error("[" + clazz.getClassLoader() + "] whereas object of type ");
                        TraceServerLog.error("\"" + clazz2.getName() + "\" was loaded by [" + clazz2.getClassLoader() + "].");
                        return object;
                    }
                    return clazz2.newInstance();
                }
                catch (Exception exception) {
                    TraceServerLog.error("Could not instantiate class [" + string + "].", exception);
                }
            }
            return object;
        }

        public static String getSystemProperty(String string, String string2) {
            try {
                return System.getProperty(string, string2);
            }
            catch (Throwable throwable) {
                TraceServerLog.debug("Was not allowed to read system property \"" + string + "\".");
                return string2;
            }
        }
    }
}

