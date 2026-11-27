/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.keypanel;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.keypanel.EncoderInfoImpl;
import com.harmanbecker.dsi.keypanel.KeyInfoImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.keypanel.DSIKeyPanelListener;

public class DSIKeyPanelListenerImpl
extends DSIListenerImpl {
    public DSIKeyPanelListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)8, 0);
    }

    public DSIKeyPanelListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)8, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateKey(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateKey(...)");
        }
        KeyInfoImpl keyInfoImpl = new KeyInfoImpl();
        keyInfoImpl.decodePayload(dSIStream);
        KeyInfoImpl keyInfoImpl2 = keyInfoImpl;
        int n = dSIStream.getElementInt();
        DSIKeyPanelListener dSIKeyPanelListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIKeyPanelListener = (DSIKeyPanelListener)iterator.next();
            try {
                if (!(null == dSIKeyPanelListener || !this.isSetNotification(dSIKeyPanelListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIKeyPanelListener.updateKey(keyInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateKey' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateKey' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateKey' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateKey!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIKeyPanelListener dSIKeyPanelListener2 = dSIKeyPanelListener;
                if (null != dSIKeyPanelListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIKeyPanelListener2.asyncException(8101, "class cast exception in installed listeners of DSIKeyPanelListener!", 0);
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

    public void updateEncoder(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEncoder(...)");
        }
        EncoderInfoImpl encoderInfoImpl = new EncoderInfoImpl();
        encoderInfoImpl.decodePayload(dSIStream);
        EncoderInfoImpl encoderInfoImpl2 = encoderInfoImpl;
        int n = dSIStream.getElementInt();
        DSIKeyPanelListener dSIKeyPanelListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIKeyPanelListener = (DSIKeyPanelListener)iterator.next();
            try {
                if (!(null == dSIKeyPanelListener || !this.isSetNotification(dSIKeyPanelListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIKeyPanelListener.updateEncoder(encoderInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateEncoder' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateEncoder' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEncoder' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateEncoder!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIKeyPanelListener dSIKeyPanelListener2 = dSIKeyPanelListener;
                if (null != dSIKeyPanelListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIKeyPanelListener2.asyncException(8101, "class cast exception in installed listeners of DSIKeyPanelListener!", 0);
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
                    this.updateKey(dSIStream);
                    break;
                }
                case 2: {
                    this.updateEncoder(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIKeyPanel listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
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

