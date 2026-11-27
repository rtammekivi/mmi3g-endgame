/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.ITraceEvent;
import de.audi.tghu.dsitrace.TraceStats;
import org.dsi.ifc.base.DSIListener;

public interface ITraceRegistry {
    public IDSIListenerFacade getListenerFacade(DSIListener var1, String var2);

    public void registerListenerFacade(IDSIListenerFacade var1);

    public ITraceEvent registryToEvent();

    public void callAppenders(ITraceEvent var1);

    public ITraceEvent newInternalEvent(String var1);

    public void setTraceScopes(String[] var1);

    public TraceStats getTraceStats();
}

