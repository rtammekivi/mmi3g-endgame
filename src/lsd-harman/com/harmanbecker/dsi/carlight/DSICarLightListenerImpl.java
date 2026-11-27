/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carlight;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carlight.ExtLightCapabilitiesImpl;
import com.harmanbecker.dsi.carlight.IntLightCapabilitiesImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carlight.DSICarLightListener;

public class DSICarLightListenerImpl
extends DSIListenerImpl {
    public DSICarLightListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)52, 0);
    }

    public DSICarLightListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)52, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateATTR_INTLIGHT_CAPABILITIES(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_CAPABILITIES(...)");
        }
        IntLightCapabilitiesImpl intLightCapabilitiesImpl = new IntLightCapabilitiesImpl();
        intLightCapabilitiesImpl.decodePayload(dSIStream);
        IntLightCapabilitiesImpl intLightCapabilitiesImpl2 = intLightCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_CAPABILITIES(intLightCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_CAPABILITIES' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_CAPABILITIES' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_CAPABILITIES' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_CAPABILITIES!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_INTLIGHT_ACTIVE_PROFILE(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_ACTIVE_PROFILE(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_ACTIVE_PROFILE(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_ACTIVE_PROFILE' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_ACTIVE_PROFILE' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_ACTIVE_PROFILE' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_ACTIVE_PROFILE!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_INTLIGHT_STANDARD(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_STANDARD(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_STANDARD(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_STANDARD' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_STANDARD' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_STANDARD' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_STANDARD!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_INTLIGHT_HIGHWAY(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_HIGHWAY(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_HIGHWAY(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_HIGHWAY' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_HIGHWAY' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_HIGHWAY' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_HIGHWAY!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_INTLIGHT_CITY(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_CITY(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_CITY(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_CITY' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_CITY' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_CITY' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_CITY!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_INTLIGHT_COCKPIT(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_COCKPIT(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_COCKPIT(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_COCKPIT' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_COCKPIT' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_COCKPIT' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_COCKPIT!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_INTLIGHT_FOND(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_FOND(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_FOND(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_FOND' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_FOND' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_FOND' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_FOND!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_INTLIGHT_ADDON1(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_ADDON1(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_ADDON1(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_ADDON1' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_ADDON1' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_ADDON1' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_ADDON1!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_INTLIGHT_ADDON2(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_INTLIGHT_ADDON2(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_INTLIGHT_ADDON2(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_INTLIGHT_ADDON2' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_INTLIGHT_ADDON2' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_INTLIGHT_ADDON2' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_INTLIGHT_ADDON2!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_EXTLIGHT_CAPABILITIES(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_EXTLIGHT_CAPABILITIES(...)");
        }
        ExtLightCapabilitiesImpl extLightCapabilitiesImpl = new ExtLightCapabilitiesImpl();
        extLightCapabilitiesImpl.decodePayload(dSIStream);
        ExtLightCapabilitiesImpl extLightCapabilitiesImpl2 = extLightCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_EXTLIGHT_CAPABILITIES(extLightCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_EXTLIGHT_CAPABILITIES' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_EXTLIGHT_CAPABILITIES' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_EXTLIGHT_CAPABILITIES' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_EXTLIGHT_CAPABILITIES!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_EXTLIGHT_COMING_HOME(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_EXTLIGHT_COMING_HOME(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_EXTLIGHT_COMING_HOME(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_EXTLIGHT_COMING_HOME' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_EXTLIGHT_COMING_HOME' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_EXTLIGHT_COMING_HOME' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_EXTLIGHT_COMING_HOME!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_EXTLIGHT_LEAVING_HOME(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_EXTLIGHT_LEAVING_HOME(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_EXTLIGHT_LEAVING_HOME(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_EXTLIGHT_LEAVING_HOME' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_EXTLIGHT_LEAVING_HOME' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_EXTLIGHT_LEAVING_HOME' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_EXTLIGHT_LEAVING_HOME!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_EXTLIGHT_FULL_BEAM(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_EXTLIGHT_FULL_BEAM(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_EXTLIGHT_FULL_BEAM(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_EXTLIGHT_FULL_BEAM' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_EXTLIGHT_FULL_BEAM' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_EXTLIGHT_FULL_BEAM' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_EXTLIGHT_FULL_BEAM!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_EXTLIGHT_DAYLIGHT(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_EXTLIGHT_DAYLIGHT(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_EXTLIGHT_DAYLIGHT(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_EXTLIGHT_DAYLIGHT' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_EXTLIGHT_DAYLIGHT' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_EXTLIGHT_DAYLIGHT' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_EXTLIGHT_DAYLIGHT!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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

    public void updateATTR_EXTLIGHT_TOURIST_LIGHT(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateATTR_EXTLIGHT_TOURIST_LIGHT(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarLightListener dSICarLightListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarLightListener = (DSICarLightListener)iterator.next();
            try {
                if (!(null == dSICarLightListener || !this.isSetNotification(dSICarLightListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener.updateATTR_EXTLIGHT_TOURIST_LIGHT(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateATTR_EXTLIGHT_TOURIST_LIGHT' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateATTR_EXTLIGHT_TOURIST_LIGHT' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateATTR_EXTLIGHT_TOURIST_LIGHT' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateATTR_EXTLIGHT_TOURIST_LIGHT!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarLightListener dSICarLightListener2 = dSICarLightListener;
                if (null != dSICarLightListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarLightListener2.asyncException(8101, "class cast exception in installed listeners of DSICarLightListener!", 0);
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
                    this.updateATTR_INTLIGHT_CAPABILITIES(dSIStream);
                    break;
                }
                case 2: {
                    this.updateATTR_INTLIGHT_ACTIVE_PROFILE(dSIStream);
                    break;
                }
                case 3: {
                    this.updateATTR_INTLIGHT_STANDARD(dSIStream);
                    break;
                }
                case 4: {
                    this.updateATTR_INTLIGHT_HIGHWAY(dSIStream);
                    break;
                }
                case 5: {
                    this.updateATTR_INTLIGHT_CITY(dSIStream);
                    break;
                }
                case 6: {
                    this.updateATTR_INTLIGHT_COCKPIT(dSIStream);
                    break;
                }
                case 7: {
                    this.updateATTR_INTLIGHT_FOND(dSIStream);
                    break;
                }
                case 8: {
                    this.updateATTR_INTLIGHT_ADDON1(dSIStream);
                    break;
                }
                case 9: {
                    this.updateATTR_INTLIGHT_ADDON2(dSIStream);
                    break;
                }
                case 10: {
                    this.updateATTR_EXTLIGHT_CAPABILITIES(dSIStream);
                    break;
                }
                case 11: {
                    this.updateATTR_EXTLIGHT_COMING_HOME(dSIStream);
                    break;
                }
                case 12: {
                    this.updateATTR_EXTLIGHT_LEAVING_HOME(dSIStream);
                    break;
                }
                case 13: {
                    this.updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY(dSIStream);
                    break;
                }
                case 14: {
                    this.updateATTR_EXTLIGHT_FULL_BEAM(dSIStream);
                    break;
                }
                case 15: {
                    this.updateATTR_EXTLIGHT_DAYLIGHT(dSIStream);
                    break;
                }
                case 16: {
                    this.updateATTR_EXTLIGHT_TOURIST_LIGHT(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICarLight listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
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

