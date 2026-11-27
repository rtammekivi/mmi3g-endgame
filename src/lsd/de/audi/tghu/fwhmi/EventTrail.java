// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.fwhmi;

import java.io.PrintStream;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.event.ATIPEvent;

public class EventTrail
{
    private static final int LOG_SIZE = 100;
    TrailEntry[] trail;
    int start;
    TrailEntry current;
    
    public EventTrail() {
        this.trail = new TrailEntry[100];
        this.start = 0;
        this.current = null;
    }
    
    TrailEntry getNextEntry() {
        this.current = this.trail[this.start];
        if (this.current == null) {
            this.current = new TrailEntry();
            this.trail[this.start] = this.current;
        }
        ++this.start;
        if (this.start >= 100) {
            this.start = 0;
        }
        return this.current;
    }
    
    TrailEntry getCurrentEntry() {
        return this.current;
    }
    
    public void logEventDispatch(final ATIPEvent atipEvent) {
        final TrailEntry nextEntry = this.getNextEntry();
        nextEntry.started = System.currentTimeMillis();
        nextEntry.posted = atipEvent.getPosted();
        nextEntry.done = 0L;
        nextEntry.event = atipEvent.toString();
        nextEntry.screen = ((FwHMI)Framework.getHMIService()).getCurrentScreen();
        nextEntry.popup = ((FwHMI)Framework.getHMIService()).getCurrentPopup();
    }
    
    public void logEventDone() {
        final TrailEntry currentEntry = this.getCurrentEntry();
        if (currentEntry != null) {
            currentEntry.done = System.currentTimeMillis();
        }
    }
    
    public void dump(final PrintStream printStream) {
        printStream.println("processed Events: ");
        for (int i = this.start; i < this.trail.length; ++i) {
            if (this.trail[i] != null) {
                this.trail[i].dump(printStream);
            }
        }
        for (int j = 0; j < this.start; ++j) {
            if (this.trail[j] != null) {
                this.trail[j].dump(printStream);
            }
        }
    }
    
    private class TrailEntry
    {
        long posted;
        long started;
        long done;
        String event;
        int screen;
        int popup;
        
        public void dump(final PrintStream printStream) {
            printStream.print("posted: ");
            printStream.print(this.posted);
            printStream.print(" started: ");
            printStream.print(this.started);
            printStream.print(" done: ");
            printStream.print(this.done);
            printStream.print(" screen: ");
            printStream.print(this.screen);
            printStream.print(" popup: ");
            printStream.print(this.popup);
            printStream.print(" event: ");
            printStream.print(this.event);
            printStream.println();
        }
    }
}
