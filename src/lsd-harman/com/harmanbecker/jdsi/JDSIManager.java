/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIChannel;
import com.harmanbecker.dsi.base.DSIChannelImpl;
import com.harmanbecker.dsi.base.DSIDiagnose;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIProperties;
import com.harmanbecker.dsi.base.DSIStreamFactory;
import com.harmanbecker.dsi.base.QMPTransport;
import com.harmanbecker.dsi.base.SocketTransport;
import com.harmanbecker.jdsi.IDSIActivator;
import com.harmanbecker.jdsi.IDSIComponentList;
import com.harmanbecker.jdsi.JDSIComponentList;
import com.harmanbecker.jdsi.impl.JDSIProperties;
import java.io.FileWriter;
import java.io.IOException;
import java.io.OutputStreamWriter;
import java.io.StringWriter;
import java.io.Writer;
import java.util.LinkedList;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.info.DSIInfo;
import com.harmanbecker.dsi.base.Transport;

public class JDSIManager
implements DSIManager {
    private final String SCOPE = "JDSI_Activator";
    public int[] counters = new int[5];
    LinkedList serviceAdapters;
    LinkedList internalListeners;
    DSIChannel channelSystem = null;
    DSIChannel channelExtA = null;
    DSILog log = null;
    private boolean enabledDebug = false;
    IDSIActivator parent;
    DSIDiagnose diagnose;
    JDSIManagerTimer managerTimer = null;
    IDSIComponentList components;
    String channelSocketIPSystem;
    int channelSocketPortSystem;
    String channelMsgPassingChannelNameSystem;
    String channelSocketIPExtA;
    int channelSocketPortExtA;
    String channelMsgPassingChannelNameExtA;
    int handleCounter;
    int logLevel = -1;
    private DSIStreamFactory streamFactory;
    public static final String MSG_PASSING_CHANNEL_NAME = "/dev/dsi/data";

    public String getInfo() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("JDSIManager[");
        stringWriter.write("dbg:" + DSIProperties.getLogLevel());
        stringWriter.write("/");
        stringWriter.write("il:" + this.getInternalListenerCount());
        stringWriter.write("/");
        stringWriter.write("sa:" + this.getServiceAdapterCount());
        stringWriter.write("]");
        stringWriter.write(this.outInternalListenerInfo());
        return stringWriter.toString();
    }

    public boolean isDebugEnabled() {
        return this.enabledDebug;
    }

    public JDSIManager(IDSIActivator iDSIActivator) {
        this.parent = iDSIActivator;
        this.handleCounter = 0;
        this.log = null;
        this.createServiceAdapterList();
        this.createInternalListenerList();
        this.channelSystem = null;
        this.channelExtA = null;
        this.components = new JDSIComponentList(this);
        this.channelSocketIPSystem = "127.0.0.1";
        this.channelSocketPortSystem = 10001;
        this.channelMsgPassingChannelNameSystem = MSG_PASSING_CHANNEL_NAME;
        this.channelSocketIPExtA = "127.0.0.1";
        this.channelSocketPortExtA = 10002;
        this.channelMsgPassingChannelNameExtA = "/dev/dsi/data_EXT_A";
        if (DSIProperties.useDiagnose1() && null != DSIProperties.getDiagnose1Logfilename()) {
            System.out.println("starting with diagnose1");
            this.managerTimer = new JDSIManagerTimer(this, 100L, 100, DSIProperties.getDiagnose1Logfilename());
            this.managerTimer.start();
        }
        this.streamFactory = new DSIStreamFactory();
        DSIInfo dSIInfo = new DSIInfo();
        System.out.println(dSIInfo.toString());
        try {
            String string = JDSIProperties.getPropertyLogLevel();
            Integer.valueOf(string);
            if (null != string && Integer.parseInt(string) >= 3) {
                this.enabledDebug = true;
            }
        }
        catch (NumberFormatException numberFormatException) {
            this.enabledDebug = false;
        }
    }

    public DSIStreamFactory getStreamFactory() {
        return this.streamFactory;
    }

    public synchronized int generateHandle() {
        ++this.handleCounter;
        return this.handleCounter;
    }

    public void ERR(String string) {
        DSILog.getInstance().write(1, "JDSI_Activator", string);
    }

    public void ERR(Throwable throwable) {
        DSILog.getInstance().write(1, "JDSI_Activator", throwable.getMessage());
    }

    public void WARNING(String string) {
        DSILog.getInstance().write(2, "JDSI_Activator", string);
    }

    public void INFO(String string) {
        DSILog.getInstance().write(3, "JDSI_Activator", string);
    }

    public void DBG(String string) {
        DSILog.getInstance().write(4, "JDSI_Activator", string);
    }

    private boolean isMsgPassingUsed() {
        boolean b = false;
        final String propertyOSArch = DSIProperties.getPropertyOSArch();
        if (null != propertyOSArch) {
            System.out.println("prop os.arch : " + propertyOSArch);
            this.INFO("prop os.arch : " + propertyOSArch);
            if (propertyOSArch.equals("sh4")) {
                b = true;
            }
        }
        if (JDSIProperties.isPropertyUse3SoftOsgi()) {
            System.out.println("prop jdsi.3SoftOSGi : true");
            this.INFO("prop jdsi.3SoftOSGi : true");
        }
        else {
            System.out.println("prop jdsi.3SoftOSGi : false");
            this.INFO("prop jdsi.3SoftOSGi : false");
        }
        if (JDSIProperties.isPropertyNoTrace()) {
            System.out.println("trace in TraceClient disabled!");
        }
        if (JDSIProperties.isPropertyNoDispatcher()) {
            System.out.println("DSI dispatcher disabled!");
        }
        if (JDSIProperties.isPropertyNoStateReflection()) {
            System.out.println("state reflection disabled!");
        }
        String s = "";
        final String propertyDsiChannel = DSIProperties.getPropertyDsiChannel();
        if (null != propertyDsiChannel && 0 < propertyDsiChannel.length()) {
            final String lowerCase = propertyDsiChannel.toLowerCase();
            if (lowerCase.startsWith("msgpassing")) {
                b = true;
                if (0 < lowerCase.indexOf(":") && false == lowerCase.endsWith(":")) {
                    final String substring = lowerCase.substring(lowerCase.indexOf(":") + 1);
                    if (substring.charAt(0) == '/') {
                        this.channelMsgPassingChannelNameSystem = substring;
                    }
                }
            }
            else if (lowerCase.startsWith("socket")) {
                b = false;
                if (0 < lowerCase.indexOf(":") && false == lowerCase.endsWith(":")) {
                    final String substring2 = lowerCase.substring(lowerCase.indexOf(":") + 1);
                    if (0 < substring2.indexOf(",")) {
                        final String substring3 = substring2.substring(0, substring2.indexOf(","));
                        final String substring4 = substring2.substring(substring2.indexOf(",") + 1);
                        if (0 < substring3.length() && 0 < Integer.parseInt(substring4)) {
                            this.channelSocketIPSystem = substring3;
                            this.channelSocketPortSystem = Integer.parseInt(substring4);
                        }
                    }
                }
            }
        }
        final String propertyDsiChannelExtA = DSIProperties.getPropertyDsiChannelExtA();
        if (null != propertyDsiChannelExtA && 0 < propertyDsiChannelExtA.length()) {
            final String lowerCase2 = propertyDsiChannelExtA.toLowerCase();
            if (lowerCase2.startsWith("msgpassing")) {
                b = true;
                if (0 < lowerCase2.indexOf(":") && false == lowerCase2.endsWith(":")) {
                    final String substring5 = lowerCase2.substring(lowerCase2.indexOf(":") + 1);
                    if (substring5.charAt(0) == '/') {
                        this.channelMsgPassingChannelNameExtA = substring5;
                    }
                }
                s = this.channelMsgPassingChannelNameExtA;
            }
            else if (lowerCase2.startsWith("socket")) {
                b = false;
                if (0 < lowerCase2.indexOf(":") && false == lowerCase2.endsWith(":")) {
                    final String substring6 = lowerCase2.substring(lowerCase2.indexOf(":") + 1);
                    if (0 < substring6.indexOf(",")) {
                        final String substring7 = substring6.substring(0, substring6.indexOf(","));
                        final String substring8 = substring6.substring(substring6.indexOf(",") + 1);
                        if (0 < substring7.length() && 0 < Integer.parseInt(substring8)) {
                            this.channelSocketIPExtA = substring7;
                            this.channelSocketPortExtA = Integer.parseInt(substring8);
                        }
                    }
                }
                s = this.channelSocketIPExtA + ":" + this.channelSocketPortExtA;
            }
            if (JDSIProperties.useChannelExtA()) {
                System.out.println("using external channel A on '" + s + "' ...");
            }
        }
        return b;
    }

    public void addService(short s, int n, DSIBaseImpl dSIBaseImpl, String string, DSIListenerImpl dSIListenerImpl) {
        this.addServiceAdapter(s, n, dSIBaseImpl);
        this.addInternalListener(string, n, dSIListenerImpl);
    }

    private short getComponentType(String string) {
        return this.components.getComponentType(string);
    }

    public DSIBaseImpl getServiceAdapter(String string, int n) {
        DSIBaseImpl dSIBaseImpl = null;
        short s = this.getComponentType(string);
        if (0 != s) {
            dSIBaseImpl = this.getServiceAdapter(s, n);
        }
        return dSIBaseImpl;
    }

    public void open() {
        this.openDirect();
        this.components.addServices();
    }

    public void openDirect() {
        if (null == this.channelSystem) {
            this.getChannel(0);
        }
        if (JDSIProperties.useChannelExtA()) {
            if (null == this.channelExtA) {
                this.getChannel(1);
            }
        } else {
            this.channelExtA = null;
        }
    }

    public void close() {
        this.removeServiceAdapters();
        this.removeInternalListeners();
        if (null != this.channelSystem) {
            this.channelSystem.interrupt();
            this.channelSystem = null;
        }
        if (null != this.channelExtA) {
            this.channelExtA.interrupt();
            this.channelExtA = null;
        }
        if (null != this.log) {
            this.log.stop();
            this.log = null;
        }
        this.handleCounter = 0;
        if (null != this.managerTimer) {
            this.managerTimer.interrupt();
            this.managerTimer = null;
        }
    }

    public boolean isOpen() {
        if (this.getServiceAdapterCount() == this.getInternalListenerCount() && 0 < this.getServiceAdapterCount()) {
            return true;
        }
        return false;
    }

    public boolean addListener(String string, int n, DSIListener dSIListener) throws DSINonFatalException {
        DSIListenerImpl dSIListenerImpl = this.getInternalListener(string, n);
        if (null == dSIListenerImpl) {
            throw new DSINonFatalException("failed adding listener '" + string + "' - listener not available!");
        }
        dSIListenerImpl.addListener(dSIListener);
        return true;
    }

    public void removeListener(String string, int n, DSIListener dSIListener) throws DSINonFatalException {
        if (null == string) {
            throw new DSINonFatalException("failed removing listener - no listener class is given!");
        }
        DSIListenerImpl dSIListenerImpl = this.getInternalListener(string, n);
        if (null == dSIListenerImpl) {
            throw new DSINonFatalException("failed removing listener '" + string + "' - internal listeners not available!");
        }
        dSIListenerImpl.removeListener(dSIListener);
    }

    public DSIChannel getChannel(int n) {
        if (0 == n) {
            return this.getChannelSystem();
        }
        if (1 == n) {
            return this.getChannelExtA();
        }
        return null;
    }

    private DSIChannel getChannelSystem() {
        if (null == this.channelSystem) {
            if (this.isMsgPassingUsed()) {
                this.channelSystem = new DSIChannelImpl(this, new QMPTransport(this.channelMsgPassingChannelNameSystem, DSIChannelImpl.trialCounter, DSIChannelImpl.trialTimeout));
                System.out.println("msgpassing channel opened on " + this.channelMsgPassingChannelNameSystem);
                this.INFO("msgpassing channel opend on " + this.channelMsgPassingChannelNameSystem);
            } else {
                this.channelSystem = new DSIChannelImpl(this, new SocketTransport(this.channelSocketIPSystem, this.channelSocketPortSystem, DSIChannelImpl.trialCounter, DSIChannelImpl.trialTimeout));
                System.out.println("socket channel opend on " + this.channelSocketIPSystem + ":" + this.channelSocketPortSystem);
                this.INFO("socket channel opend on " + this.channelSocketIPSystem + ":" + this.channelSocketPortSystem);
            }
            this.channelSystem.start();
        }
        return this.channelSystem;
    }

    private DSIChannel getChannelExtA() {
        if (false == JDSIProperties.useChannelExtA()) {
            return null;
        }
        if (null == this.channelExtA) {
            if (this.isMsgPassingUsed()) {
                this.channelExtA = new DSIChannelImpl(this, new QMPTransport(this.channelMsgPassingChannelNameExtA, DSIChannelImpl.trialCounter, DSIChannelImpl.trialTimeout));
                System.out.println("'Ext A' msgpassing channel opened on " + this.channelMsgPassingChannelNameExtA);
                this.INFO("'Ext A' msgpassing channel opend on " + this.channelMsgPassingChannelNameExtA);
            } else {
                this.channelExtA = new DSIChannelImpl(this, new SocketTransport(this.channelSocketIPExtA, this.channelSocketPortExtA, DSIChannelImpl.trialCounter, DSIChannelImpl.trialTimeout));
                System.out.println("'Ext A' socket channel opend on " + this.channelSocketIPExtA + ":" + this.channelSocketPortExtA);
                this.INFO("'Ext A' socket channel opend on " + this.channelSocketIPExtA + ":" + this.channelSocketPortExtA);
            }
            if (3 == this.channelExtA.getChannelState()) {
                this.channelExtA.start();
            } else {
                this.channelExtA.interrupt();
                this.channelExtA = null;
            }
        }
        return this.channelExtA;
    }

    public DSIDiagnose getDiagnose() {
        return this.diagnose;
    }

    public DSILog getLog() {
        if (null == this.log) {
            this.log = new DSILog();
            this.log.start();
        }
        return this.log;
    }

    private void createServiceAdapterList() {
        if (null == this.serviceAdapters) {
            this.serviceAdapters = new LinkedList();
        }
    }

    private int getServiceAdapterCount() {
        if (null != this.serviceAdapters) {
            return this.serviceAdapters.size();
        }
        return 0;
    }

    private void addServiceAdapter(short s, int n, DSIBaseImpl dSIBaseImpl) {
        if (null == this.serviceAdapters) {
            this.createServiceAdapterList();
        }
        this.updateCounter(0);
        this.serviceAdapters.add(dSIBaseImpl);
    }

    private void removeServiceAdapters() {
        if (null == this.serviceAdapters) {
            this.createServiceAdapterList();
        }
        if (null != this.serviceAdapters) {
            this.serviceAdapters.clear();
        }
    }

    public DSIBaseImpl getServiceAdapter(final short n, final int n2) {
        DSIBaseImpl dsiBaseImpl = null;
        if (null != this.serviceAdapters) {
            int serviceAdapterCount = this.getServiceAdapterCount();
            DSIBaseImpl dsiBaseImpl2;
            for (int i = 0; i < serviceAdapterCount; ++i) {
                this.updateCounter(1);
                dsiBaseImpl2 = (DSIBaseImpl)this.serviceAdapters.get(i);
                if (dsiBaseImpl2.getComponentType() == n && dsiBaseImpl2.getInstanceNumber() == n2) {
                    dsiBaseImpl = dsiBaseImpl2;
                }
            }
        }
        return dsiBaseImpl;
    }

    private void createInternalListenerList() {
        if (null == this.internalListeners) {
            this.internalListeners = new LinkedList();
        }
    }

    private int getInternalListenerCount() {
        if (null != this.internalListeners) {
            return this.internalListeners.size();
        }
        return 0;
    }

    private String outInternalListenerInfo() {
        StringWriter stringWriter = new StringWriter();
        if (null != this.internalListeners) {
            int n = this.getInternalListenerCount();
            DSIListenerImpl dSIListenerImpl;
            for (int i = 0; i < n; ++i) {
                this.updateCounter(3);
                dSIListenerImpl = (DSIListenerImpl)this.internalListeners.get(i);
                stringWriter.write("\n " + dSIListenerImpl.getInfo());
            }
        } else {
            stringWriter.write("- no internal listeners installed -");
        }
        return stringWriter.toString();
    }

    private void addInternalListener(String string, int n, DSIListenerImpl dSIListenerImpl) {
        if (null == this.internalListeners) {
            this.createInternalListenerList();
        }
        this.updateCounter(2);
        dSIListenerImpl.setListenerClass(string);
        dSIListenerImpl.setInstanceNumber(n);
        this.internalListeners.add(dSIListenerImpl);
    }

    private void removeInternalListeners() {
        if (null != this.internalListeners) {
            this.internalListeners.clear();
        }
    }

    private DSIListenerImpl getInternalListener(final String s, final int n) {
        if (null != this.internalListeners) {
            int internalListenerCount = this.getInternalListenerCount();
            DSIListenerImpl dsiListenerImpl;
            for (int i = 0; i < internalListenerCount; ++i) {
                this.updateCounter(3);
                dsiListenerImpl = (DSIListenerImpl)this.internalListeners.get(i);
                if (dsiListenerImpl.getListenerClass().equals(s) && dsiListenerImpl.getInstanceNumber() == n) {
                    return dsiListenerImpl;
                }
            }
        }
        return null;
    }

    public DSIListenerImpl getInternalListener(final short n, final int n2) {
        if (null != this.internalListeners) {
            int internalListenerCount = this.getInternalListenerCount();
            DSIListenerImpl dsiListenerImpl;
            for (int i = 0; i < internalListenerCount; ++i) {
                this.updateCounter(3);
                dsiListenerImpl = (DSIListenerImpl)this.internalListeners.get(i);
                if (dsiListenerImpl.getComponentType() == n && dsiListenerImpl.getInstanceNumber() == n2) {
                    return dsiListenerImpl;
                }
            }
        }
        return null;
    }

    private void updateCounter(final int n) {
        ++this.counters[n];
    }

    public String toStringCommunication() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("channelSystem : " + this.channelSystem.toString() + "\n");
        if (null != this.channelExtA) {
            stringWriter.write("channelExtA : " + this.channelExtA.toString() + "\n");
        }
        stringWriter.write(this.streamFactory.toString());
        return stringWriter.toString();
    }

    public String getDiagnosticInfo() {
        String diagnosticValuesStreamFactory;
        final StringWriter stringWriter = new StringWriter();
        diagnosticValuesStreamFactory = this.getDiagnosticValuesStreamFactory();
        if (null != diagnosticValuesStreamFactory) {
            stringWriter.write(diagnosticValuesStreamFactory + ";#;");
        }
        diagnosticValuesStreamFactory = this.getDiagnosticValuesChannelSystem();
        if (null != diagnosticValuesStreamFactory) {
            stringWriter.write(diagnosticValuesStreamFactory + ";#;");
        }
        diagnosticValuesStreamFactory = this.getDiagnosticValuesChannelExtA();
        if (null != diagnosticValuesStreamFactory) {
            stringWriter.write(diagnosticValuesStreamFactory + ";#;");
        }
        return stringWriter.toString();
    }

    public String getDiagnosticValuesStreamFactory() {
        if (null != this.streamFactory) {
            return this.streamFactory.toString();
        }
        return null;
    }

    public String getDiagnosticValuesChannelSystem() {
        if (null != this.channelSystem) {
            return this.channelSystem.toString();
        }
        return null;
    }

    public String getDiagnosticValuesChannelExtA() {
        if (null != this.channelExtA) {
            return this.channelExtA.toString();
        }
        return null;
    }

    public int getServicePrio(short s, int n) {
        if (null != this.components) {
            return this.components.getServicePrio(s, n);
        }
        return 0;
    }

    public static class JDSIManagerTimer
    extends Thread {
        long timeNextEvent = 0L;
        boolean stateActive = false;
        JDSIManager myManager = null;
        StringWriter strBuffer = new StringWriter();
        long delaySleep = 100L;
        int counterDefault = 100;
        String logFilename = null;
        boolean firstOut = true;

        public JDSIManagerTimer(JDSIManager jDSIManager, long l, int n, String string) {
            super("JDSIManagerTimer");
            this.myManager = jDSIManager;
            this.delaySleep = l;
            this.counterDefault = n;
            this.logFilename = string;
        }

        public void start() {
            this.setPriority(4);
            this.stateActive = true;
            super.start();
        }

        public void interrupt() {
            this.stateActive = false;
            super.interrupt();
        }

        public void run() {
            int n = this.counterDefault;
            while (true) {
                if (!this.stateActive) {
                    this.printDiagnosticInfo();
                    this.interrupt();
                    break;
                }
                this.addDiagnosticInfo(this.myManager.getDiagnosticInfo());
                --n;
                if (0 > n) {
                    this.printDiagnosticInfo();
                    n = this.counterDefault;
                }
                try {
                    Thread.sleep(this.delaySleep);
                }
                catch (final InterruptedException ex) {}
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        private void addDiagnosticInfo(String string) {
            if (null != string) {
                synchronized (this.strBuffer) {
                    this.strBuffer.write(System.currentTimeMillis() + ";#;" + string + "\n");
                }
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        private void printDiagnosticInfo() {
            this.myManager.DBG("print diagnostic info");
            String string = "";
            synchronized (this.strBuffer) {
                string = this.strBuffer.toString();
                this.strBuffer = null;
                this.strBuffer = new StringWriter();
            }
            try {
                final FileWriter fileWriter = new FileWriter(this.logFilename, this.firstOut ? false : true);
                fileWriter.write(string);
                fileWriter.close();
            }
            catch (final IOException ex) {
                this.myManager.ERR(ex.getMessage());
            }
            this.firstOut = false;
        }
    }
}

