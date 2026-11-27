/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.datadisplay;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.datadisplay.CFrameStatusImpl;
import com.harmanbecker.dsi.datadisplay.CVersionImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.datadisplay.DSIDataDisplayListener;

public class DSIDataDisplayListenerImpl
extends DSIListenerImpl {
    public DSIDataDisplayListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)20, 0);
    }

    public DSIDataDisplayListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)20, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateCombiState(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCombiState(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDataDisplayListener dSIDataDisplayListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDataDisplayListener = (DSIDataDisplayListener)iterator.next();
            try {
                if (!(null == dSIDataDisplayListener || !this.isSetNotification(dSIDataDisplayListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener.updateCombiState(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCombiState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCombiState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCombiState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCombiState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDataDisplayListener dSIDataDisplayListener2 = dSIDataDisplayListener;
                if (null != dSIDataDisplayListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener2.asyncException(8101, "class cast exception in installed listeners of DSIDataDisplayListener!", 0);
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

    public void updateCombiVersion(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCombiVersion(...)");
        }
        CVersionImpl cVersionImpl = new CVersionImpl();
        cVersionImpl.decodePayload(dSIStream);
        CVersionImpl cVersionImpl2 = cVersionImpl;
        int n = dSIStream.getElementInt();
        DSIDataDisplayListener dSIDataDisplayListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDataDisplayListener = (DSIDataDisplayListener)iterator.next();
            try {
                if (!(null == dSIDataDisplayListener || !this.isSetNotification(dSIDataDisplayListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener.updateCombiVersion(cVersionImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCombiVersion' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCombiVersion' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCombiVersion' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCombiVersion!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDataDisplayListener dSIDataDisplayListener2 = dSIDataDisplayListener;
                if (null != dSIDataDisplayListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener2.asyncException(8101, "class cast exception in installed listeners of DSIDataDisplayListener!", 0);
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

    public void updateNumOfStateLines(DSIStream dSIStream) throws IOException {
        byte by;
        if (this.isDebugLevel()) {
            this.DBG("calling updateNumOfStateLines(...)");
        }
        byte by2 = by = dSIStream.getElementByte();
        int n = dSIStream.getElementInt();
        DSIDataDisplayListener dSIDataDisplayListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDataDisplayListener = (DSIDataDisplayListener)iterator.next();
            try {
                if (!(null == dSIDataDisplayListener || !this.isSetNotification(dSIDataDisplayListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener.updateNumOfStateLines(by2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateNumOfStateLines' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateNumOfStateLines' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNumOfStateLines' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateNumOfStateLines!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDataDisplayListener dSIDataDisplayListener2 = dSIDataDisplayListener;
                if (null != dSIDataDisplayListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener2.asyncException(8101, "class cast exception in installed listeners of DSIDataDisplayListener!", 0);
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

    public void updateNumOfListLines(DSIStream dSIStream) throws IOException {
        byte by;
        if (this.isDebugLevel()) {
            this.DBG("calling updateNumOfListLines(...)");
        }
        byte by2 = by = dSIStream.getElementByte();
        int n = dSIStream.getElementInt();
        DSIDataDisplayListener dSIDataDisplayListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDataDisplayListener = (DSIDataDisplayListener)iterator.next();
            try {
                if (!(null == dSIDataDisplayListener || !this.isSetNotification(dSIDataDisplayListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener.updateNumOfListLines(by2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateNumOfListLines' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateNumOfListLines' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNumOfListLines' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateNumOfListLines!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDataDisplayListener dSIDataDisplayListener2 = dSIDataDisplayListener;
                if (null != dSIDataDisplayListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener2.asyncException(8101, "class cast exception in installed listeners of DSIDataDisplayListener!", 0);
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

    public void updateStateLineFrame(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateStateLineFrame(...)");
        }
        CFrameStatusImpl cFrameStatusImpl = new CFrameStatusImpl();
        cFrameStatusImpl.decodePayload(dSIStream);
        CFrameStatusImpl cFrameStatusImpl2 = cFrameStatusImpl;
        int n = dSIStream.getElementInt();
        DSIDataDisplayListener dSIDataDisplayListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDataDisplayListener = (DSIDataDisplayListener)iterator.next();
            try {
                if (!(null == dSIDataDisplayListener || !this.isSetNotification(dSIDataDisplayListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener.updateStateLineFrame(cFrameStatusImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateStateLineFrame' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateStateLineFrame' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateStateLineFrame' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateStateLineFrame!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDataDisplayListener dSIDataDisplayListener2 = dSIDataDisplayListener;
                if (null != dSIDataDisplayListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener2.asyncException(8101, "class cast exception in installed listeners of DSIDataDisplayListener!", 0);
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

    public void updateListFrame(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateListFrame(...)");
        }
        CFrameStatusImpl cFrameStatusImpl = new CFrameStatusImpl();
        cFrameStatusImpl.decodePayload(dSIStream);
        CFrameStatusImpl cFrameStatusImpl2 = cFrameStatusImpl;
        int n = dSIStream.getElementInt();
        DSIDataDisplayListener dSIDataDisplayListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDataDisplayListener = (DSIDataDisplayListener)iterator.next();
            try {
                if (!(null == dSIDataDisplayListener || !this.isSetNotification(dSIDataDisplayListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener.updateListFrame(cFrameStatusImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateListFrame' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateListFrame' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateListFrame' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateListFrame!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDataDisplayListener dSIDataDisplayListener2 = dSIDataDisplayListener;
                if (null != dSIDataDisplayListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener2.asyncException(8101, "class cast exception in installed listeners of DSIDataDisplayListener!", 0);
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

    public void updateRouteGuidanceFrame(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRouteGuidanceFrame(...)");
        }
        CFrameStatusImpl cFrameStatusImpl = new CFrameStatusImpl();
        cFrameStatusImpl.decodePayload(dSIStream);
        CFrameStatusImpl cFrameStatusImpl2 = cFrameStatusImpl;
        int n = dSIStream.getElementInt();
        DSIDataDisplayListener dSIDataDisplayListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDataDisplayListener = (DSIDataDisplayListener)iterator.next();
            try {
                if (!(null == dSIDataDisplayListener || !this.isSetNotification(dSIDataDisplayListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener.updateRouteGuidanceFrame(cFrameStatusImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRouteGuidanceFrame' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRouteGuidanceFrame' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRouteGuidanceFrame' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRouteGuidanceFrame!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDataDisplayListener dSIDataDisplayListener2 = dSIDataDisplayListener;
                if (null != dSIDataDisplayListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener2.asyncException(8101, "class cast exception in installed listeners of DSIDataDisplayListener!", 0);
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

    public void frameState(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling frameState(...)");
        }
        int n = dSIStream.getElementInt();
        DSIDataDisplayListener dSIDataDisplayListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIDataDisplayListener = (DSIDataDisplayListener)this.listeners.get(i);
                if (null != dSIDataDisplayListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDataDisplayListener.frameState(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'frameState' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'frameState' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'frameState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of frameState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIDataDisplayListener!", 0);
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
                    this.updateCombiState(dSIStream);
                    break;
                }
                case 2: {
                    this.updateCombiVersion(dSIStream);
                    break;
                }
                case 3: {
                    this.updateNumOfStateLines(dSIStream);
                    break;
                }
                case 4: {
                    this.updateNumOfListLines(dSIStream);
                    break;
                }
                case 5: {
                    this.updateStateLineFrame(dSIStream);
                    break;
                }
                case 6: {
                    this.updateListFrame(dSIStream);
                    break;
                }
                case 7: {
                    this.updateRouteGuidanceFrame(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIDataDisplay listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.frameState(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIDataDisplay listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

