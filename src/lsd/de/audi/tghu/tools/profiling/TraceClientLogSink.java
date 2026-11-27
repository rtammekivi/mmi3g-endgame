/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tools.profiling;

import com.harmanbecker.trace.IConfigurationListener;
import com.harmanbecker.trace.Tracer;
import de.audi.atip.log.AbstractLogSink;
import de.audi.atip.log.LogEntry;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.log.LogEntryImpl;
import java.util.Hashtable;
import java.util.Map;

public class TraceClientLogSink
extends AbstractLogSink
implements IConfigurationListener,
TimerListener {
    private Hashtable normalConfig;
    private Hashtable silentConfig;
    private Tracer tracer;
    private Timer updateTimer;
    private Hashtable channelNames = new Hashtable((int)125);
    private Hashtable scopeNames = new Hashtable((int)125);

    public TraceClientLogSink() {
        this.normalConfig = new Hashtable();
        this.silentConfig = new Hashtable();
        this.silentConfig.put((Object)"all", (Object)new Integer((int)0));
        this.setConfiguration((Map)this.normalConfig);
        this.tracer = Tracer.getTracer((String)"3Soft");
        this.tracer.addConfigListener((IConfigurationListener)this);
    }

    public int getLogThreshold(String string) {
        if (this.getConfiguration().containsKey((Object)string)) {
            return ((Integer)this.getConfiguration().get((Object)string)).intValue();
        }
        if (this.getConfiguration().containsKey((Object)"all")) {
            return ((Integer)this.getConfiguration().get((Object)"all")).intValue();
        }
        this.getConfiguration().put((Object)string, (Object)new Integer((int)0));
        String string2 = this.getScopeName((String)string).replace((char)'.', (char)'_');
        this.scopeNames.put((Object)string2, (Object)string);
        this.channelNames.put((Object)string, (Object)string2);
        LogEntryImpl logEntryImpl = new LogEntryImpl((String)string, (int)0, (String)"%1", (Object)"Channel created", null, null, null, (long)0L, (long)0L, (long)0L, (int)0, null, null);
        this.writeLog((LogEntry)logEntryImpl);
        return 0;
    }

    public void processConfigChanged(boolean bl) {
        System.err.println((String)("TraceClientLogSink#processConfigChanged silent: " + bl));
        if (bl) {
            this.setConfiguration((Map)this.silentConfig);
        } else {
            this.setConfiguration((Map)this.normalConfig);
        }
        this.updateConfig();
    }

    public void scopeConfigChanged(String string, int n) {
        String string2 = (String)this.scopeNames.get((Object)string);
        if (string2 == null) {
            string2 = this.getChannelName((String)string);
            if (string2 == null) {
                return;
            }
            string2 = string2.replace((char)'_', (char)'.');
        }
        this.scopeNames.put((Object)string, (Object)string2);
        this.channelNames.put((Object)string2, (Object)string);
        this.normalConfig.put((Object)string2, (Object)new Integer((int)this.traceState2LogLevel((int)n)));
        this.updateConfig();
    }

    public void writeLog(LogEntry logEntry) {
        if (logEntry == null) {
            return;
        }
        String string = (String)this.channelNames.get((Object)logEntry.getChannelName());
        if (string == null || string.length() == 0) {
            return;
        }
        int n = logEntry.getLevel();
        int n2 = 64;
        if (n == 10000 || n == 1000) {
            n2 = 2;
        } else if (n == 100000) {
            n2 = 32;
        }
        try {
            this.tracer.trace((int)n2, (String)string, (String)logEntry.getMsg());
        }
        catch (Exception exception) {
            return;
        }
    }

    private int traceState2LogLevel(int n) {
        if (n == 0) {
            return 0;
        }
        if (n == 255) {
            return 100000000;
        }
        int n2 = 0;
        boolean bl = false;
        if ((n & 2) != 0) {
            n2 = 10000;
            bl = true;
        }
        if ((n & 0x20) != 0 && n2 < 100000) {
            n2 = 100000;
            bl = true;
        }
        if ((n & 0x40) != 0 && n2 < 1000000) {
            n2 = 1000000;
            bl = true;
        }
        if (!bl && n > 96) {
            n2 = 100000000;
        }
        return n2;
    }

    private synchronized String getChannelName(String string) {
        if (string.startsWith((String)"JDSI")) {
            return null;
        }
        if (string.length() == 5) {
            return null;
        }
        string = string.substring((int)6);
        return string;
    }

    private String getScopeName(String string) {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append((String)"3Soft_");
        stringBuffer.append((String)string);
        return stringBuffer.toString();
    }

    private void updateConfig() {
        if (this.updateTimer == null) {
            this.updateTimer = new Timer((long)300L, (boolean)true, (TimerListener)this);
        }
        this.updateTimer.restart();
    }

    public void fireTimer(Timer timer) {
        if (timer == this.updateTimer) {
            this.setConfiguration((Map)this.normalConfig);
        }
    }

    public void cancelTimer(Timer timer) {
    }
}

