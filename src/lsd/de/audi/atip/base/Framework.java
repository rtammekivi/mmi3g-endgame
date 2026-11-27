/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.base;

import de.audi.atip.base.FrameworkActionProxyImpl;
import de.audi.atip.base.StartupManager;
import de.audi.atip.error.ErrorActivator;
import de.audi.atip.error.ErrorManager;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.irc.InfotainmentRecorder;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.log.MessageFactory;
import de.audi.atip.power.PowerManager;
import de.audi.atip.statemachine.SMInterpreter;
import de.audi.atip.statemachine.ap.SDSManagerActionProxy;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysAppActivator;
import de.audi.atip.timer.TimerDispatcher;
import de.audi.tghu.diag.DiagnosisActivator;
import de.audi.tghu.diag.DiagnosisApp;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.tghu.fwkbd.KbdActivator;
import de.audi.tghu.iconrenderer.IconRendererActivator;
import de.audi.tghu.irc.IrcActivator;
import de.audi.tghu.jdsi.JDSIActivator;
import de.audi.tghu.jdsi.JDSIManager;
import de.audi.tghu.lang.LanguageActivator;
import de.audi.tghu.lang.LanguageManager;
import de.audi.tghu.log.LogActivator;
import de.audi.tghu.log.MessageFactoryImpl;
import de.audi.tghu.msg.MessageDistributorImpl;
import de.audi.tghu.msg.MsgActivator;
import de.audi.tghu.power.PowerActivator;
import de.audi.tghu.sds.SDSVCHandlerActivator;
import de.audi.tghu.smi.SMIActivator;
import de.audi.tghu.storage.StorageActivator;
import de.audi.tghu.update.CustomerUpdateActivator;
import de.audi.tghu.update.CustomerUpdateManager;
import java.io.BufferedInputStream;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.Enumeration;
import java.util.Properties;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.InvalidSyntaxException;
import org.dsi.ifc.base.DSIListener;

public class Framework
implements BundleActivator {
    private static final int LOG_BUNDLE_ID = 31;
    private static BundleContext bc;
    private static MessageFactory msgFactory;
    public static final String LOG_FRAMEWORK_NAME = "Fw.Framework";

    public static final boolean isQNX() {
        return System.getProperty("os.name").indexOf("QNX") >= 0;
    }

    public static final boolean isWindows() {
        return !Framework.isQNX();
    }

    private void loadProperties(InputStream inputStream) throws IOException {
        Properties properties = new Properties();
        properties.load(inputStream);
        Enumeration enumeration = properties.keys();
        while (enumeration.hasMoreElements()) {
            String string = (String)enumeration.nextElement();
            if (System.getProperty(string) == null) {
                System.setProperty(string, properties.getProperty(string));
            }
        }
    }

    protected ClassLoader getResourceClassLoader() {
        return this.getClass().getClassLoader() != null ? this.getClass().getClassLoader() : ClassLoader.getSystemClassLoader();
    }

    private final void initLogMessages() {
        final LogChannel logChannel = getLogChannel("Ext.Benchmark");
        final LogChannel logChannel2 = getLogChannel("Fw.Log.Main");
        logChannel.log(1000000, "initLogMessages()");
        InputStream resourceAsStream = this.getResourceClassLoader().getResourceAsStream("resources/ATIPImpl/message.data");
        if (resourceAsStream != null) {
            getMessageFactory().initLogMessagesFromData(resourceAsStream, 31, "resources/ATIPImpl/message.data");
        }
        else {
            final InputStream resourceAsStream2 = this.getResourceClassLoader().getResourceAsStream("resources/ATIPImpl/message.properties");
            if (resourceAsStream2 != null) {
                getMessageFactory().initLogMessagesFromProperties(resourceAsStream2, 31);
            }
        }
        logChannel2.log(10000, 2031616);
        resourceAsStream = this.getResourceClassLoader().getResourceAsStream("resources/ATIPFramework/message.data");
        if (resourceAsStream != null) {
            getMessageFactory().initLogMessagesFromData(resourceAsStream, 30, "resources/ATIPFramework/message.data");
        }
        else {
            final InputStream resourceAsStream4 = this.getResourceClassLoader().getResourceAsStream("resources/ATIPFramework/message.properties");
            if (resourceAsStream4 != null) {
                getMessageFactory().initLogMessagesFromProperties(resourceAsStream4, 30);
            }
        }
        logChannel.log(1000000, 2031751);
        logChannel2.log(10000, 1966080);
    }

    private final void initProperties() {
        String property = System.getProperty("atip.properties");
        if (property != null) {
            try {
                final BufferedInputStream bufferedInputStream = new BufferedInputStream(new FileInputStream(property));
                this.loadProperties(bufferedInputStream);
                bufferedInputStream.close();
            }
            catch (final IOException ex) {
                property = null;
            }
        }
        InputStream resourceAsStream = this.getResourceClassLoader().getResourceAsStream("resources/atip.properties");
        if (resourceAsStream != null) {
            try {
                this.loadProperties(resourceAsStream);
                resourceAsStream.close();
            }
            catch (final IOException ex2) {
                resourceAsStream = null;
            }
        }
    }

    private void logProperty(String string) {
        System.out.print(string);
        System.out.print(": ");
        System.out.println(System.getProperty(string, "???"));
    }

    private void logVersion() {
        this.logProperty("DSIVersion");
        this.logProperty("DSISource");
        this.logProperty("DSI-Build-Version");
        this.logProperty("ReleaseLabel");
    }

    private static void logCallStack(String string) {
    }

    public static BundleContext getBundleContext() {
        return bc;
    }

    public static LogChannelFactory getLogChannelFactory() {
        try {
            LogChannelFactory logChannelFactory = LogActivator.getService();
            if (logChannelFactory == null) {
                System.out.println("LogFactory is null!");
            }
            return logChannelFactory;
        }
        catch (Exception exception) {
            System.out.println("Lastmode-Activator of LoggingService failed! ");
            exception.printStackTrace();
            return null;
        }
    }

    public static MessageFactory getMessageFactory() {
        return msgFactory;
    }

    public static LogChannel getLogChannel(String string) {
        return Framework.getLogChannelFactory().getLogChannel(string);
    }

    public static PowerManager getPowerManager() {
        try {
            Framework.logCallStack("Framework.getPowerManager()");
            return PowerActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031752, (Throwable)exception);
            return null;
        }
    }

    public static InfotainmentRecorder getInfotainmentrecorder() {
        try {
            Framework.logCallStack("Framework.getInfotainmentrecorder()");
            return IrcActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031753, (Throwable)exception);
            return null;
        }
    }

    public static MessageDistributorImpl getMessageDistributor() {
        try {
            Framework.logCallStack("Framework.getMessageDistributor()");
            return MsgActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031754, (Throwable)exception);
            return null;
        }
    }

    public static StorageManager getStorageManager() {
        try {
            Framework.logCallStack("Framework.getStorageManager()");
            return StorageActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031755, (Throwable)exception);
            return null;
        }
    }

    public static SDSManagerActionProxy getSDSVCHandler() {
        try {
            Framework.logCallStack("Framework.getSDSVCHandler()");
            return SDSVCHandlerActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031756, (Throwable)exception);
            return null;
        }
    }

    public static ErrorManager getErrorManager() {
        try {
            Framework.logCallStack("Framework.getErrorManager()");
            return ErrorActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031757, (Throwable)exception);
            return null;
        }
    }

    public static LanguageManager getLanguageManager() {
        try {
            Framework.logCallStack("Framework.getLanguageManager()");
            return LanguageActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031758, (Throwable)exception);
            return null;
        }
    }

    public static CustomerUpdateManager getCustomerUpdateManager() {
        try {
            Framework.logCallStack("Framework.getCustomerUpdateManager()");
            return CustomerUpdateActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031759, (Throwable)exception);
            return null;
        }
    }

    public static DiagnosisApp getDiagnosisApp() {
        try {
            Framework.logCallStack("Framework.getDiagnosisApp()");
            return DiagnosisActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031760, (Throwable)exception);
            return null;
        }
    }

    public static SMInterpreter getSMInterpreter() {
        try {
            Framework.logCallStack("Framework.getMessageDistributor()");
            return SMIActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031754, (Throwable)exception);
            return null;
        }
    }

    public static SysApp getSysApp() {
        try {
            Framework.logCallStack("Framework.getSysApp()");
            return SysAppActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031761, (Throwable)exception);
            return null;
        }
    }

    public static StartupManager getStartupManager() {
        try {
            Framework.logCallStack("Framework.getStartupManager()");
            return StartupManager.getInstance();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031762, (Throwable)exception);
            return null;
        }
    }

    public static JDSIManager getJDSIAdmin() {
        try {
            Framework.logCallStack("Framework.getJDSIAdmin()");
            return JDSIActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031763, (Throwable)exception);
            return null;
        }
    }

    public static HMIService getHMIService() {
        try {
            Framework.logCallStack("Framework.getHMIService()");
            return FwHMI.getInstance();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031764, (Throwable)exception);
            return null;
        }
    }

    public static KbdService getKeyboardService() {
        try {
            Framework.logCallStack("Framework.getKeyboardService()");
            return KbdActivator.getService();
        }
        catch (Exception exception) {
            Framework.getLogChannel(LOG_FRAMEWORK_NAME).log(1000, 2031765, (Throwable)exception);
            return null;
        }
    }

    public static void startFull() throws Exception {
        SysAppActivator.getActivator().start(bc);
        Framework.getMessageDistributor();
        LogActivator.getActivator().start(bc);
        Framework.getKeyboardService();
        KbdActivator.getActivator().start(bc);
        SMIActivator.getActivator().start(bc);
        IrcActivator.getActivator().start(bc);
        FwHMI.getInstance().start(bc);
        StorageActivator.getActivator().start(bc);
        ErrorActivator.getActivator().start(bc);
        LanguageActivator.getActivator().start(bc);
        CustomerUpdateActivator.getActivator().start(bc);
        SDSVCHandlerActivator.getActivator().start(bc);
        IconRendererActivator.getActivator().start(bc);
        FrameworkActionProxyImpl.getInstance().start(bc);
    }

    public void start(BundleContext bundleContext) throws Exception {
        bc = bundleContext;
        this.initLogMessages();
        TimerDispatcher.setLog(Framework.getLogChannel("Fw.Timer"));
        this.initProperties();
        this.logVersion();
        Framework.getSysApp();
        Framework.getErrorManager();
        Framework.getSDSVCHandler();
        Framework.getStartupManager().start();
    }

    public void stop(BundleContext bundleContext) throws Exception {
        Framework.getStartupManager().stop();
        bc = null;
    }

    public static boolean isListenerRegistered(String string, int n) {
        LogChannel logChannel = Framework.getLogChannel("Fw.JDSI.Admin");
        logChannel.log(1000000, 2031766, (Object)string, (long)n);
        String string2 = "(&(DEVICE_NAME=" + string + "Listener)(DEVICE_INSTANCE=" + n + "))";
        try {
            logChannel.log(10000000, 2031767, (Object)string2);
            if (bc.getServiceReferences((org.dsi.ifc.base.DSIListener.class).getName(), string2) != null) {
                logChannel.log(1000000, 2031768, (Object)string, (long)n);
                return true;
            }
        }
        catch (InvalidSyntaxException invalidSyntaxException) {
            logChannel.log(10000, 2031769, (Object)invalidSyntaxException, (Object)string2);
            return false;
        }
        return false;
    }

    public static boolean checkService(String string, int n) {
        return bc.getServiceReference(string) != null;
    }

    static {
        msgFactory = new MessageFactoryImpl();
    }
}

