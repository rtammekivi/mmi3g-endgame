/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sss;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sss.DSISSSListener;

public class DSISSSListenerImpl
extends DSIListenerImpl {
    public DSISSSListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)19, 0);
    }

    public DSISSSListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)19, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateGcfState(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateGcfState(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSISSSListener dSISSSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISSSListener = (DSISSSListener)iterator.next();
            try {
                if (!(null == dSISSSListener || !this.isSetNotification(dSISSSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISSSListener.updateGcfState(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateGcfState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateGcfState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateGcfState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateGcfState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISSSListener dSISSSListener2 = dSISSSListener;
                if (null != dSISSSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISSSListener2.asyncException(8101, "class cast exception in installed listeners of DSISSSListener!", 0);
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

    public void updateAvailableLanguages(DSIStream dSIStream) throws IOException {
        String[] stringArray;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAvailableLanguages(...)");
        }
        String[] stringArray2 = stringArray = dSIStream.getElementStringArray();
        int n = dSIStream.getElementInt();
        DSISSSListener dSISSSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISSSListener = (DSISSSListener)iterator.next();
            try {
                if (!(null == dSISSSListener || !this.isSetNotification(dSISSSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISSSListener.updateAvailableLanguages(stringArray2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAvailableLanguages' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAvailableLanguages' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAvailableLanguages' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAvailableLanguages!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISSSListener dSISSSListener2 = dSISSSListener;
                if (null != dSISSSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISSSListener2.asyncException(8101, "class cast exception in installed listeners of DSISSSListener!", 0);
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

    public void gcfCommand(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling gcfCommand(...)");
        }
        String string = dSIStream.getElementString();
        DSISSSListener dSISSSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISSSListener = (DSISSSListener)this.listeners.get(i);
                if (null != dSISSSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISSSListener.gcfCommand(string);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'gcfCommand' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'gcfCommand' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'gcfCommand' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of gcfCommand!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISSSListener!", 0);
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

    public void setLanguage(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setLanguage(...)");
        }
        int n = dSIStream.getElementInt();
        DSISSSListener dSISSSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISSSListener = (DSISSSListener)this.listeners.get(i);
                if (null != dSISSSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISSSListener.setLanguage(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'setLanguage' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'setLanguage' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'setLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of setLanguage!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISSSListener!", 0);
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
                    this.updateGcfState(dSIStream);
                    break;
                }
                case 2: {
                    this.updateAvailableLanguages(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSISSS listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.gcfCommand(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.setLanguage(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSISSS listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

