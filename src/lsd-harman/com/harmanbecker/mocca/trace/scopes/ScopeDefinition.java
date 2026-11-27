// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.mocca.trace.scopes;

public class ScopeDefinition
{
    private String mName;
    private byte mMessageFilter;
    private byte mMediaFilter;
    private int id;
    
    public ScopeDefinition(final String mName, final byte mMessageFilter, final byte mMediaFilter) {
        this.mName = mName;
        this.mMessageFilter = mMessageFilter;
        this.mMediaFilter = mMediaFilter;
    }
    
    public ScopeDefinition(final String s) {
        this(s, (byte)0, (byte)0);
    }
    
    public byte getMediaFilter() {
        return this.mMediaFilter;
    }
    
    public void setMediaFilter(final byte mMediaFilter) {
        this.mMediaFilter = mMediaFilter;
    }
    
    public byte getMessageFilter() {
        return this.mMessageFilter;
    }
    
    public void setMessageFilter(final byte mMessageFilter) {
        this.mMessageFilter = mMessageFilter;
    }
    
    public String getName() {
        return this.mName;
    }
    
    public void setName(final String mName) {
        this.mName = mName;
    }
    
    public int getId() {
        return this.id;
    }
    
    public void setId(final int id) {
        this.id = id;
    }
}
