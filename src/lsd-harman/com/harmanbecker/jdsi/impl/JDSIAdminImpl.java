/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi.impl;

import com.harmanbecker.dsi.base.DSIDiagnose;
import com.harmanbecker.jdsi.JDSIActivator;
import com.harmanbecker.jdsi.JDSIManager;
import org.dsi.ifc.admin.JDSIAdmin;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public class JDSIAdminImpl
implements JDSIAdmin {
    JDSIActivator parent;

    public JDSIAdminImpl(JDSIActivator jDSIActivator) {
        this.parent = jDSIActivator;
    }

    public boolean startService(String string, int n) throws DSIFatalException, DSINonFatalException {
        boolean bl = false;
        if (null != this.parent) {
            bl = this.parent.startServiceAdapter(string, new Integer(n));
        }
        return bl;
    }

    public boolean stopService(String string, int n) throws DSIFatalException, DSINonFatalException {
        boolean bl = false;
        if (null != this.parent) {
            bl = this.parent.stopServiceAdapter(string, new Integer(n));
        }
        return bl;
    }

    public boolean restartService(String string, int n) throws DSIFatalException, DSINonFatalException {
        if (null != this.parent) {
            if (this.stopService(string, n) && this.startService(string, n)) {
                return true;
            }
            throw new DSIFatalException("unable to restart service '" + string + ":" + n + "'");
        }
        return false;
    }

    public String[] diagnoseGetSummaryReceivedStreams() {
        if (null != this.parent) {
            final JDSIManager manager = this.parent.getManager();
            if (null != manager) {
                final DSIDiagnose diagnose = manager.getDiagnose();
                if (null != diagnose) {
                    return diagnose.getRcvBuffer();
                }
            }
        }
        return null;
    }
}

