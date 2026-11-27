/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIChannel;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIStreamFactory;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public interface DSIManager {
    public boolean addListener(String var1, int var2, DSIListener var3) throws DSINonFatalException;

    public DSIListenerImpl getInternalListener(short var1, int var2);

    public void removeListener(String var1, int var2, DSIListener var3) throws DSINonFatalException;

    public void addService(short var1, int var2, DSIBaseImpl var3, String var4, DSIListenerImpl var5);

    public DSIChannel getChannel(int var1);

    public int generateHandle();

    public DSIStreamFactory getStreamFactory();

    public boolean isDebugEnabled();

    public int getServicePrio(short var1, int var2);
}

