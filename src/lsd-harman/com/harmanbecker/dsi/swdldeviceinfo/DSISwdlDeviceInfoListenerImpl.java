/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.swdldeviceinfo;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfoListener;

public class DSISwdlDeviceInfoListenerImpl
extends DSIListenerImpl {
    public DSISwdlDeviceInfoListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)46, 0);
    }

    public DSISwdlDeviceInfoListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)46, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateSummaryChanged(DSIStream dSIStream) throws IOException {
        String string;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSummaryChanged(...)");
        }
        String string2 = string = dSIStream.getElementString();
        int n = dSIStream.getElementInt();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)iterator.next();
            try {
                if (!(null == dSISwdlDeviceInfoListener || !this.isSetNotification(dSISwdlDeviceInfoListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.updateSummaryChanged(string2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSummaryChanged' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSummaryChanged' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSummaryChanged' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSummaryChanged!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener2 = dSISwdlDeviceInfoListener;
                if (null != dSISwdlDeviceInfoListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener2.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getDevices(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getDevices(...)");
        }
        String[] stringArray = dSIStream.getElementStringArray();
        int[] nArray = dSIStream.getElementIntArray();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getDevices(stringArray, nArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getDevices' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getDevices' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getDevices' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getDevices!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getModules(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getModules(...)");
        }
        String[] stringArray = dSIStream.getElementStringArray();
        int[] nArray = dSIStream.getElementIntArray();
        short[] sArray = dSIStream.getElementShortArray();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getModules(stringArray, nArray, sArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getModules' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getModules' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getModules' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getModules!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getLanguages(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getLanguages(...)");
        }
        String[] stringArray = dSIStream.getElementStringArray();
        short s = dSIStream.getElementShort();
        short s2 = dSIStream.getElementShort();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getLanguages(stringArray, s, s2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getLanguages' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getLanguages' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getLanguages' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getLanguages!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getErrors(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getErrors(...)");
        }
        int[] nArray = dSIStream.getElementIntArray();
        short[] sArray = dSIStream.getElementShortArray();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getErrors(nArray, sArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getErrors' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getErrors' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getErrors' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getErrors!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void isDataModule(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling isDataModule(...)");
        }
        boolean bl = dSIStream.getElementBoolean();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.isDataModule(bl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'isDataModule' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'isDataModule' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'isDataModule' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of isDataModule!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void isNoExclusiveBoloUpdate(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling isNoExclusiveBoloUpdate(...)");
        }
        boolean bl = dSIStream.getElementBoolean();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.isNoExclusiveBoloUpdate(bl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'isNoExclusiveBoloUpdate' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'isNoExclusiveBoloUpdate' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'isNoExclusiveBoloUpdate' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of isNoExclusiveBoloUpdate!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getVersions(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getVersions(...)");
        }
        long[] lArray = dSIStream.getElementLongArray();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getVersions(lArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getVersions' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getVersions' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getVersions' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getVersions!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getTargetVersions(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getTargetVersions(...)");
        }
        long[] lArray = dSIStream.getElementLongArray();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getTargetVersions(lArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getTargetVersions' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getTargetVersions' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getTargetVersions' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getTargetVersions!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getAdditionalInfo(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getAdditionalInfo(...)");
        }
        int[] nArray = dSIStream.getElementIntArray();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getAdditionalInfo(nArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getAdditionalInfo' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getAdditionalInfo' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getAdditionalInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getAdditionalInfo!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getFileNames(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getFileNames(...)");
        }
        String[] stringArray = dSIStream.getElementStringArray();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getFileNames(stringArray);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getFileNames' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getFileNames' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getFileNames' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getFileNames!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getFileDetails(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getFileDetails(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        long l2 = dSIStream.getElementLong();
        long l3 = dSIStream.getElementLong();
        boolean bl = dSIStream.getElementBoolean();
        boolean bl2 = dSIStream.getElementBoolean();
        String string = dSIStream.getElementString();
        String string2 = dSIStream.getElementString();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getFileDetails(n, l, l2, l3, bl, bl2, string, string2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getFileDetails' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getFileDetails' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getFileDetails' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getFileDetails!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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

    public void getInfoFilePath(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getInfoFilePath(...)");
        }
        String string = dSIStream.getElementString();
        String string2 = dSIStream.getElementString();
        DSISwdlDeviceInfoListener dSISwdlDeviceInfoListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISwdlDeviceInfoListener = (DSISwdlDeviceInfoListener)this.listeners.get(i);
                if (null != dSISwdlDeviceInfoListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISwdlDeviceInfoListener.getInfoFilePath(string, string2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getInfoFilePath' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getInfoFilePath' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getInfoFilePath' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getInfoFilePath!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISwdlDeviceInfoListener!", 0);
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
                    this.updateSummaryChanged(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSISwdlDeviceInfo listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.getDevices(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.getModules(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.getLanguages(dSIStream);
                        break;
                    }
                    case 2003: {
                        this.getErrors(dSIStream);
                        break;
                    }
                    case 2004: {
                        this.isDataModule(dSIStream);
                        break;
                    }
                    case 2005: {
                        this.isNoExclusiveBoloUpdate(dSIStream);
                        break;
                    }
                    case 2006: {
                        this.getVersions(dSIStream);
                        break;
                    }
                    case 2007: {
                        this.getTargetVersions(dSIStream);
                        break;
                    }
                    case 2008: {
                        this.getAdditionalInfo(dSIStream);
                        break;
                    }
                    case 2009: {
                        this.getFileNames(dSIStream);
                        break;
                    }
                    case 2010: {
                        this.getFileDetails(dSIStream);
                        break;
                    }
                    case 2011: {
                        this.getInfoFilePath(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSISwdlDeviceInfo listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

