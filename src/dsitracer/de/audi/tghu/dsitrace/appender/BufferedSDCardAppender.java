// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.TraceServerLog;
import de.audi.tghu.dsitrace.ITraceEvent;
import java.util.Properties;

public class BufferedSDCardAppender extends AppenderSkeleton
{
    private CyclicBuffer buffer;
    private boolean useBuffer;
    protected Object lock;
    protected static final String SDCARD_PATH = "sdcard*/dsitraces/here";
    
    public BufferedSDCardAppender() {
        this.lock = new Object();
    }
    
    public void activateOptions(final Properties properties) throws Exception {
        this.buffer = new CyclicBuffer(toInt(properties.getProperty("bufferSize"), 100));
        this.useBuffer = true;
        SDCardWatchdog sDCardWatchdog = new SDCardWatchdog();
        sDCardWatchdog.start();
    }
    
    protected void append(final ITraceEvent traceEvent) {
        if (this.useBuffer) {
            this.buffer.add(traceEvent);
        }
    }
    
    public void dumpToFile(final String s) {
        synchronized (this.lock) {
            this.useBuffer = false;
        }
        try {
            final FileAppender fileAppender = new FileAppender(s, false);
            ITraceEvent value;
            while ((value = this.buffer.get()) != null) {
                fileAppender.append(value);
            }
            fileAppender.close();
        }
        catch (final Throwable t) {
            TraceServerLog.error("BufferedSDCardAppender dump to SDCard failed.", t);
        }
        this.activateBuffer();
    }
    
    public void activateBuffer() {
        synchronized (this.lock) {
            this.useBuffer = true;
        }
    }
    
    static int toInt(final String s, final int n) {
        if (s != null) {
            final String trim = s.trim();
            try {
                return Integer.valueOf(trim).intValue();
            }
            catch (final NumberFormatException ex) {
                TraceServerLog.error("[" + trim + "] is not in proper int form.");
            }
        }
        return n;
    }
    
    private class SDCardWatchdog extends FileWatchdog
    {
        public SDCardWatchdog() {
            super("sdcard*/dsitraces/here");
        }
        
        protected void doOnInsert() {
            String string = super.path + "/dsitrace.raw";
            BufferedSDCardAppender.this.dumpToFile(string);
        }
        
        protected void doOnExit() {
            BufferedSDCardAppender.this.activateBuffer();
        }
    }
}
