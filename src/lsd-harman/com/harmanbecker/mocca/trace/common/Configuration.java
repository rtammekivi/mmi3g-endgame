// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.mocca.trace.common;

import com.harmanbecker.trace.IConfigurationListener;
import java.util.HashSet;
import java.util.ArrayList;
import com.harmanbecker.trace.IConfigurationProvider;

public class Configuration implements IConfigurationProvider
{
    private ArrayList listeners;
    private HashSet listenerSet;
    private static final String MSG0 = "The listener inctance must not be null";
    
    public Configuration() {
        this.listeners = new ArrayList();
        this.listenerSet = new HashSet();
    }
    
    public void updateConfig(final boolean b) {
        IConfigurationListener[] array = null;
        synchronized (this.listeners) {
            final int size = this.listeners.size();
            if (size == 0) {
                return;
            }
            array = (IConfigurationListener[])this.listeners.toArray(new IConfigurationListener[size]);
        }
        for (int i = 0; i < array.length; ++i) {
            array[i].processConfigChanged(b);
        }
    }
    
    public void updateConfig(final String s, final int n) {
        IConfigurationListener[] array = null;
        synchronized (this.listeners) {
            final int size = this.listeners.size();
            if (size == 0) {
                return;
            }
            array = (IConfigurationListener[])this.listeners.toArray(new IConfigurationListener[size]);
        }
        for (int i = 0; i < array.length; ++i) {
            array[i].scopeConfigChanged(s, n);
        }
    }
    
    public boolean addConfigListener(final IConfigurationListener configurationListener) {
        if (configurationListener == null) {
            throw new IllegalArgumentException("The listener inctance must not be null");
        }
        synchronized (this.listeners) {
            if (this.listenerSet.contains(configurationListener)) {
                return false;
            }
            this.listeners.add(configurationListener);
            this.listenerSet.add(configurationListener);
        }
        return true;
    }
    
    public boolean removeConfigListener(final IConfigurationListener configurationListener) {
        if (configurationListener == null) {
            throw new IllegalArgumentException("The listener inctance must not be null");
        }
        synchronized (this.listeners) {
            if (!this.listenerSet.contains(configurationListener)) {
                return false;
            }
            this.listeners.remove(configurationListener);
            this.listenerSet.remove(configurationListener);
        }
        return true;
    }
}
