/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi.impl;

import com.harmanbecker.dsi.base.DSILog;
import com.harmanbecker.jdsi.JDSIActivator;
import com.harmanbecker.jdsi.impl.JDSIProperties;
import org.dsi.ifc.shell.DSIShellListener;

public class JDSIShellListener
implements DSIShellListener {
    JDSIActivator activator = null;
    boolean noStateReflection = false;

    public JDSIShellListener(JDSIActivator jDSIActivator) {
        this.activator = jDSIActivator;
        this.noStateReflection = JDSIProperties.isPropertyNoStateReflection();
    }

    public void asyncException(int n, String string, int n2) {
        if (null != this.activator && null != this.activator.getManager()) {
            DSILog.getInstance().ERROR("JDSIShellListener::asyncException(" + n + "," + string + "," + n2 + ")");
        }
        System.err.println("JDSIShellListener::asyncException(" + n + "," + string + "," + n2 + ")");
    }

    public void componentState(short s, int i, int i2) {
        if (null != this.activator) {
            if (null != this.activator.getManager()) {
                this.activator.getManager().INFO(new StringBuffer().append("received component state - ct:").append((int) s).append(",inst:").append(i).append(",state:").append(i2).toString());
            }
            if (false == this.noStateReflection) {
                if (1 == i2) {
                    this.activator.registerServiceAdapter(s, i);
                } else {
                    this.activator.unregisterServiceAdapter(s, i);
                }
            }
        }
    }
}

