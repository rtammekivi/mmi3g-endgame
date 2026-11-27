/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.audiomanagement;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;

public class DSIAudioManagementListenerImpl
extends DSIListenerImpl {
    public DSIAudioManagementListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)4, 0);
    }

    public DSIAudioManagementListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)4, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateAMAvailable(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAMAvailable(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSIAudioManagementListener dSIAudioManagementListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIAudioManagementListener = (DSIAudioManagementListener)iterator.next();
            try {
                if (!(null == dSIAudioManagementListener || !this.isSetNotification(dSIAudioManagementListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener.updateAMAvailable(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAMAvailable' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAMAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAMAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAMAvailable!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIAudioManagementListener dSIAudioManagementListener2 = dSIAudioManagementListener;
                if (null != dSIAudioManagementListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener2.asyncException(8101, "class cast exception in installed listeners of DSIAudioManagementListener!", 0);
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

    public void stopConnection(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling stopConnection(...)");
        }
        int n = dSIStream.getElementInt();
        DSIAudioManagementListener dSIAudioManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIAudioManagementListener = (DSIAudioManagementListener)this.listeners.get(i);
                if (null != dSIAudioManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener.stopConnection(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'stopConnection' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'stopConnection' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'stopConnection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of stopConnection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIAudioManagementListener!", 0);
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

    public void pauseConnection(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling pauseConnection(...)");
        }
        int n = dSIStream.getElementInt();
        DSIAudioManagementListener dSIAudioManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIAudioManagementListener = (DSIAudioManagementListener)this.listeners.get(i);
                if (null != dSIAudioManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener.pauseConnection(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'pauseConnection' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'pauseConnection' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'pauseConnection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of pauseConnection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIAudioManagementListener!", 0);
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

    public void startConnection(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling startConnection(...)");
        }
        int n = dSIStream.getElementInt();
        DSIAudioManagementListener dSIAudioManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIAudioManagementListener = (DSIAudioManagementListener)this.listeners.get(i);
                if (null != dSIAudioManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener.startConnection(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'startConnection' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'startConnection' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'startConnection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of startConnection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIAudioManagementListener!", 0);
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

    public void errorConnection(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling errorConnection(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIAudioManagementListener dSIAudioManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIAudioManagementListener = (DSIAudioManagementListener)this.listeners.get(i);
                if (null != dSIAudioManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener.errorConnection(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'errorConnection' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'errorConnection' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'errorConnection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of errorConnection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIAudioManagementListener!", 0);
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

    public void fadedIn(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling fadedIn(...)");
        }
        int n = dSIStream.getElementInt();
        DSIAudioManagementListener dSIAudioManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIAudioManagementListener = (DSIAudioManagementListener)this.listeners.get(i);
                if (null != dSIAudioManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener.fadedIn(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'fadedIn' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'fadedIn' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'fadedIn' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of fadedIn!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIAudioManagementListener!", 0);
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

    public void responseActiveConnection(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseActiveConnection(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIAudioManagementListener dSIAudioManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIAudioManagementListener = (DSIAudioManagementListener)this.listeners.get(i);
                if (null != dSIAudioManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener.responseActiveConnection(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseActiveConnection' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseActiveConnection' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseActiveConnection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseActiveConnection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIAudioManagementListener!", 0);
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

    public void responseActiveEntertainmentConnection(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseActiveEntertainmentConnection(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIAudioManagementListener dSIAudioManagementListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIAudioManagementListener = (DSIAudioManagementListener)this.listeners.get(i);
                if (null != dSIAudioManagementListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIAudioManagementListener.responseActiveEntertainmentConnection(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseActiveEntertainmentConnection' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseActiveEntertainmentConnection' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseActiveEntertainmentConnection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseActiveEntertainmentConnection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIAudioManagementListener!", 0);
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
                    this.updateAMAvailable(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIAudioManagement listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.stopConnection(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.pauseConnection(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.startConnection(dSIStream);
                        break;
                    }
                    case 2003: {
                        this.errorConnection(dSIStream);
                        break;
                    }
                    case 2004: {
                        this.fadedIn(dSIStream);
                        break;
                    }
                    case 2005: {
                        this.responseActiveConnection(dSIStream);
                        break;
                    }
                    case 2006: {
                        this.responseActiveEntertainmentConnection(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIAudioManagement listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

