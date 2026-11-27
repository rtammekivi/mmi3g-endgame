// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.base;

import java.io.IOException;
import java.io.FileWriter;
import java.io.File;
import com.harmanbecker.jdsi.impl.JDSIProperties;
import com.harmanbecker.trace.Tracer;
import java.util.LinkedList;
import com.harmanbecker.dsi.base.DSILogServer;

public class DSILog
{
    public static final long NORMALIZED_DATETIME = 1041379146000L;
    private static DSILog myInstance;
    public static final int LOGLEVEL_UNKNOWN = 0;
    public static final int LOGLEVEL_ERROR = 1;
    public static final int LOGLEVEL_WARNING = 2;
    public static final int LOGLEVEL_INFO = 3;
    public static final int LOGLEVEL_DEBUG = 4;
    int[] traceLevels;
    private LinkedList logEntries;
    private int idCounter;
    private String filename;
    public boolean doLogConsole;
    public int logLevel;
    public JDSILogHandler handler;
    private Tracer trace;
    private static final String PACKET_SCOPE = "JDSI_Packets";
    private DSILogServer logServer;
    
    public DSILog() {
        this.traceLevels = new int[] { 64, 2, 32, 64, 64 };
        this.trace = null;
        this.filename = JDSIProperties.getPropertyLogFilename();
        if (null == this.filename || 0 >= this.filename.length()) {
            this.filename = null;
        }
        else {
            final File file = new File(this.filename);
            if (file.exists()) {
                file.delete();
            }
        }
        this.handler = new JDSILogHandler();
        this.handler.start();
        if (false == JDSIProperties.isPropertyNoTrace()) {
            try {
                this.trace = Tracer.getTracer("JDSI");
            }
            catch (final IllegalArgumentException ex) {
                this.trace = null;
                System.err.println(((Throwable)ex).getMessage());
            }
        }
        this.doLogConsole = false;
        this.idCounter = 0;
        this.logEntries = new LinkedList();
        this.setLogLevel(JDSIProperties.getPropertyLogLevel());
        final String propertyLogPort = JDSIProperties.getPropertyLogPort();
        this.logServer = null;
        if (null != propertyLogPort && 0 < propertyLogPort.length()) {
            this.logServer = this.openLogServer(propertyLogPort);
        }
    }
    
    private DSILogServer openLogServer(String string) {
        DSILogServer dSILogServer = null;
        try {
            int n = Integer.parseInt(string);
            dSILogServer = new DSILogServer(n);
            dSILogServer.start();
        }
        catch (NumberFormatException numberFormatException) {
            // empty catch block
        }
        return dSILogServer;
    }
    
    private void writeToLogServer(final JDSILogEntry jdsiLogEntry) {
        if (null == this.logServer) {
            return;
        }
        if (null == jdsiLogEntry) {
            return;
        }
        this.logServer.write(jdsiLogEntry);
    }
    
    private void writeToLogServer(final long n, final byte[] array) {
        if (null == this.logServer) {
            return;
        }
        if (null == array) {
            return;
        }
        this.logServer.write(n, array);
    }
    
    public void write(final byte[] array) {
        this.write(System.currentTimeMillis(), array);
    }
    
    public void write(final long n, final byte[] array) {
        final StringBuffer sb = new StringBuffer(Long.toString(n));
        sb.append(": ");
        for (int n2 = 0; array != null && n2 < array.length; ++n2) {
            sb.append("0x");
            sb.append(Integer.toHexString(array[n2] & 0xFF));
            sb.append(" ");
        }
        if (null != this.trace) {
            this.trace.trace(64, "JDSI_Packets", sb.toString());
        }
        this.writeToLogServer(n, array);
    }
    
    private void setLogLevel(final String s) {
        int int1 = 1;
        if (null != s && 0 < s.length()) {
            try {
                int1 = Integer.parseInt(s);
                if (int1 >= 1 && int1 <= 4) {
                    this.logLevel = int1;
                }
                else {
                    this.logLevel = 1;
                }
            }
            catch (final NumberFormatException ex) {
                this.logLevel = 1;
            }
        }
        System.out.println("jdsi.loglevel : " + this.logLevel);
    }
    
    public JDSILogEntry getLogEntryByIndex(final int n) {
        if (n < this.logEntries.size()) {
            return (JDSILogEntry)this.logEntries.get(n);
        }
        return null;
    }
    
    public JDSILogEntry getLogEntryByID(final int n) {
        JDSILogEntry jdsiLogEntry = null;
        JDSILogEntry jdsiLogEntry2 = null;
        for (int i = 0; i < this.logEntries.size(); ++i) {
            jdsiLogEntry2 = (JDSILogEntry)this.logEntries.get(i);
            if (jdsiLogEntry2.id == n) {
                jdsiLogEntry = jdsiLogEntry2;
                break;
            }
        }
        return jdsiLogEntry;
    }
    
    public int getSize() {
        int size = 0;
        if (null != this.logEntries) {
            size = this.logEntries.size();
        }
        return size;
    }
    
    public String[] getLogEntriesAsString(boolean bl) {
        String[] stringArray = new String[this.logEntries.size()];
        int n = 0;
        JDSILogEntry jDSILogEntry;
        for (int i = 0; i < this.logEntries.size(); ++i) {
            if (bl) {
                n = i;
            }
            else {
                n = this.logEntries.size() - i - 1;
            }
            jDSILogEntry = (JDSILogEntry)this.logEntries.get(n);
            stringArray[i] = this.getDiffSecondsAsString(jDSILogEntry.time) + " - " + jDSILogEntry.toString();
        }
        return stringArray;
    }
    
    private String getDiffSecondsAsString(final long n) {
        return getDiffSecondsAsString(0L, n);
    }
    
    public void reset() {
        this.logEntries.clear();
    }
    
    protected static String getDiffSecondsAsString(long l, long l2) {
        String string = "";
        String string2 = null;
        String string3 = null;
        long l3 = l2 - l;
        if (0L > l3) {
            l3 = 0L;
        }
        string2 = String.valueOf(l3 / 1000L);
        while (4 > string2.length()) {
            string2 = " " + string2;
        }
        string3 = String.valueOf(l3 % 1000L);
        while (3 > string3.length()) {
            string3 = string3 + "0";
        }
        string = string2 + "." + string3 + " sec";
        return string;
    }
    
    private int getTracerTraceLevel(final int n) {
        return this.traceLevels[n];
    }
    
    private boolean isValidLogLevel(int n) {
        if (1 >= this.logLevel) {
            if (2 >= n) {
                return true;
            }
        } else if (2 == this.logLevel) {
            if (3 >= this.logLevel) {
                return true;
            }
        } else {
            return true;
        }
        return false;
    }
    
    public void write(final int n, final String s, final String s2) {
        if (!this.isValidLogLevel(n)) {
            return;
        }
        if (null != this.trace) {
            try {
                this.trace.trace(this.getTracerTraceLevel(n), s, s2);
            }
            catch (final IllegalArgumentException ex) {
                System.err.println(((Throwable)ex).getMessage());
            }
            catch (final ArrayIndexOutOfBoundsException ex2) {
                System.err.println("unknown log level " + n + " (" + s2 + ")");
            }
        }
        if (null != this.logServer && null != this.handler) {
            final JDSILogEntry jdsiLogEntry = new JDSILogEntry(this.idCounter++, 0L, n, s, s2);
            this.writeToLogServer(jdsiLogEntry);
            this.handler.addEntry(jdsiLogEntry);
        }
    }
    
    public String getMilliseconds(long l) {
        long l2 = l % 3600000L;
        String string = String.valueOf(l2);
        while (4 > string.length()) {
            string = "0" + string;
        }
        string = string.substring(0, string.length() - 3) + "." + string.substring(string.length() - 3);
        return string + " msec";
    }
    
    public void start() {
    }
    
    public void stop() {
        this.handler.interrupt();
        if (null != this.logServer) {
            this.logServer.interrupt();
        }
    }
    
    public void ERROR(final String s) {
        this.write(1, "JDSIBase", s);
    }
    
    public void WARNING(final String s) {
        this.write(2, "JDSIBase", s);
    }
    
    public void INFORMATION(final String s) {
        this.write(3, "JDSIBase", s);
    }
    
    public void DEBUG(final String s) {
        this.write(4, "JDSIBase", s);
    }
    
    public static DSILog getInstance() {
        if (null == DSILog.myInstance) {
            DSILog.myInstance = new DSILog();
        }
        return DSILog.myInstance;
    }
    
    public static boolean checkLogLevel(final int n, final int n2) {
        return n >= n2;
    }
    
    public static boolean checkLogLevelError(final int n) {
        return checkLogLevel(n, 1);
    }
    
    public static boolean checkLogLevelWarning(final int n) {
        return checkLogLevel(n, 1);
    }
    
    public static boolean checkLogLevelInfo(final int n) {
        return checkLogLevel(n, 2);
    }
    
    public static boolean checkLogLevelDebug(final int n) {
        return checkLogLevel(n, 3);
    }
    
    static {
        DSILog.myInstance = null;
    }
    
    public class JDSILogEntry
    {
        int id;
        long time;
        int level;
        String scope;
        String msg;
        
        public JDSILogEntry(final int id, final long n, final int level, final String scope, final String msg) {
            this.id = id;
            this.time = System.currentTimeMillis() - 1041379146000L;
            this.level = level;
            this.scope = scope;
            this.msg = msg;
        }
        
        public String getLevelAsString(final int n) {
            String s = "-";
            switch (n) {
                case 1: {
                    s = "!";
                    break;
                }
                case 2: {
                    s = "W";
                    break;
                }
                case 3: {
                    s = " ";
                    break;
                }
                case 4: {
                    s = "#";
                    break;
                }
            }
            return s;
        }
        
        public String toString() {
            String string = this.getLevelAsString(this.level) + " [" + this.scope + "] " + this.msg;
            return string;
        }
    }
    
    public class JDSILogHandler extends Thread
    {
        LinkedList entries1;
        LinkedList entries2;
        LinkedList outEntries;
        LinkedList inEntries;
        Object guard;
        boolean isActive;
        FileWriter writer;
        
        public JDSILogHandler() {
            super("JDSILogHandler");
            this.guard = new Object();
            ((Thread)this).setPriority(5);
            this.entries1 = new LinkedList();
            this.entries2 = new LinkedList();
            this.inEntries = this.entries1;
            this.outEntries = this.entries2;
            this.isActive = false;
            this.writer = null;
        }
        
        public synchronized void start() {
            this.isActive = true;
            this.openLogfile();
            super.start();
        }
        
        private void openLogfile() {
            if (null != DSILog.this.filename) {
                try {
                    this.writer = new FileWriter(DSILog.this.filename, true);
                }
                catch (final IOException ex) {
                    System.err.println("failed opening log file '" + DSILog.this.filename + "' - " + ((Throwable)ex).getMessage() + "!");
                }
            }
        }
        
        private void closeLogfile() {
            if (null != this.writer) {
                this.outBuffer();
                try {
                    ((java.io.OutputStreamWriter)this.writer).flush();
                    ((java.io.OutputStreamWriter)this.writer).close();
                }
                catch (final IOException ex) {
                    System.err.println("failed closing log file '" + DSILog.this.filename + "' - " + ((Throwable)ex).getMessage() + "!");
                }
                this.writer = null;
            }
        }
        
        public void run() {
            while (true) {
                this.outBuffer();
                try {
                    Thread.sleep(100L);
                }
                catch (final InterruptedException ex) {
                    System.out.println("JDSI Log Handler interrupted!");
                }
            }
        }
        
        public void interrupt() {
            this.isActive = false;
            this.closeLogfile();
            super.interrupt();
        }
        
        public void addEntry(final JDSILogEntry jdsiLogEntry) {
            synchronized (this.guard) {
                this.inEntries.add(jdsiLogEntry);
                if (100 < this.inEntries.size()) {
                    this.inEntries.removeFirst();
                }
            }
        }
        
        public void outBuffer() {
            int size = 0;
            synchronized (this.guard) {
                if (this.inEntries == this.entries1) {
                    this.inEntries = this.entries2;
                    this.outEntries = this.entries1;
                }
                else {
                    this.inEntries = this.entries1;
                    this.outEntries = this.entries2;
                }
            }
            size = this.outEntries.size();
            if (0 < size) {
                try {
                    JDSILogEntry jdsiLogEntry;
                    for (int i = 0; i < size; ++i) {
                        jdsiLogEntry = (JDSILogEntry)this.outEntries.get(i);
                        if (null != this.writer) {
                            this.writeEntryToFile(jdsiLogEntry);
                        }
                        this.writeEntryToSystemOut(jdsiLogEntry);
                    }
                    this.outEntries.clear();
                }
                catch (final IOException ex) {
                    System.err.println("failed writing log entries to file - " + ((Throwable)ex).getMessage() + "!");
                }
            }
        }
        
        public void writeEntryToSystemOut(final JDSILogEntry jdsiLogEntry) {
            if (1 == jdsiLogEntry.level) {
                System.err.println(jdsiLogEntry.toString());
            }
            else if (2 == jdsiLogEntry.level) {
                System.out.println(jdsiLogEntry.toString());
            }
        }
        
        public String getStringSeconds(long l) {
            String string = "";
            long l2 = l / 1000L;
            long l3 = l % 1000L;
            string = String.valueOf(l3);
            while (3 > string.length()) {
                string = " " + string;
            }
            string = String.valueOf(l2) + ":" + string;
            while (10 > string.length()) {
                string = " " + string;
            }
            string = string + " ";
            return string;
        }
        
        public void writeEntryToFile(final JDSILogEntry jdsiLogEntry) throws IOException {
            try {
                if (null == this.writer) {
                    System.err.println("failed writing log entries - logfile not opened for writing!");
                }
                ((java.io.Writer)this.writer).write(this.getStringSeconds(jdsiLogEntry.time) + " - [ JDSI ] " + jdsiLogEntry.getLevelAsString(jdsiLogEntry.level) + " [" + jdsiLogEntry.scope + "] " + jdsiLogEntry.msg + "\n");
                ((java.io.OutputStreamWriter)this.writer).flush();
            }
            catch (final NullPointerException ex) {
                System.err.println("failed writing entries to file - " + ((Throwable)ex).getMessage() + "!");
            }
        }
    }
}
