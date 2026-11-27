/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdllogging;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdllogging.DSISwdlLoggingListener;

public class DSISwdlLoggingListenerImpl
extends DSIListenerImpl {
    public DSISwdlLoggingListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)47, 0);
    }

    public DSISwdlLoggingListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)47, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void getHistory(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getHistory(...)");
        }
        String[] stringArray = dSIStream.getElementStringArray();
        int[] nArray = dSIStream.getElementIntArray();
        DSISwdlLoggingListener dSISwdlLoggingListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlLoggingListener = (DSISwdlLoggingListener)this.listeners.get(i);
                if (null != dSISwdlLoggingListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlLoggingListener.getHistory(stringArray, nArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getHistory' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getHistory' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getHistory' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getHistory!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlLoggingListener!", 0);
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

    public void setUpdate(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling setUpdate(...)");
        }
        int n = dSIStream.getElementInt();
        DSISwdlLoggingListener dSISwdlLoggingListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlLoggingListener = (DSISwdlLoggingListener)this.listeners.get(i);
                if (null != dSISwdlLoggingListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlLoggingListener.setUpdate(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'setUpdate' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'setUpdate' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'setUpdate' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of setUpdate!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlLoggingListener!", 0);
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

    public void getGeneralInformation(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getGeneralInformation(...)");
        }
        boolean bl = dSIStream.getElementBoolean();
        String string = dSIStream.getElementString();
        String string2 = dSIStream.getElementString();
        boolean bl2 = dSIStream.getElementBoolean();
        String string3 = dSIStream.getElementString();
        int n = dSIStream.getElementInt();
        int[] nArray = dSIStream.getElementIntArray();
        boolean bl3 = dSIStream.getElementBoolean();
        int n2 = dSIStream.getElementInt();
        int[] nArray2 = dSIStream.getElementIntArray();
        DSISwdlLoggingListener dSISwdlLoggingListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlLoggingListener = (DSISwdlLoggingListener)this.listeners.get(i);
                if (null != dSISwdlLoggingListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlLoggingListener.getGeneralInformation(bl, string, string2, bl2, string3, n, nArray, bl3, n2, nArray2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getGeneralInformation' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getGeneralInformation' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getGeneralInformation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getGeneralInformation!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlLoggingListener!", 0);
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

    public void getUnusualEvents(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getUnusualEvents(...)");
        }
        int[] nArray = dSIStream.getElementIntArray();
        String[] stringArray = dSIStream.getElementStringArray();
        DSISwdlLoggingListener dSISwdlLoggingListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlLoggingListener = (DSISwdlLoggingListener)this.listeners.get(i);
                if (null != dSISwdlLoggingListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlLoggingListener.getUnusualEvents(nArray, stringArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getUnusualEvents' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getUnusualEvents' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getUnusualEvents' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getUnusualEvents!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlLoggingListener!", 0);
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

    public void getUnusualEvent(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getUnusualEvent(...)");
        }
        int n = dSIStream.getElementInt();
        String string = dSIStream.getElementString();
        String string2 = dSIStream.getElementString();
        String string3 = dSIStream.getElementString();
        byte by = dSIStream.getElementByte();
        int n2 = dSIStream.getElementInt();
        DSISwdlLoggingListener dSISwdlLoggingListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlLoggingListener = (DSISwdlLoggingListener)this.listeners.get(i);
                if (null != dSISwdlLoggingListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlLoggingListener.getUnusualEvent(n, string, string2, string3, by, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getUnusualEvent' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getUnusualEvent' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getUnusualEvent' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getUnusualEvent!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlLoggingListener!", 0);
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
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.getHistory(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.setUpdate(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.getGeneralInformation(dSIStream);
                        break;
                    }
                    case 2003: {
                        this.getUnusualEvents(dSIStream);
                        break;
                    }
                    case 2004: {
                        this.getUnusualEvent(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSISwdlLogging listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

