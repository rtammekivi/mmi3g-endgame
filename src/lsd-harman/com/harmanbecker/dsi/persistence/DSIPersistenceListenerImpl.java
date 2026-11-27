/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.persistence;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.persistence.DSIPersistenceListener;

public class DSIPersistenceListenerImpl
extends DSIListenerImpl {
    public DSIPersistenceListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)12, 0);
    }

    public DSIPersistenceListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)12, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateActiveSQLDatabaseMedium(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveSQLDatabaseMedium(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIPersistenceListener = (DSIPersistenceListener)iterator.next();
            try {
                if (!(null == dSIPersistenceListener || !this.isSetNotification(dSIPersistenceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.updateActiveSQLDatabaseMedium(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateActiveSQLDatabaseMedium' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateActiveSQLDatabaseMedium' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveSQLDatabaseMedium' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateActiveSQLDatabaseMedium!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIPersistenceListener dSIPersistenceListener2 = dSIPersistenceListener;
                if (null != dSIPersistenceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener2.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void writeInt(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling writeInt(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.writeInt(n, l, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'writeInt' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'writeInt' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'writeInt' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of writeInt!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void readInt(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling readInt(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int n2 = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.readInt(n, l, n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'readInt' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'readInt' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'readInt' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of readInt!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void writeBuffer(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling writeBuffer(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.writeBuffer(n, l, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'writeBuffer' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'writeBuffer' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'writeBuffer' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of writeBuffer!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void readBuffer(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling readBuffer(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        byte[] byArray = dSIStream.getElementByteArray();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.readBuffer(n, l, byArray, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'readBuffer' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'readBuffer' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'readBuffer' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of readBuffer!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void writeString(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling writeString(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.writeString(n, l, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'writeString' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'writeString' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'writeString' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of writeString!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void readString(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling readString(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        String string = dSIStream.getElementString();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.readString(n, l, string, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'readString' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'readString' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'readString' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of readString!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void writeArray(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling writeArray(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.writeArray(n, l, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'writeArray' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'writeArray' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'writeArray' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of writeArray!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void readArray(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling readArray(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int[] nArray = dSIStream.getElementIntArray();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.readArray(n, l, nArray, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'readArray' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'readArray' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'readArray' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of readArray!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void writeIntSet(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling writeIntSet(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.writeIntSet(n, l, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'writeIntSet' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'writeIntSet' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'writeIntSet' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of writeIntSet!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void readIntSet(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling readIntSet(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int[] nArray = dSIStream.getElementIntArray();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.readIntSet(n, l, nArray, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'readIntSet' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'readIntSet' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'readIntSet' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of readIntSet!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void writeStringSet(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling writeStringSet(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.writeStringSet(n, l, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'writeStringSet' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'writeStringSet' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'writeStringSet' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of writeStringSet!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void readStringSet(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling readStringSet(...)");
        }
        int n = dSIStream.getElementInt();
        long l = dSIStream.getElementLong();
        String[] stringArray = dSIStream.getElementStringArray();
        int n2 = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.readStringSet(n, l, stringArray, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'readStringSet' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'readStringSet' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'readStringSet' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of readStringSet!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void getVisibleSystemLanguages(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getVisibleSystemLanguages(...)");
        }
        String string = dSIStream.getElementString();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.getVisibleSystemLanguages(string);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getVisibleSystemLanguages' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getVisibleSystemLanguages' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getVisibleSystemLanguages' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getVisibleSystemLanguages!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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

    public void flushSQLDatabase(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling flushSQLDatabase(...)");
        }
        int n = dSIStream.getElementInt();
        DSIPersistenceListener dSIPersistenceListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIPersistenceListener = (DSIPersistenceListener)this.listeners.get(i);
                if (null != dSIPersistenceListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIPersistenceListener.flushSQLDatabase(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'flushSQLDatabase' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'flushSQLDatabase' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'flushSQLDatabase' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of flushSQLDatabase!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIPersistenceListener!", 0);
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
                    this.updateActiveSQLDatabaseMedium(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIPersistence listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.writeInt(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.readInt(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.writeBuffer(dSIStream);
                        break;
                    }
                    case 2003: {
                        this.readBuffer(dSIStream);
                        break;
                    }
                    case 2004: {
                        this.writeString(dSIStream);
                        break;
                    }
                    case 2005: {
                        this.readString(dSIStream);
                        break;
                    }
                    case 2006: {
                        this.writeArray(dSIStream);
                        break;
                    }
                    case 2007: {
                        this.readArray(dSIStream);
                        break;
                    }
                    case 2008: {
                        this.writeIntSet(dSIStream);
                        break;
                    }
                    case 2009: {
                        this.readIntSet(dSIStream);
                        break;
                    }
                    case 2010: {
                        this.writeStringSet(dSIStream);
                        break;
                    }
                    case 2011: {
                        this.readStringSet(dSIStream);
                        break;
                    }
                    case 2012: {
                        this.getVisibleSystemLanguages(dSIStream);
                        break;
                    }
                    case 2013: {
                        this.flushSQLDatabase(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIPersistence listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

