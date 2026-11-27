/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.diaghmiattribs;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.diaghmiattribs.UnitTypesImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribsListener;

public class DSIDiagHMIAttribsListenerImpl
extends DSIListenerImpl {
    public DSIDiagHMIAttribsListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)60, 0);
    }

    public DSIDiagHMIAttribsListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)60, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateSwitchUser(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSwitchUser(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateSwitchUser(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSwitchUser' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSwitchUser' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSwitchUser' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSwitchUser!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateDeleteMemory(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDeleteMemory(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateDeleteMemory(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDeleteMemory' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDeleteMemory' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDeleteMemory' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDeleteMemory!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateHMIState(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateHMIState(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateHMIState(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateHMIState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateHMIState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateHMIState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateHMIState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateTrafficProgramState(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateTrafficProgramState(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateTrafficProgramState(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateTrafficProgramState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateTrafficProgramState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTrafficProgramState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateTrafficProgramState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateEngineeringMenuState(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateEngineeringMenuState(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateEngineeringMenuState(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateEngineeringMenuState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateEngineeringMenuState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEngineeringMenuState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateEngineeringMenuState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updatePopUpFlag(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updatePopUpFlag(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updatePopUpFlag(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updatePopUpFlag' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updatePopUpFlag' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePopUpFlag' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updatePopUpFlag!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateMenuTimeOut(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMenuTimeOut(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateMenuTimeOut(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMenuTimeOut' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMenuTimeOut' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMenuTimeOut' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMenuTimeOut!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateDiagnosticMode(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDiagnosticMode(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateDiagnosticMode(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDiagnosticMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDiagnosticMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDiagnosticMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDiagnosticMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateUnitSettings(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateUnitSettings(...)");
        }
        UnitTypesImpl unitTypesImpl = new UnitTypesImpl();
        unitTypesImpl.decodePayload(dSIStream);
        UnitTypesImpl unitTypesImpl2 = unitTypesImpl;
        int n = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateUnitSettings(unitTypesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateUnitSettings' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateUnitSettings' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateUnitSettings' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateUnitSettings!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateTestPictureDisplay(DSIStream dSIStream) throws IOException {
        short s;
        if (this.isDebugLevel()) {
            this.DBG("calling updateTestPictureDisplay(...)");
        }
        short s2 = s = dSIStream.getElementShort();
        int n = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateTestPictureDisplay(s2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateTestPictureDisplay' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateTestPictureDisplay' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTestPictureDisplay' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateTestPictureDisplay!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updateSourceSwitch(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSourceSwitch(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updateSourceSwitch(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSourceSwitch' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSourceSwitch' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSourceSwitch' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSourceSwitch!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updatePmlPassword(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updatePmlPassword(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updatePmlPassword(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updatePmlPassword' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updatePmlPassword' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePmlPassword' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updatePmlPassword!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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

    public void updatePmlLevel(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updatePmlLevel(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIDiagHMIAttribsListener = (DSIDiagHMIAttribsListener)iterator.next();
            try {
                if (!(null == dSIDiagHMIAttribsListener || !this.isSetNotification(dSIDiagHMIAttribsListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener.updatePmlLevel(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updatePmlLevel' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updatePmlLevel' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePmlLevel' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updatePmlLevel!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIDiagHMIAttribsListener dSIDiagHMIAttribsListener2 = dSIDiagHMIAttribsListener;
                if (null != dSIDiagHMIAttribsListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIDiagHMIAttribsListener2.asyncException(8101, "class cast exception in installed listeners of DSIDiagHMIAttribsListener!", 0);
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
                    this.updateSwitchUser(dSIStream);
                    break;
                }
                case 2: {
                    this.updateDeleteMemory(dSIStream);
                    break;
                }
                case 3: {
                    this.updateHMIState(dSIStream);
                    break;
                }
                case 4: {
                    this.updateTrafficProgramState(dSIStream);
                    break;
                }
                case 5: {
                    this.updateEngineeringMenuState(dSIStream);
                    break;
                }
                case 6: {
                    this.updatePopUpFlag(dSIStream);
                    break;
                }
                case 7: {
                    this.updateMenuTimeOut(dSIStream);
                    break;
                }
                case 8: {
                    this.updateDiagnosticMode(dSIStream);
                    break;
                }
                case 9: {
                    this.updateUnitSettings(dSIStream);
                    break;
                }
                case 10: {
                    this.updateTestPictureDisplay(dSIStream);
                    break;
                }
                case 11: {
                    this.updateSourceSwitch(dSIStream);
                    break;
                }
                case 12: {
                    this.updatePmlPassword(dSIStream);
                    break;
                }
                case 13: {
                    this.updatePmlLevel(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIDiagHMIAttribs listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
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

