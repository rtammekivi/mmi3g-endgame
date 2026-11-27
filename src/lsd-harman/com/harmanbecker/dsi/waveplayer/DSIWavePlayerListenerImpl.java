/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.waveplayer;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.waveplayer.DSIWavePlayerListener;

public class DSIWavePlayerListenerImpl
extends DSIListenerImpl {
    public DSIWavePlayerListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)21, 0);
    }

    public DSIWavePlayerListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)21, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updatePlayToneInfo(DSIStream dSIStream) throws IOException {
        short s;
        if (this.isDebugLevel()) {
            this.DBG("calling updatePlayToneInfo(...)");
        }
        short s2 = s = dSIStream.getElementShort();
        int n = dSIStream.getElementInt();
        DSIWavePlayerListener dSIWavePlayerListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIWavePlayerListener = (DSIWavePlayerListener)iterator.next();
            try {
                if (!(null == dSIWavePlayerListener || !this.isSetNotification(dSIWavePlayerListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIWavePlayerListener.updatePlayToneInfo(s2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updatePlayToneInfo' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updatePlayToneInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePlayToneInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updatePlayToneInfo!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIWavePlayerListener dSIWavePlayerListener2 = dSIWavePlayerListener;
                if (null != dSIWavePlayerListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIWavePlayerListener2.asyncException(8101, "class cast exception in installed listeners of DSIWavePlayerListener!", 0);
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

    public void updateAudioRequest(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAudioRequest(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIWavePlayerListener dSIWavePlayerListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIWavePlayerListener = (DSIWavePlayerListener)iterator.next();
            try {
                if (!(null == dSIWavePlayerListener || !this.isSetNotification(dSIWavePlayerListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIWavePlayerListener.updateAudioRequest(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAudioRequest' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAudioRequest' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAudioRequest' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAudioRequest!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIWavePlayerListener dSIWavePlayerListener2 = dSIWavePlayerListener;
                if (null != dSIWavePlayerListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIWavePlayerListener2.asyncException(8101, "class cast exception in installed listeners of DSIWavePlayerListener!", 0);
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

    public void setPlayTone(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setPlayTone(...)");
        }
        int n = dSIStream.getElementInt();
        DSIWavePlayerListener dSIWavePlayerListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIWavePlayerListener = (DSIWavePlayerListener)this.listeners.get(i);
                if (null != dSIWavePlayerListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIWavePlayerListener.setPlayTone(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'setPlayTone' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'setPlayTone' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'setPlayTone' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of setPlayTone!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIWavePlayerListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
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

    public void audioTrigger(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling audioTrigger(...)");
        }
        int n = dSIStream.getElementInt();
        DSIWavePlayerListener dSIWavePlayerListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIWavePlayerListener = (DSIWavePlayerListener)this.listeners.get(i);
                if (null != dSIWavePlayerListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIWavePlayerListener.audioTrigger(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'audioTrigger' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'audioTrigger' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'audioTrigger' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of audioTrigger!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIWavePlayerListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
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
                    this.updatePlayToneInfo(dSIStream);
                    break;
                }
                case 2: {
                    this.updateAudioRequest(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIWavePlayer listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.setPlayTone(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.audioTrigger(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIWavePlayer listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
                        break;
                    }
                }
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.ERR(8011, dSINonFatalException.getMessage());
            }
            catch (DSIFatalException dSIFatalException) {
                this.ERR(8012, dSIFatalException.getMessage());
            }
            catch (IOException iOException) {
                this.ERR(8013, iOException.getMessage());
            }
        }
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

