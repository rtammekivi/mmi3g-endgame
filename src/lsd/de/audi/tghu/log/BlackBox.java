// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.log;

import de.audi.atip.log.LogEntry;
import java.io.PrintStream;
import java.util.ArrayList;
import de.audi.atip.log.BufferedLogSink;
import de.audi.atip.log.AbstractLogSink;

public class BlackBox extends AbstractLogSink implements BufferedLogSink
{
    private ArrayList content;
    private int size;
    private int start;
    private boolean active;
    private PrintStream out;
    
    public BlackBox(final int size) {
        this.content = null;
        this.size = 0;
        this.start = 0;
        this.out = null;
        this.size = size;
        this.start = 0;
        this.content = new ArrayList(size);
        this.startBuffering();
    }
    
    public void setOut(final PrintStream out) {
        this.out = out;
    }
    
    public PrintStream getOut() {
        return this.out;
    }
    
    public synchronized void writeLog(final LogEntry logEntry) {
        if (logEntry != null && this.active) {
            logEntry.occupyEntry();
            if (this.start < this.content.size()) {
                LogEntry logEntry5;
                (logEntry5 = (LogEntry)this.content.set(this.start, logEntry)).closeEntry();
            }
            else {
                this.content.add(this.start, logEntry);
            }
            ++this.start;
            if (this.start >= this.size) {
                this.start = 0;
            }
        }
    }
    
    public int getBufferSize() {
        return this.size;
    }
    
    public synchronized void setBufferSize(final int size) {
        final ArrayList content = new ArrayList(size);
        int n = 0;
        int n2 = this.content.size() - size;
        LogEntry logEntry4;
        for (int i = this.start; i < this.content.size(); ++i) {
            if (n < size && n2 <= 0) {
                content.add(this.content.get(i));
                ++n;
            }
            else {
                (logEntry4 = (LogEntry)this.content.get(i)).closeEntry();
                --n2;
            }
        }
        for (int j = 0; j < this.start; ++j) {
            if (n < size && n2 <= 0) {
                content.add(this.content.get(j));
                ++n;
            }
            else {
                (logEntry4 = (LogEntry)this.content.get(j)).closeEntry();
                --n2;
            }
        }
        this.start = ((n < size) ? n : 0);
        this.size = size;
        this.content = content;
    }
    
    public synchronized void clearBuffer() {
        LogEntry logEntry1;
        for (int i = 0; i < this.content.size(); ++i) {
            (logEntry1 = (LogEntry)this.content.get(i)).closeEntry();
        }
        this.content.clear();
        this.start = 0;
    }
    
    public void dumpBuffer() {
        final ArrayList content;
        final int start;
        synchronized (this) {
            content = this.content;
            start = this.start;
            this.content = new ArrayList(this.size);
            this.start = 0;
        }
        if (this.getOut() != null) {
            LogEntry logEntry;
            for (int i = start; i < content.size(); ++i) {
                logEntry = (LogEntry)content.get(i);
                logEntry.print(this.getOut());
                this.getOut().println();
                logEntry.closeEntry();
            }
            for (int j = 0; j < start; ++j) {
                logEntry = (LogEntry)content.get(j);
                logEntry.print(this.getOut());
                this.getOut().println();
                logEntry.closeEntry();
            }
        }
        content.clear();
    }
    
    public void startBuffering() {
        this.active = true;
    }
    
    public void stopBuffering() {
        this.active = false;
    }
}
