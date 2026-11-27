// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace.appender;

import de.audi.tghu.dsitrace.IErrorHandler;
import de.audi.tghu.dsitrace.ITraceEvent;
import java.io.Writer;
import java.io.File;
import de.audi.tghu.dsitrace.TraceServerLog;
import java.util.Properties;
import java.io.IOException;

public class RollingFileAppender extends FileAppender
{
    protected long maxFileSize;
    protected int maxBackupIndex;
    
    public RollingFileAppender() {
        this.maxFileSize = 10485760L;
        this.maxBackupIndex = 1;
    }
    
    public RollingFileAppender(final String s, final boolean b) throws IOException {
        super(s, b);
        this.maxFileSize = 10485760L;
        this.maxBackupIndex = 1;
    }
    
    public RollingFileAppender(final String s) throws IOException {
        super(s);
        this.maxFileSize = 10485760L;
        this.maxBackupIndex = 1;
    }
    
    public void activateOptions(final Properties properties) {
        super.activateOptions(properties);
        this.setMaxFileSize(properties.getProperty("maxFileSize"));
        this.setMaxBackupIndex(AppenderSkeleton.toInt(properties.getProperty("maxBackupIndex"), 1));
    }
    
    public int getMaxBackupIndex() {
        return this.maxBackupIndex;
    }
    
    public long getMaximumFileSize() {
        return this.maxFileSize;
    }
    
    public void rollOver() {
        File target;
        File file;
        TraceServerLog.debug("rolling over count=" + ((CountingQuietWriter)super.qw).getCount());
        TraceServerLog.debug("maxBackupIndex=" + this.maxBackupIndex);
        if (this.maxBackupIndex > 0) {
            file = new File(super.fileName + '.' + this.maxBackupIndex);
            if (file.exists()) {
                file.delete();
            }
            for (int i = this.maxBackupIndex - 1; i >= 1; --i) {
                file = new File(super.fileName + "." + i);
                if (file.exists()) {
                    target = new File(super.fileName + '.' + (i + 1));
                    TraceServerLog.debug("Renaming file " + file + " to " + target);
                    file.renameTo(target);
                }
            }
            target = new File(super.fileName + "." + 1);
            this.closeFile();
            file = new File(super.fileName);
            TraceServerLog.debug("Renaming file " + file + " to " + target);
            file.renameTo(target);
        }
        try {
            this.setFile(super.fileName, false, super.bufferedIO, super.bufferSize);
        }
        catch (final IOException ex) {
            TraceServerLog.error("setFile(" + super.fileName + ", false) call failed.", ex);
        }
    }
    
    public synchronized void setFile(final String pathname, final boolean b, final boolean b2, final int n) throws IOException {
        super.setFile(pathname, b, super.bufferedIO, super.bufferSize);
        if (b) {
            final File f = new File(pathname);
            ((CountingQuietWriter)super.qw).setCount(f.length());
        }
    }
    
    public void setMaxBackupIndex(final int maxBackupIndex) {
        this.maxBackupIndex = maxBackupIndex;
    }
    
    public void setMaximumFileSize(final long maxFileSize) {
        this.maxFileSize = maxFileSize;
    }
    
    public void setMaxFileSize(final String s) {
        this.maxFileSize = toFileSize(s, this.maxFileSize + 1L);
    }
    
    protected void setQWForFiles(final Writer writer) {
        super.qw = new CountingQuietWriter(writer, super.errorHandler);
    }
    
    protected void subAppend(final ITraceEvent traceEvent) {
        super.subAppend(traceEvent);
        if (super.fileName != null && ((CountingQuietWriter)super.qw).getCount() >= this.maxFileSize) {
            this.rollOver();
        }
    }
    
    public static long toFileSize(final String str, final long n) {
        if (str == null) {
            return n;
        }
        String s = str.trim().toUpperCase();
        long n2 = 1L;
        int index;
        if ((index = s.indexOf("KB")) != -1) {
            n2 = 1024L;
            s = s.substring(0, index);
        }
        else if ((index = s.indexOf("MB")) != -1) {
            n2 = 1048576L;
            s = s.substring(0, index);
        }
        else if ((index = s.indexOf("GB")) != -1) {
            n2 = 1073741824L;
            s = s.substring(0, index);
        }
        if (s != null) {
            try {
                return Long.valueOf(s).longValue() * n2;
            }
            catch (final NumberFormatException ex) {
                TraceServerLog.error("[" + s + "] is not in proper int form.");
                TraceServerLog.error("[" + str + "] not in expected format.", ex);
            }
        }
        return n;
    }
    
    public class CountingQuietWriter extends QuietWriter
    {
        protected long count;
        
        public CountingQuietWriter(final Writer writer, final IErrorHandler errorHandler) {
            super(writer, errorHandler);
        }
        
        public void write(final char[] array, final int n, final int n2) {
            try {
                super.out.write(array, n, n2);
                this.count += n2;
            }
            catch (final IOException ex) {
                super.errorHandler.error("Write failure.", ex, 1);
            }
        }
        
        public void write(final String str) {
            try {
                super.out.write(str);
                this.count += str.length();
            }
            catch (final IOException ex) {
                super.errorHandler.error("Write failure.", ex, 1);
            }
        }
        
        public long getCount() {
            return this.count;
        }
        
        public void setCount(final long count) {
            this.count = count;
        }
    }
}
