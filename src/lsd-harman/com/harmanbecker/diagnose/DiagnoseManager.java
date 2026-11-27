/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.diagnose;

import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIChannel;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamFactory;
import com.harmanbecker.jdsi.impl.JDSIProperties;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public class DiagnoseManager
implements DSIManager {
    private boolean enabledDebug = false;

    public DiagnoseManager() {
        try {
            String string = JDSIProperties.getPropertyLogLevel();
            Integer.valueOf(string);
            if (null != string && Integer.parseInt(string) >= 3) {
                this.enabledDebug = true;
            }
        }
        catch (NumberFormatException numberFormatException) {
            this.enabledDebug = false;
        }
    }

    public boolean addListener(String string, int n, DSIListener dSIListener) throws DSINonFatalException {
        return false;
    }

    public void removeListener(String string, int n, DSIListener dSIListener) throws DSINonFatalException {
    }

    public void addService(short s, int n, DSIBaseImpl dSIBaseImpl, String string, DSIListenerImpl dSIListenerImpl) {
        String string2 = dSIBaseImpl.getShortName();
        while (26 > string2.length()) {
            string2 = string2 + " ";
        }
        String string3 = dSIBaseImpl.getServiceAdapterVersion();
        System.out.println(" " + string2 + ": " + string3 + " inst:" + n + " ct:" + s);
    }

    public DSIChannel getChannel() {
        return null;
    }

    public DSIStream getStreamSend() {
        return null;
    }

    public DSIStream getStreamRecv() {
        return null;
    }

    public int generateHandle() {
        return 0;
    }

    public boolean processStream(DSIStream dSIStream) {
        return false;
    }

    public void log(int n, String string) {
    }

    public void ERR(String string) {
    }

    public void ERR(Throwable throwable) {
    }

    public void WARNING(String string) {
    }

    public void INFO(String string) {
    }

    public void DBG(String string) {
    }

    public DSIStreamFactory getStreamFactory() {
        return null;
    }

    public DSIListenerImpl getInternalListener(short s, int n) {
        return null;
    }

    public DSIChannel getChannel(int n) {
        return null;
    }

    public boolean isDebugEnabled() {
        return this.enabledDebug;
    }

    public int getServicePrio(short s, int n) {
        return 5;
    }
}

