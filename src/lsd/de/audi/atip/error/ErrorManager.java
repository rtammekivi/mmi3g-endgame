// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.error;

import java.util.Map;
import de.audi.atip.log.LogSink;
import de.audi.tghu.log.LogServImpl;
import de.audi.tghu.log.BlackBox;
import de.audi.atip.util.CommandLineExecuter;
import de.audi.atip.timer.WatchDog;
import de.audi.tghu.power.PowerNativeConnection;
import java.io.OutputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.util.zip.ZipEntry;
import java.io.PrintStream;
import java.util.zip.ZipOutputStream;
import de.audi.atip.thread.ATIPThreadPool;
import java.io.File;
import de.audi.atip.base.Framework;
import java.util.ArrayList;
import de.audi.atip.log.LogChannel;
import java.util.List;
import de.audi.atip.error.BundleInfoProvider;
import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.error.Incident;
import java.util.Properties;

public class ErrorManager
{
    private static final boolean DEBUG_INFO = true;
    private static final String dumpDirQNX = "/errlog/";
    public static final int ERROR_AFFECTED_NOTHING = 0;
    public static final int ERROR_AFFECTED_FUNCTION = 1;
    public static final int ERROR_AFFECTED_COMPONENT = 2;
    public static final int ERROR_AFFECTED_SYSTEM = 3;
    public static final int ERROR_PESISTENCE_RETRY = 0;
    public static final int ERROR_PESISTENCE_RESTART = 1;
    public static final int ERROR_PESISTENCE_RESET = 2;
    public static final int ERROR_PESISTENCE_EVER = 3;
    private static ErrorManager instance;
    private List sources;
    private List commands;
    private LogChannel log;
    private int recursionCount;
    private int sessionId;
    private int sessionDumpCount;
    private String dumpdir;
    private int maxErrlogDumps;
    private boolean discardWhenLimitExceeded;
    private boolean replaceOldErrlogs;
    
    protected ErrorManager() {
        this.sources = new ArrayList();
        this.commands = new ArrayList();
        this.log = Framework.getLogChannel("Fw.Error");
        this.recursionCount = 0;
        this.sessionId = (int)(System.currentTimeMillis() & 0xFFFFFL);
        this.sessionDumpCount = 0;
        this.dumpdir = "/tmp";
        this.maxErrlogDumps = 20;
        this.discardWhenLimitExceeded = true;
        this.replaceOldErrlogs = false;
        final String property = System.getProperty("ERROR_DUMP_MAX");
        final String property2 = System.getProperty("ERROR_DUMP_MAX_EXCEEDED");
        this.dumpdir = System.getProperty("ErrorDumpDir");
        if (this.dumpdir == null) {
            final String property3 = System.getProperty("os.name");
            if (property3 != null && property3.toLowerCase().indexOf("qnx") >= 0) {
                this.dumpdir = "/errlog/";
            }
            else {
                this.dumpdir = System.getProperty("java.io.tmpdir") + "errlog\\";
            }
        }
        new File(this.dumpdir).mkdirs();
        this.log.log(1000000, 2031823, this.dumpdir);
        if (property != null) {
            try {
                this.maxErrlogDumps = Integer.parseInt(property);
            }
            catch (final NumberFormatException ex) {
                this.maxErrlogDumps = 20;
            }
        }
        this.log.log(1000000, 2031824, this.maxErrlogDumps);
        if (property2 != null) {
            if (property2.equals("stdout")) {
                this.discardWhenLimitExceeded = false;
            }
            if (property2.equals("replace")) {
                this.replaceOldErrlogs = true;
            }
        }
        if (this.discardWhenLimitExceeded) {
            this.log.log(1000000, 2031825);
        }
        else {
            this.log.log(1000000, 2031826);
        }
        if (this.replaceOldErrlogs) {
            this.log.log(1000000, "New error dumps replace older ones");
        }
        else {
            this.log.log(1000000, "Oldest error dumps are kept");
        }
        this.sources = new ArrayList();
        this.registerDumpInfoProvider(new ThreadInfoProvider());
        this.registerDumpInfoProvider(new SystemInfoProvider());
        this.registerDumpInfoProvider(new VersionInfoProvider());
        this.registerDumpInfoProvider(new EnvInfoProvider());
        this.registerDumpInfoProvider(new BlackBoxProvider());
        this.registerDumpInfoProvider(new BundleInfoProvider());
        ATIPThreadPool.getDefault().execute(new Runnable() {
            public void run() {
                final LogChannel logChannel = Framework.getLogChannel("Ext.Benchmark");
                Thread.currentThread().setName(Thread.currentThread().getName() + "JVM Heap Logger");
                while (true) {
                    try {
                        Thread.sleep(5000L);
                    }
                    catch (final InterruptedException ex) {
                        Thread.interrupted();
                    }
                    logChannel.log(100000, "JVM Heap: %1", Runtime.getRuntime().freeMemory());
                }
            }
        });
    }
    
    public static ErrorManager getInstance() {
        return ErrorManager.instance;
    }
    
    String getDumpDir() {
        return this.dumpdir;
    }
    
    public int getSessionId() {
        return this.sessionId;
    }
    
    public void setSessionId(final int sessionId) {
        this.sessionId = sessionId;
        this.sessionDumpCount = 0;
    }
    
    public synchronized void registerDumpInfoProvider(final DumpInfoProvider dumpInfoProvider) {
        this.log.log(1000000, 2031827, dumpInfoProvider.getName());
        this.sources.add(dumpInfoProvider);
    }
    
    public synchronized void unregisterDumpInfoProvider(final DumpInfoProvider dumpInfoProvider) {
        this.log.log(1000000, 2031828, dumpInfoProvider.getName());
        this.sources.remove(dumpInfoProvider);
    }
    
    public synchronized void registerCommand(final DumpInfoProvider dumpInfoProvider) {
        this.log.log(1000000, "registering command: %1", dumpInfoProvider.getName());
        this.commands.add(dumpInfoProvider);
    }
    
    private void dumpProvider(final DumpInfoProvider dumpInfoProvider, final String s, final ZipOutputStream zipOutputStream, final PrintStream printStream) throws IOException {
        boolean b = false;
        try {
            this.log.log(10000, 2031830, dumpInfoProvider.getName());
            zipOutputStream.putNextEntry(new ZipEntry(dumpInfoProvider.getName() + ".txt"));
            b = true;
            dumpInfoProvider.dump(printStream, s);
        }
        catch (final Exception ex) {
            this.log.log(10000, 2031831, ex);
        }
        finally {
            printStream.flush();
            if (b) {
                zipOutputStream.closeEntry();
            }
        }
    }
    
    public void dump(final String s, final boolean b) throws IOException {
        FileOutputStream outputStream = null;
        ZipOutputStream zipOutputStream = null;
        PrintStream printStream = null;
        try {
            outputStream = new FileOutputStream(s, false);
            zipOutputStream = new ZipOutputStream(outputStream);
            printStream = new PrintStream(zipOutputStream);
            this.log.log(10000, 2031829, s);
            for (int i = 0; i < this.sources.size(); ++i) {
                final Object value = this.sources.get(i);
                if (value != null && value instanceof DumpInfoProvider) {
                    this.dumpProvider((DumpInfoProvider)value, s, zipOutputStream, printStream);
                }
            }
            if (b) {
                for (int j = 0; j < this.commands.size(); ++j) {
                    final Object value2 = this.commands.get(j);
                    if (value2 != null && value2 instanceof DumpInfoProvider) {
                        this.dumpProvider((DumpInfoProvider)value2, s, zipOutputStream, printStream);
                    }
                }
            }
        }
        finally {
            if (printStream != null) {
                printStream.close();
            }
            if (zipOutputStream != null) {
                try {
                    zipOutputStream.close();
                }
                catch (final IOException ex) {
                    this.log.log(100000000, 2031832, ex);
                }
            }
            if (outputStream != null) {
                try {
                    outputStream.close();
                }
                catch (final IOException ex2) {
                    this.log.log(100000000, 2031833, ex2);
                }
            }
        }
    }
    
    void dumpSystemOut() {
        this.log.log(10000, 2031834);
        for (int i = 0; i < this.sources.size(); ++i) {
            try {
                final DumpInfoProvider dumpInfoProvider = (DumpInfoProvider)this.sources.get(i);
                this.log.log(10000, 2031830, dumpInfoProvider.getName());
                dumpInfoProvider.dump(System.out, "System.out");
            }
            catch (final Exception ex) {
                this.log.log(10000, 2031831, ex);
            }
        }
    }
    
    private synchronized String getSessionDumpCount() {
        ++this.sessionDumpCount;
        final String string = "xxx" + (1000 + this.sessionDumpCount);
        return string.substring(string.length() - 3, string.length());
    }
    
    private boolean isErrorDump(final String s) {
        return s.startsWith("error_") && s.endsWith(".zip");
    }
    
    private int countDumpsInErrlog() {
        int n = 0;
        final String[] list = new File(this.dumpdir).list();
        if (list != null) {
            for (int i = 0; i < list.length; ++i) {
                if (this.isErrorDump(list[i])) {
                    ++n;
                }
            }
            if (this.replaceOldErrlogs) {
                for (int n2 = 0; n >= this.maxErrlogDumps && n2 < list.length; ++n2) {
                    if (this.isErrorDump(list[n2])) {
                        new File(this.dumpdir + "/" + list[n2]).delete();
                        --n;
                    }
                }
            }
        }
        return n;
    }
    
    private void handleError(final Incident incident) {
        if (incident.ex != null) {
            this.log.log(10000, 2031835, incident.ex);
        }
        else {
            this.log.log(10000, 2031835);
        }
        this.log.log(10000, 2031836, incident.reason);
        this.log.log(10000, 2031837, incident.component);
        this.log.log(10000, 2031838, incident.affected);
        this.log.log(10000, 2031839, incident.persistence);
        try {
            if (this.countDumpsInErrlog() < this.maxErrlogDumps) {
                this.dump(this.dumpdir + "error_" + this.sessionId + "-" + this.getSessionDumpCount() + ".zip", incident.needsReset() || incident.needsShutdown());
            }
            else if (this.discardWhenLimitExceeded) {
                this.log.log(10000, 2031840, this.dumpdir);
            }
            else {
                this.dumpSystemOut();
            }
        }
        catch (final IOException ex) {
            this.log.log(10000, 2031841, ex);
        }
        if (Framework.isQNX() && incident.needsReset()) {
            Framework.getLogChannel("Ext.Benchmark").log(1000, "Unrecoverable HMI Error, trigger a system reset! Reason: %1", incident.reason);
            System.out.println("Unrecoverable HMI Error, trigger a system reset!");
            System.out.println("Reason: " + incident.reason);
            this.rebootSystem();
        }
        if (Framework.isQNX() && incident.needsShutdown()) {
            Framework.getLogChannel("Ext.Benchmark").log(1000, "Unrecoverable HMI Error, trigger a system shutdown! Reason: %1", incident.reason);
            System.out.println("Unrecoverable HMI Error, trigger a system shutdown!");
            System.out.println("Reason: " + incident.reason);
            this.rebootSystem();
        }
    }
    
    private void rebootSystem() {
        PowerNativeConnection.getInstance().rebootSystem(true);
    }
    
    public synchronized void handleError(final Throwable t, final String s, final int n, final int n2, final int n3) {
        if (this.recursionCount > 0) {
            this.log.log(1000, 2031842, this.recursionCount);
        }
        if (this.recursionCount > 2) {
            this.log.log(1000, 2031843);
            return;
        }
        try {
            ++this.recursionCount;
            this.handleError(new Incident(t, s, n, n2, n3));
        }
        finally {
            --this.recursionCount;
        }
    }
    
    public WatchDog createWatchDog(final long n, final Runnable runnable, final String s, final int n2, final int n3, final int n4) {
        return new WatchDog(s, n, this.log, new WatchDogAlarm(runnable, new Incident(null, s, n2, n3, n4)));
    }
    
    public WatchDog createWatchDog(final long n, final Runnable runnable, final Incident incident) {
        return new WatchDog(incident.reason, n, this.log, new WatchDogAlarm(runnable, incident));
    }
    
    static {
        ErrorManager.instance = new ErrorManager();
    }
    
    static class ThreadInfoProvider implements DumpInfoProvider
    {
        public String getName() {
            return "ThreadState";
        }
        
        private ThreadGroup getRoot() {
            ThreadGroup threadGroup;
            for (threadGroup = Thread.currentThread().getThreadGroup(); threadGroup.getParent() != null; threadGroup = threadGroup.getParent()) {}
            return threadGroup;
        }
        
        private void dumpThread(final PrintStream printStream, final Thread thread, final String s) {
            printStream.print(s + "Thread: " + thread.getName() + " Prio: " + thread.getPriority());
            if (!thread.isAlive()) {
                printStream.print(" ZOMBIE");
            }
            if (thread.isDaemon()) {
                printStream.print(" DAEMON");
            }
            if (thread.isInterrupted()) {
                printStream.print(" INTERRUPTED");
            }
            if (thread == Thread.currentThread()) {
                printStream.print(" CURRENT");
            }
            printStream.println();
            if (thread == Thread.currentThread()) {
                try {
                    throw new Exception();
                }
                catch (final Exception ex) {
                    ex.printStackTrace(printStream);
                }
            }
        }
        
        private void dumpThreadGroup(final PrintStream printStream, final ThreadGroup threadGroup, final String s) {
            printStream.println(s + "ThreadGroup: " + threadGroup.getName());
            final String string = s + "  ";
            final Thread[] array = new Thread[threadGroup.activeCount()];
            int enumerate = threadGroup.enumerate(array);
            for (int i = 0; i < enumerate; ++i) {
                if (array[i].getThreadGroup() == threadGroup) {
                    this.dumpThread(printStream, array[i], string);
                }
            }
            final ThreadGroup[] array2 = new ThreadGroup[threadGroup.activeGroupCount()];
            for (int enumerate2 = threadGroup.enumerate(array2), j = 0; j < enumerate2; ++j) {
                if (array2[j].getParent() == threadGroup) {
                    this.dumpThreadGroup(printStream, array2[j], string);
                }
            }
        }
        
        public void dump(final PrintStream printStream, final String s) {
            this.dumpThreadGroup(printStream, this.getRoot(), "");
            printStream.println();
        }
    }
    
    static class CmdInfoProvider implements DumpInfoProvider
    {
        private String name;
        private String cmd;
        private PrintStream[] additionalSinks;
        
        CmdInfoProvider(final String name, final String cmd, final PrintStream[] additionalSinks) {
            this.name = name;
            this.cmd = cmd;
            this.additionalSinks = additionalSinks;
        }
        
        CmdInfoProvider(final String s, final String s2) {
            this(s, s2, null);
        }
        
        public void dump(final PrintStream printStream, final String s) {
            PrintStream[] array;
            if (this.additionalSinks == null) {
                array = new PrintStream[] { printStream };
            }
            else {
                array = new PrintStream[this.additionalSinks.length + 1];
                System.arraycopy(array, 0, (Object)this.additionalSinks, 0, this.additionalSinks.length);
                array[this.additionalSinks.length] = printStream;
            }
            CommandLineExecuter.executeCommand(this.cmd, array);
        }
        
        public String getName() {
            return this.name;
        }
    }
    
    static class SystemInfoProvider implements DumpInfoProvider
    {
        public String getName() {
            return "SystemState";
        }
        
        public void dump(final PrintStream printStream, final String s) {
            printStream.println("-- Java Information --");
            printStream.println("Java FreeMem:  " + new Long(Runtime.getRuntime().freeMemory() / 1024L).toString() + "Kb");
            printStream.println("Java TotalMem: " + new Long(Runtime.getRuntime().totalMemory() / 1024L).toString() + "Kb");
            printStream.println();
            printStream.println("-- DSI Information --");
            printStream.println("Channel:       " + System.getProperty("dsi.channel"));
            printStream.println("Debuglevel:    " + System.getProperty("dsi.debuglevel"));
            printStream.println();
        }
    }
    
    static class VersionInfoProvider implements DumpInfoProvider
    {
        public String getName() {
            return "VersionInfo";
        }
        
        public void dump(final PrintStream printStream, final String s) {
            printStream.println("-- OS Information --");
            printStream.println("CPU:            " + System.getProperty("os.arch"));
            printStream.println("OS:             " + System.getProperty("os.name"));
            printStream.println("Version:        " + System.getProperty("os.version"));
            printStream.println();
            printStream.println("-- Java Information --");
            printStream.println("Java Vendor:    " + System.getProperty("java.vendor"));
            printStream.println("Java Version:   " + System.getProperty("java.vm.version"));
            printStream.println("Java VM Info:   " + System.getProperty("java.vm.info"));
            printStream.println("Class Version:  " + System.getProperty("java.class.version"));
            printStream.println("JXE Romimage:   " + System.getProperty("jxe.current.romimage.version"));
            printStream.println("Library Version:" + System.getProperty("com.ibm.oti.vm.library.version"));
            printStream.println();
            printStream.println("-- OSGi Information --");
            printStream.println("OSGi Server:    LSD");
            printStream.println("Server Version: 1.1");
            printStream.println();
            printStream.println("-- DSI Information --");
            printStream.println("DSIVersion:     " + System.getProperty("DSIVersion"));
            printStream.println("DSISource:      " + System.getProperty("DSISource"));
            printStream.println("DSI-Build:      " + System.getProperty("DSI-Build-Version"));
            printStream.println();
            printStream.println("-- HMI Information --");
            printStream.println("Variant:        " + System.getProperty("variant.label"));
            printStream.println("ReleaseLabel:   " + System.getProperty("ReleaseLabel"));
        }
    }
    
    static class EnvInfoProvider implements DumpInfoProvider
    {
        public String getName() {
            return "Env";
        }
        
        public void dump(final PrintStream printStream, final String s) {
            Properties properties;
            (properties = System.getProperties()).list(printStream);
            printStream.println();
        }
    }
    
    static class BlackBoxProvider implements DumpInfoProvider
    {
        private static BlackBox flightRecorder;
        
        BlackBoxProvider() {
            int n = 100;
            try {
                n = Integer.parseInt(System.getProperty("BLACKBOX_SIZE", "100"));
            }
            catch (NumberFormatException numberFormatException) {
                n = 100;
            }
            flightRecorder = new BlackBox(n);
            LogServImpl.getInstance().addLogSink(flightRecorder);
            flightRecorder.setConfiguration(LogServImpl.decodeLogConfig(System.getProperty("BLACKBOX_LOG")));
        }
        
        static BlackBox getFlightRecorder() {
            return BlackBoxProvider.flightRecorder;
        }
        
        public String getName() {
            return "Logs";
        }
        
        public void dump(final PrintStream out, final String s) {
            out.println("-- BlackBox --");
            out.println("Blackbox log : " + System.getProperty("BLACKBOX_LOG"));
            out.println("Blackbox size: " + System.getProperty("BLCAKBOX_SIZE"));
            out.println();
            BlackBoxProvider.flightRecorder.setOut(out);
            BlackBoxProvider.flightRecorder.dumpBuffer();
            BlackBoxProvider.flightRecorder.setOut(null);
            BlackBoxProvider.flightRecorder.clearBuffer();
        }
    }
    
    class WatchDogAlarm implements Runnable
    {
        Runnable payload;
        Incident incident;
        
        WatchDogAlarm(final Runnable payload, final Incident incident) {
            this.payload = null;
            this.incident = null;
            this.payload = payload;
            this.incident = incident;
        }
        
        WatchDogAlarm(final Incident incident) {
            this(null, incident);
        }
        
        public void run() {
            if (this.payload != null) {
                this.payload.run();
            }
            if (this.incident != null) {
                ErrorManager.this.handleError(this.incident);
            }
        }
    }
}
