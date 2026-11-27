/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.powermanagement;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.powermanagement.DSIPowerManagementListener;

public class DSIPowerManagementListenerImpl
extends DSIListenerImpl {
    public DSIPowerManagementListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)9, 0);
    }

    public DSIPowerManagementListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)9, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updatePowerManagementState(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updatePowerManagementState(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIPowerManagementListener dSIPowerManagementListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIPowerManagementListener = (DSIPowerManagementListener)iterator.next();
            try {
                if (!(null == dSIPowerManagementListener || !this.isSetNotification(dSIPowerManagementListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPowerManagementListener.updatePowerManagementState(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updatePowerManagementState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updatePowerManagementState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePowerManagementState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updatePowerManagementState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIPowerManagementListener dSIPowerManagementListener2 = dSIPowerManagementListener;
                if (null != dSIPowerManagementListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPowerManagementListener2.asyncException(8101, "class cast exception in installed listeners of DSIPowerManagementListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void processNotification(DSIStream dSIStream) throws IOException {
        if (null != dSIStream) {
            switch (dSIStream.getSubType()) {
                case 1: {
                    this.updatePowerManagementState(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIPowerManagement listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
    }

    public boolean processStream(DSIStream dSIStream) throws IOException {
        if (this.componentType != dSIStream.getComponentType()) {
            return false;
        }
        if (this.instance != dSIStream.getInstanceNumber()) {
            return false;
        }
        return super.processStream(dSIStream);
    }
}

