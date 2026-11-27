/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tunerannouncement;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncementListener;

public class DSITunerAnnouncementListenerImpl
extends DSIListenerImpl {
    public DSITunerAnnouncementListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)34, 0);
    }

    public DSITunerAnnouncementListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)34, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateFilter(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateFilter(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSITunerAnnouncementListener dSITunerAnnouncementListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITunerAnnouncementListener = (DSITunerAnnouncementListener)iterator.next();
            try {
                if (!(null == dSITunerAnnouncementListener || !this.isSetNotification(dSITunerAnnouncementListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITunerAnnouncementListener.updateFilter(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateFilter' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateFilter' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFilter' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateFilter!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITunerAnnouncementListener dSITunerAnnouncementListener2 = dSITunerAnnouncementListener;
                if (null != dSITunerAnnouncementListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITunerAnnouncementListener2.asyncException(8101, "class cast exception in installed listeners of DSITunerAnnouncementListener!", 0);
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

    public void updateAvailability(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAvailability(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSITunerAnnouncementListener dSITunerAnnouncementListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITunerAnnouncementListener = (DSITunerAnnouncementListener)iterator.next();
            try {
                if (!(null == dSITunerAnnouncementListener || !this.isSetNotification(dSITunerAnnouncementListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITunerAnnouncementListener.updateAvailability(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAvailability' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAvailability' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAvailability' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAvailability!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITunerAnnouncementListener dSITunerAnnouncementListener2 = dSITunerAnnouncementListener;
                if (null != dSITunerAnnouncementListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITunerAnnouncementListener2.asyncException(8101, "class cast exception in installed listeners of DSITunerAnnouncementListener!", 0);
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

    public void updateStatus(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateStatus(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSITunerAnnouncementListener dSITunerAnnouncementListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITunerAnnouncementListener = (DSITunerAnnouncementListener)iterator.next();
            try {
                if (!(null == dSITunerAnnouncementListener || !this.isSetNotification(dSITunerAnnouncementListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITunerAnnouncementListener.updateStatus(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateStatus' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateStatus!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITunerAnnouncementListener dSITunerAnnouncementListener2 = dSITunerAnnouncementListener;
                if (null != dSITunerAnnouncementListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITunerAnnouncementListener2.asyncException(8101, "class cast exception in installed listeners of DSITunerAnnouncementListener!", 0);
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

    public void updateStationName(DSIStream dSIStream) throws IOException {
        String string;
        if (this.isDebugLevel()) {
            this.DBG("calling updateStationName(...)");
        }
        String string2 = string = dSIStream.getElementString();
        int n = dSIStream.getElementInt();
        DSITunerAnnouncementListener dSITunerAnnouncementListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITunerAnnouncementListener = (DSITunerAnnouncementListener)iterator.next();
            try {
                if (!(null == dSITunerAnnouncementListener || !this.isSetNotification(dSITunerAnnouncementListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITunerAnnouncementListener.updateStationName(string2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateStationName' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateStationName' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateStationName' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateStationName!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITunerAnnouncementListener dSITunerAnnouncementListener2 = dSITunerAnnouncementListener;
                if (null != dSITunerAnnouncementListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITunerAnnouncementListener2.asyncException(8101, "class cast exception in installed listeners of DSITunerAnnouncementListener!", 0);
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
                    this.updateFilter(dSIStream);
                    break;
                }
                case 2: {
                    this.updateAvailability(dSIStream);
                    break;
                }
                case 3: {
                    this.updateStatus(dSIStream);
                    break;
                }
                case 4: {
                    this.updateStationName(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSITunerAnnouncement listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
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

