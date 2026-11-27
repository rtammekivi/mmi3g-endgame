// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.log;

import java.util.Iterator;
import de.audi.atip.log.LogSink;
import de.audi.atip.log.LogEntry;
import de.audi.atip.log.MessageFactory;
import java.util.Map;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import java.util.ArrayList;
import java.util.Hashtable;
import java.util.HashMap;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.log.LogChannelImpl;
import de.audi.tghu.log.LogEntryImpl;
import de.audi.tghu.log.NullLogServImpl;

public final class LogServImpl implements LogChannelFactory
{
    private static final int[] logLevelValues;
    static int defaultLevel;
    static String versionString;
    private static LogChannelFactory instance;
    static final boolean DEBUG_DEV = false;
    private final HashMap allChannels;
    private final Hashtable availableChannels;
    private final ArrayList allLogSinks;
    private LogChannel logServLogger;
    
    private LogServImpl() {
        this.allChannels = new HashMap();
        this.allLogSinks = new ArrayList();
        this.availableChannels = new Hashtable();
        this.availableChannels.put("SLOG", "0");
        this.logServLogger = this.getLogChannel("Fw.Log.Main");
        LogServImpl.versionString = "3SoftLabel: " + System.getProperty("ReleaseLabel") + " DSISource: " + System.getProperty("DSISource") + "\n";
        LogEntryImpl.setMessageFactory(Framework.getMessageFactory());
    }
    
    public static final synchronized LogChannelFactory getInstance() {
        if (LogServImpl.instance == null) {
            if ("true".equals(System.getProperty("DISABLE_LOGGING"))) {
                LogServImpl.instance = new NullLogServImpl();
            }
            else {
                LogServImpl.instance = new LogServImpl();
            }
        }
        return LogServImpl.instance;
    }
    
    public Map getAvailableChannels() {
        return this.availableChannels;
    }
    
    MessageFactory getMessageFactory() {
        return null;
    }
    
    public LogChannel getLogChannel(final String name) {
        if (name == null || name.equals("")) {
            return null;
        }
        LogChannelImpl logChannelImpl;
        synchronized (this.allChannels) {
            logChannelImpl = (LogChannelImpl)this.allChannels.get(name);
        }
        if (logChannelImpl != null) {
            if (this.logServLogger != null) {
                this.logServLogger.log(10000000, 2032634, name);
            }
        }
        else {
            logChannelImpl = new LogChannelImpl();
            logChannelImpl.name = name;
            logChannelImpl.loglevel = LogServImpl.defaultLevel;
            synchronized (this.allChannels) {
                this.allChannels.put(name, logChannelImpl);
            }
            if (this.logServLogger != null) {
                this.logServLogger.log(10000000, 2032635, name);
            }
            this.updateChannelConfiguration(logChannelImpl);
        }
        return logChannelImpl;
    }
    
    public void deleteChannel(final String s) {
        synchronized (this.allChannels) {
            this.allChannels.remove(s);
        }
        this.availableChannels.remove(s);
    }
    
    public void log(final LogEntry logEntry) {
        final String channelName = logEntry.getChannelName();
        if (channelName != null) {
            LogSink logSink;
            for (int size = this.allLogSinks.size(), i = 0; i < size; ++i) {
                try {
                    logSink = (LogSink)this.allLogSinks.get(i);
                    if (logEntry.getLevel() <= logSink.getLogThreshold(channelName)) {
                        logSink.writeLog(logEntry);
                    }
                }
                catch (final IndexOutOfBoundsException ex) {
                    logSink = null;
                }
            }
        }
        logEntry.closeEntry();
    }
    
    public synchronized void deinit() {
        LogServImpl.instance = null;
    }
    
    public LogSink addLogSink(final LogSink logSink) {
        this.logServLogger.log(10000000, 2032637, this.toString(), Thread.currentThread().getName());
        if (!this.allLogSinks.contains(logSink)) {
            this.allLogSinks.add(logSink);
        }
        final LogSink[] array = (LogSink[])(Object)this.allLogSinks.toArray(new LogSink[this.allLogSinks.size()]);
        this.logServLogger.log(100000000, 2032638, array.length);
        for (int i = 0; i < array.length; ++i) {
            this.logServLogger.log(100000000, "%1", array[i]);
        }
        logSink.registerFactory(this);
        if (this.logServLogger != null) {
            this.logServLogger.log(1000000, 2032639, logSink.getClass().getName());
        }
        this.updateChannelConfiguration(logSink);
        logSink.setAvailableChannel(this.getAvailableChannels());
        return logSink;
    }
    
    public void removeLogSink(final LogSink logSink) {
        logSink.setAvailableChannel(null);
        logSink.registerFactory(null);
        this.allLogSinks.remove(logSink);
        this.updateChannelConfiguration();
        this.logServLogger.log(1000000, 2032641, logSink.getClass().getName());
    }
    
    private final void setLogThreshold(final LogChannelImpl logChannelImpl, final int loglevel) {
        logChannelImpl.loglevel = loglevel;
        this.availableChannels.put(logChannelImpl.name, "" + loglevel);
    }
    
    private final void updateChannelConfiguration(final LogChannelImpl logChannelImpl, final LogSink logSink) {
        final int logThreshold = logSink.getLogThreshold(logChannelImpl.name);
        if (logThreshold > logChannelImpl.getCurrentLogThreshold()) {
            this.setLogThreshold(logChannelImpl, logThreshold);
        }
    }
    
    private final void updateChannelConfiguration(final LogChannelImpl logChannelImpl) {
        this.setLogThreshold(logChannelImpl, LogServImpl.defaultLevel);
        for (int size = this.allLogSinks.size(), i = 0; i < size; ++i) {
            this.updateChannelConfiguration(logChannelImpl, (LogSink)this.allLogSinks.get(i));
        }
    }
    
    public final void updateChannelConfiguration() {
        synchronized (this.allChannels) {
            final Iterator iterator = this.allChannels.values().iterator();
            while (iterator.hasNext()) {
                this.updateChannelConfiguration((LogChannelImpl)iterator.next());
            }
        }
    }
    
    private final void updateChannelConfiguration(final LogSink logSink) {
        if (logSink.getConfiguration() == null || logSink.getConfiguration().isEmpty()) {
            return;
        }
        synchronized (this.allChannels) {
            final Iterator iterator = this.allChannels.values().iterator();
            while (iterator.hasNext()) {
                this.updateChannelConfiguration((LogChannelImpl)iterator.next(), logSink);
            }
        }
    }
    
    public static HashMap decodeLogConfig(String string) {
        HashMap hashMap = new HashMap();
        if (string != null) {
            int n = 0;
            boolean bl = true;
            int n2 = 0;
            int n3;
            int n4;
            String string2;
            try {
                while (bl) {
                    n3 = string.indexOf("=", n2);
                    if (n3 == -1) {
                        bl = false;
                        break;
                    }
                    n4 = string.indexOf(",", n3);
                    string2 = string.substring(n2, n3);
                    if (n4 != -1) {
                        n = Integer.parseInt(string.substring(n3 + 1, n4));
                    } else {
                        n = Integer.parseInt(string.substring(n3 + 1));
                        bl = false;
                    }
                    if (n >= 0 && n < logLevelValues.length) {
                        n = logLevelValues[n];
                    }
                    hashMap.put(string2, new Integer(n));
                    n2 = n4 + 1;
                    n4 = 0;
                }
            }
            catch (NumberFormatException numberFormatException) {
                LogServImpl.getInstance().getLogChannel("LogService_Main").log(10000, 2032642);
            }
        }
        return hashMap;
    }
    
    public ArrayList getAllLogSinks() {
        return this.allLogSinks;
    }
    
    static {
        logLevelValues = new int[] { 0, 1000, 10000, 100000, 1000000, 10000000, 100000000 };
        LogServImpl.defaultLevel = 10000;
        LogServImpl.versionString = "";
    }
}
