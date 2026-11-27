/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.cardriverassistance;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.cardriverassistance.ACCCapabilitiesImpl;
import com.harmanbecker.dsi.cardriverassistance.AWVCapabilitiesImpl;
import com.harmanbecker.dsi.cardriverassistance.LDWCapabilitiesImpl;
import com.harmanbecker.dsi.cardriverassistance.MKECapabilitiesImpl;
import com.harmanbecker.dsi.cardriverassistance.SWACapabilitiesImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.cardriverassistance.DSICarDriverAssistanceListener;

public class DSICarDriverAssistanceListenerImpl
extends DSIListenerImpl {
    public DSICarDriverAssistanceListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)53, 0);
    }

    public DSICarDriverAssistanceListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)53, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateATTR_LDW_CAPABILITIES(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_LDW_CAPABILITIES(...)");
        }
        LDWCapabilitiesImpl lDWCapabilitiesImpl = new LDWCapabilitiesImpl();
        lDWCapabilitiesImpl.decodePayload(dSIStream);
        LDWCapabilitiesImpl lDWCapabilitiesImpl2 = lDWCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_LDW_CAPABILITIES(lDWCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_LDW_CAPABILITIES' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_LDW_CAPABILITIES' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_LDW_CAPABILITIES' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_LDW_CAPABILITIES!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_LDW_WARNING_TIME(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_LDW_WARNING_TIME(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_LDW_WARNING_TIME(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_LDW_WARNING_TIME' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_LDW_WARNING_TIME' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_LDW_WARNING_TIME' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_LDW_WARNING_TIME!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_LDW_STEERING_WHEEL_VIBRATION(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_LDW_STEERING_WHEEL_VIBRATION(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_LDW_STEERING_WHEEL_VIBRATION(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_LDW_STEERING_WHEEL_VIBRATION' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_LDW_STEERING_WHEEL_VIBRATION' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_LDW_STEERING_WHEEL_VIBRATION' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_LDW_STEERING_WHEEL_VIBRATION!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_LDW_SYSTEM(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_LDW_SYSTEM(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_LDW_SYSTEM(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_LDW_SYSTEM' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_LDW_SYSTEM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_LDW_SYSTEM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_LDW_SYSTEM!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_SWA_CAPABILITIES(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_SWA_CAPABILITIES(...)");
        }
        SWACapabilitiesImpl sWACapabilitiesImpl = new SWACapabilitiesImpl();
        sWACapabilitiesImpl.decodePayload(dSIStream);
        SWACapabilitiesImpl sWACapabilitiesImpl2 = sWACapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_SWA_CAPABILITIES(sWACapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_SWA_CAPABILITIES' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_SWA_CAPABILITIES' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_SWA_CAPABILITIES' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_SWA_CAPABILITIES!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_SWA_SYSTEM(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_SWA_SYSTEM(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_SWA_SYSTEM(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_SWA_SYSTEM' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_SWA_SYSTEM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_SWA_SYSTEM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_SWA_SYSTEM!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_SWA_WARNING_TIME(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_SWA_WARNING_TIME(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_SWA_WARNING_TIME(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_SWA_WARNING_TIME' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_SWA_WARNING_TIME' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_SWA_WARNING_TIME' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_SWA_WARNING_TIME!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_SWA_BRIGHTNESS(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_SWA_BRIGHTNESS(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_SWA_BRIGHTNESS(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_SWA_BRIGHTNESS' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_SWA_BRIGHTNESS' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_SWA_BRIGHTNESS' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_SWA_BRIGHTNESS!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_SWA_FREQUENCE(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_SWA_FREQUENCE(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_SWA_FREQUENCE(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_SWA_FREQUENCE' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_SWA_FREQUENCE' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_SWA_FREQUENCE' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_SWA_FREQUENCE!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_ACC_CAPABILITIES(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_ACC_CAPABILITIES(...)");
        }
        ACCCapabilitiesImpl aCCCapabilitiesImpl = new ACCCapabilitiesImpl();
        aCCCapabilitiesImpl.decodePayload(dSIStream);
        ACCCapabilitiesImpl aCCCapabilitiesImpl2 = aCCCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_ACC_CAPABILITIES(aCCCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_ACC_CAPABILITIES' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_ACC_CAPABILITIES' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_ACC_CAPABILITIES' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_ACC_CAPABILITIES!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_ACC_GONG_VOLUME(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_ACC_GONG_VOLUME(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_ACC_GONG_VOLUME(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_ACC_GONG_VOLUME' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_ACC_GONG_VOLUME' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_ACC_GONG_VOLUME' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_ACC_GONG_VOLUME!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_ACC_TIME_GAP(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_ACC_TIME_GAP(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_ACC_TIME_GAP(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_ACC_TIME_GAP' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_ACC_TIME_GAP' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_ACC_TIME_GAP' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_ACC_TIME_GAP!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_ACC_DRIVING_PROGRAM(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_ACC_DRIVING_PROGRAM(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_ACC_DRIVING_PROGRAM(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_ACC_DRIVING_PROGRAM' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_ACC_DRIVING_PROGRAM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_ACC_DRIVING_PROGRAM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_ACC_DRIVING_PROGRAM!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_AWV_CAPABILITIES(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_AWV_CAPABILITIES(...)");
        }
        AWVCapabilitiesImpl aWVCapabilitiesImpl = new AWVCapabilitiesImpl();
        aWVCapabilitiesImpl.decodePayload(dSIStream);
        AWVCapabilitiesImpl aWVCapabilitiesImpl2 = aWVCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_AWV_CAPABILITIES(aWVCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_AWV_CAPABILITIES' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_AWV_CAPABILITIES' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_AWV_CAPABILITIES' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_AWV_CAPABILITIES!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_AWV_SYSTEM(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_AWV_SYSTEM(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_AWV_SYSTEM(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_AWV_SYSTEM' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_AWV_SYSTEM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_AWV_SYSTEM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_AWV_SYSTEM!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_AWV_WARNING(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_AWV_WARNING(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_AWV_WARNING(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_AWV_WARNING' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_AWV_WARNING' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_AWV_WARNING' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_AWV_WARNING!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_HCA_STEERING_WHEEL_VIBRATION(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_HCA_STEERING_WHEEL_VIBRATION(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_HCA_STEERING_WHEEL_VIBRATION(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_HCA_STEERING_WHEEL_VIBRATION' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_HCA_STEERING_WHEEL_VIBRATION' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_HCA_STEERING_WHEEL_VIBRATION' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_HCA_STEERING_WHEEL_VIBRATION!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_HCA_STEERING_WHEEL_INTERVENTION(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_HCA_STEERING_WHEEL_INTERVENTION(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_HCA_STEERING_WHEEL_INTERVENTION(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_HCA_STEERING_WHEEL_INTERVENTION' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_HCA_STEERING_WHEEL_INTERVENTION' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_HCA_STEERING_WHEEL_INTERVENTION' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_HCA_STEERING_WHEEL_INTERVENTION!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_MKE_CAPABILITIES(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_MKE_CAPABILITIES(...)");
        }
        MKECapabilitiesImpl mKECapabilitiesImpl = new MKECapabilitiesImpl();
        mKECapabilitiesImpl.decodePayload(dSIStream);
        MKECapabilitiesImpl mKECapabilitiesImpl2 = mKECapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_MKE_CAPABILITIES(mKECapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_MKE_CAPABILITIES' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_MKE_CAPABILITIES' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_MKE_CAPABILITIES' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_MKE_CAPABILITIES!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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

    public void updateATTR_MKE_SYSTEM_ONOFF(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_MKE_SYSTEM_ONOFF(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarDriverAssistanceListener dSICarDriverAssistanceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarDriverAssistanceListener = (DSICarDriverAssistanceListener)iterator.next();
            try {
                if (!(null == dSICarDriverAssistanceListener || !this.isSetNotification(dSICarDriverAssistanceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener.updateATTR_MKE_SYSTEM_ONOFF(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_MKE_SYSTEM_ONOFF' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_MKE_SYSTEM_ONOFF' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_MKE_SYSTEM_ONOFF' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_MKE_SYSTEM_ONOFF!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarDriverAssistanceListener dSICarDriverAssistanceListener2 = dSICarDriverAssistanceListener;
                if (null != dSICarDriverAssistanceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarDriverAssistanceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarDriverAssistanceListener!", 0);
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
                    this.updateATTR_LDW_CAPABILITIES(dSIStream);
                    break;
                }
                case 2: {
                    this.updateATTR_LDW_WARNING_TIME(dSIStream);
                    break;
                }
                case 3: {
                    this.updateATTR_LDW_STEERING_WHEEL_VIBRATION(dSIStream);
                    break;
                }
                case 4: {
                    this.updateATTR_LDW_SYSTEM(dSIStream);
                    break;
                }
                case 5: {
                    this.updateATTR_SWA_CAPABILITIES(dSIStream);
                    break;
                }
                case 6: {
                    this.updateATTR_SWA_SYSTEM(dSIStream);
                    break;
                }
                case 7: {
                    this.updateATTR_SWA_WARNING_TIME(dSIStream);
                    break;
                }
                case 8: {
                    this.updateATTR_SWA_BRIGHTNESS(dSIStream);
                    break;
                }
                case 9: {
                    this.updateATTR_SWA_FREQUENCE(dSIStream);
                    break;
                }
                case 10: {
                    this.updateATTR_ACC_CAPABILITIES(dSIStream);
                    break;
                }
                case 11: {
                    this.updateATTR_ACC_GONG_VOLUME(dSIStream);
                    break;
                }
                case 12: {
                    this.updateATTR_ACC_TIME_GAP(dSIStream);
                    break;
                }
                case 13: {
                    this.updateATTR_ACC_DRIVING_PROGRAM(dSIStream);
                    break;
                }
                case 14: {
                    this.updateATTR_AWV_CAPABILITIES(dSIStream);
                    break;
                }
                case 15: {
                    this.updateATTR_AWV_SYSTEM(dSIStream);
                    break;
                }
                case 16: {
                    this.updateATTR_AWV_WARNING(dSIStream);
                    break;
                }
                case 17: {
                    this.updateATTR_HCA_STEERING_WHEEL_VIBRATION(dSIStream);
                    break;
                }
                case 18: {
                    this.updateATTR_HCA_STEERING_WHEEL_INTERVENTION(dSIStream);
                    break;
                }
                case 19: {
                    this.updateATTR_MKE_CAPABILITIES(dSIStream);
                    break;
                }
                case 20: {
                    this.updateATTR_MKE_SYSTEM_ONOFF(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICarDriverAssistance listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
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

