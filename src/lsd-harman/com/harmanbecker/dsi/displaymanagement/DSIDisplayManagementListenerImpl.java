/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.displaymanagement;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.displaymanagement.DSIDisplayManagementListener;

public class DSIDisplayManagementListenerImpl
extends DSIListenerImpl {
    public DSIDisplayManagementListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)24, 0);
    }

    public DSIDisplayManagementListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)24, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void getExtents(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getExtents(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.getExtents(n, n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getExtents' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getExtents' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getExtents' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getExtents!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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

    public void activeContext(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling activeContext(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.activeContext(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'activeContext' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'activeContext' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'activeContext' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of activeContext!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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

    public void fadeStarted(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling fadeStarted(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.fadeStarted(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'fadeStarted' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'fadeStarted' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'fadeStarted' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of fadeStarted!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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

    public void fadeComplete(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling fadeComplete(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.fadeComplete(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'fadeComplete' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'fadeComplete' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'fadeComplete' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of fadeComplete!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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

    public void getDisplayPower(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getDisplayPower(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.getDisplayPower(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getDisplayPower' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getDisplayPower' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getDisplayPower' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getDisplayPower!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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

    public void getBrightness(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getBrightness(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.getBrightness(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getBrightness' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getBrightness' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getBrightness' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getBrightness!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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

    public void getContrast(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getContrast(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.getContrast(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getContrast' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getContrast' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getContrast' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getContrast!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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

    public void getColor(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getColor(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.getColor(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getColor' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getColor' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getColor' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getColor!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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

    public void getTint(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getTint(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIDisplayManagementListener dSIDisplayManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDisplayManagementListener = (DSIDisplayManagementListener)this.listeners.get(i);
                if (null != dSIDisplayManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDisplayManagementListener.getTint(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'getTint' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'getTint' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'getTint' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of getTint!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDisplayManagementListener!", 0);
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
                        this.getExtents(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.activeContext(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.fadeStarted(dSIStream);
                        break;
                    }
                    case 2003: {
                        this.fadeComplete(dSIStream);
                        break;
                    }
                    case 2004: {
                        this.getDisplayPower(dSIStream);
                        break;
                    }
                    case 2005: {
                        this.getBrightness(dSIStream);
                        break;
                    }
                    case 2006: {
                        this.getContrast(dSIStream);
                        break;
                    }
                    case 2007: {
                        this.getColor(dSIStream);
                        break;
                    }
                    case 2008: {
                        this.getTint(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIDisplayManagement listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

