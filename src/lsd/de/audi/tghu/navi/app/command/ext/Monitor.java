// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.navi.app.command.ext;

import de.audi.tghu.navi.app.command.CommandList;
import java.util.HashSet;
import java.util.Set;

public class Monitor
{
    protected Set monitoredCommandlists;
    
    public Monitor() {
        this.monitoredCommandlists = new HashSet();
    }
    
    public void prologue(final CommandList list) {
        synchronized (this.monitoredCommandlists) {
            this.monitoredCommandlists.add(list);
        }
    }
    
    public void epilogue(final CommandList list) {
        synchronized (this.monitoredCommandlists) {
            this.monitoredCommandlists.remove(list);
        }
    }
    
    public boolean isActive() {
        synchronized (this.monitoredCommandlists) {
            return !this.monitoredCommandlists.isEmpty();
        }
    }
}
