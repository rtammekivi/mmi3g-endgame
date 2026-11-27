/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.mostinfo;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.mostinfo.DeviceInfoDataImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.mostinfo.DSIMOSTInfoListener;

public class DSIMOSTInfoListenerImpl
extends DSIListenerImpl {
    public DSIMOSTInfoListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)58, 0);
    }

    public DSIMOSTInfoListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)58, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateMostNodeCount(DSIStream dSIStream) throws IOException {
        short s;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMostNodeCount(...)");
        }
        short s2 = s = dSIStream.getElementShort();
        int n = dSIStream.getElementInt();
        DSIMOSTInfoListener dSIMOSTInfoListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIMOSTInfoListener = (DSIMOSTInfoListener)iterator.next();
            try {
                if (!(null == dSIMOSTInfoListener || !this.isSetNotification(dSIMOSTInfoListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener.updateMostNodeCount(s2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMostNodeCount' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMostNodeCount' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMostNodeCount' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMostNodeCount!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIMOSTInfoListener dSIMOSTInfoListener2 = dSIMOSTInfoListener;
                if (null != dSIMOSTInfoListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener2.asyncException(8101, "class cast exception in installed listeners of DSIMOSTInfoListener!", 0);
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

    public void updateMostCommunicationState(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMostCommunicationState(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIMOSTInfoListener dSIMOSTInfoListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIMOSTInfoListener = (DSIMOSTInfoListener)iterator.next();
            try {
                if (!(null == dSIMOSTInfoListener || !this.isSetNotification(dSIMOSTInfoListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener.updateMostCommunicationState(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMostCommunicationState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMostCommunicationState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMostCommunicationState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMostCommunicationState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIMOSTInfoListener dSIMOSTInfoListener2 = dSIMOSTInfoListener;
                if (null != dSIMOSTInfoListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener2.asyncException(8101, "class cast exception in installed listeners of DSIMOSTInfoListener!", 0);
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

    public void updateDeviceInfoData(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDeviceInfoData(...)");
        }
        DeviceInfoDataImpl deviceInfoDataImpl = new DeviceInfoDataImpl();
        deviceInfoDataImpl.decodePayload(dSIStream);
        DeviceInfoDataImpl deviceInfoDataImpl2 = deviceInfoDataImpl;
        int n = dSIStream.getElementInt();
        DSIMOSTInfoListener dSIMOSTInfoListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIMOSTInfoListener = (DSIMOSTInfoListener)iterator.next();
            try {
                if (!(null == dSIMOSTInfoListener || !this.isSetNotification(dSIMOSTInfoListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener.updateDeviceInfoData(deviceInfoDataImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDeviceInfoData' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDeviceInfoData' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDeviceInfoData' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDeviceInfoData!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIMOSTInfoListener dSIMOSTInfoListener2 = dSIMOSTInfoListener;
                if (null != dSIMOSTInfoListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener2.asyncException(8101, "class cast exception in installed listeners of DSIMOSTInfoListener!", 0);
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

    public void deviceInfo(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling deviceInfo(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        short s = dSIStream.getElementShort();
        int n3 = dSIStream.getElementInt();
        short[] sArray = dSIStream.getElementShortArray();
        DSIMOSTInfoListener dSIMOSTInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIMOSTInfoListener = (DSIMOSTInfoListener)this.listeners.get(i);
                if (null != dSIMOSTInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener.deviceInfo(n, n2, s, n3, sArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'deviceInfo' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'deviceInfo' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'deviceInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of deviceInfo!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIMOSTInfoListener!", 0);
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

    public void fBlockList(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling fBlockList(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        int[] nArray = dSIStream.getElementIntArray();
        DSIMOSTInfoListener dSIMOSTInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIMOSTInfoListener = (DSIMOSTInfoListener)this.listeners.get(i);
                if (null != dSIMOSTInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener.fBlockList(n, n2, nArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'fBlockList' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'fBlockList' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'fBlockList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of fBlockList!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIMOSTInfoListener!", 0);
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

    public void groupAddress(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling groupAddress(...)");
        }
        int n = dSIStream.getElementInt();
        short s = dSIStream.getElementShort();
        int n2 = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIMOSTInfoListener dSIMOSTInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIMOSTInfoListener = (DSIMOSTInfoListener)this.listeners.get(i);
                if (null != dSIMOSTInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIMOSTInfoListener.groupAddress(n, s, n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'groupAddress' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'groupAddress' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'groupAddress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of groupAddress!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIMOSTInfoListener!", 0);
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
                    this.updateMostNodeCount(dSIStream);
                    break;
                }
                case 2: {
                    this.updateMostCommunicationState(dSIStream);
                    break;
                }
                case 3: {
                    this.updateDeviceInfoData(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIMOSTInfo listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.deviceInfo(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.fBlockList(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.groupAddress(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIMOSTInfo listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

