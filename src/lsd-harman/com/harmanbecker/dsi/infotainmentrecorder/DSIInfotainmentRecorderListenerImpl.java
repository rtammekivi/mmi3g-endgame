/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.infotainmentrecorder;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener;

public class DSIInfotainmentRecorderListenerImpl
extends DSIListenerImpl {
    public DSIInfotainmentRecorderListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)56, 0);
    }

    public DSIInfotainmentRecorderListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)56, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateEnabledTriggers(DSIStream dSIStream) throws IOException {
        boolean[] blArray;
        if (this.isDebugLevel()) {
            this.DBG("calling updateEnabledTriggers(...)");
        }
        boolean[] blArray2 = blArray = dSIStream.getElementBooleanArray();
        int n = dSIStream.getElementInt();
        DSIInfotainmentRecorderListener dSIInfotainmentRecorderListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIInfotainmentRecorderListener = (DSIInfotainmentRecorderListener)iterator.next();
            try {
                if (!(null == dSIInfotainmentRecorderListener || !this.isSetNotification(dSIInfotainmentRecorderListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIInfotainmentRecorderListener.updateEnabledTriggers(blArray2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateEnabledTriggers' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateEnabledTriggers' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEnabledTriggers' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateEnabledTriggers!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIInfotainmentRecorderListener dSIInfotainmentRecorderListener2 = dSIInfotainmentRecorderListener;
                if (null != dSIInfotainmentRecorderListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIInfotainmentRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIInfotainmentRecorderListener!", 0);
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

    public void updateAvailableFids(DSIStream dSIStream) throws IOException {
        int[] nArray;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAvailableFids(...)");
        }
        int[] nArray2 = nArray = dSIStream.getElementIntArray();
        int n = dSIStream.getElementInt();
        DSIInfotainmentRecorderListener dSIInfotainmentRecorderListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIInfotainmentRecorderListener = (DSIInfotainmentRecorderListener)iterator.next();
            try {
                if (!(null == dSIInfotainmentRecorderListener || !this.isSetNotification(dSIInfotainmentRecorderListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIInfotainmentRecorderListener.updateAvailableFids(nArray2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAvailableFids' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAvailableFids' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAvailableFids' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAvailableFids!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIInfotainmentRecorderListener dSIInfotainmentRecorderListener2 = dSIInfotainmentRecorderListener;
                if (null != dSIInfotainmentRecorderListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIInfotainmentRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIInfotainmentRecorderListener!", 0);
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
                    this.updateEnabledTriggers(dSIStream);
                    break;
                }
                case 2: {
                    this.updateAvailableFids(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIInfotainmentRecorder listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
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

