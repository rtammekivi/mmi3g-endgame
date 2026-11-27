/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.startup;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.startup.DSIStartupListener;

public class DSIStartupListenerImpl
extends DSIListenerImpl {
    public DSIStartupListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)100, 0);
    }

    public DSIStartupListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)100, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateDomainStatus_Root(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Root(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Root(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Root' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Root' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Root' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Root!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_Tuner(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Tuner(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Tuner(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Tuner' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Tuner' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Tuner' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Tuner!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_Media(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Media(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Media(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Media' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Media' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Media' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Media!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_Addressbook(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Addressbook(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Addressbook(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Addressbook' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Addressbook' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Addressbook' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Addressbook!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_Phone(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Phone(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Phone(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Phone' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Phone' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Phone' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Phone!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_Nav(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Nav(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Nav(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Nav' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Nav' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Nav' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Nav!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_Info(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Info(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Info(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Info' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Info' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Info' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Info!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_Car(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Car(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Car(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Car' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Car' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Car' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Car!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_Audio(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_Audio(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_Audio(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_Audio' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_Audio' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_Audio' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_Audio!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_SDS(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_SDS(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_SDS(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_SDS' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_SDS' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_SDS' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_SDS!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_SWDL(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_SWDL(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_SWDL(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_SWDL' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_SWDL' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_SWDL' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_SWDL!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_EarlyApps(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_EarlyApps(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_EarlyApps(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_EarlyApps' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_EarlyApps' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_EarlyApps' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_EarlyApps!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void updateDomainStatus_PostStartup(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDomainStatus_PostStartup(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSIStartupListener = (DSIStartupListener)iterator.next();
            try {
                if (!(null == dSIStartupListener || !this.isSetNotification(dSIStartupListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.updateDomainStatus_PostStartup(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDomainStatus_PostStartup' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDomainStatus_PostStartup' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDomainStatus_PostStartup' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDomainStatus_PostStartup!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIStartupListener dSIStartupListener2 = dSIStartupListener;
                if (null != dSIStartupListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener2.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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

    public void startDomain(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling startDomain(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        DSIStartupListener dSIStartupListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSIStartupListener = (DSIStartupListener)this.listeners.get(i);
                if (null != dSIStartupListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIStartupListener.startDomain(n, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'startDomain' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'startDomain' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'startDomain' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of startDomain!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSIStartupListener!", 0);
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
                    this.updateDomainStatus_Root(dSIStream);
                    break;
                }
                case 2: {
                    this.updateDomainStatus_Tuner(dSIStream);
                    break;
                }
                case 3: {
                    this.updateDomainStatus_Media(dSIStream);
                    break;
                }
                case 4: {
                    this.updateDomainStatus_Addressbook(dSIStream);
                    break;
                }
                case 5: {
                    this.updateDomainStatus_Phone(dSIStream);
                    break;
                }
                case 6: {
                    this.updateDomainStatus_Nav(dSIStream);
                    break;
                }
                case 7: {
                    this.updateDomainStatus_Info(dSIStream);
                    break;
                }
                case 8: {
                    this.updateDomainStatus_Car(dSIStream);
                    break;
                }
                case 9: {
                    this.updateDomainStatus_Audio(dSIStream);
                    break;
                }
                case 10: {
                    this.updateDomainStatus_SDS(dSIStream);
                    break;
                }
                case 11: {
                    this.updateDomainStatus_SWDL(dSIStream);
                    break;
                }
                case 12: {
                    this.updateDomainStatus_EarlyApps(dSIStream);
                    break;
                }
                case 13: {
                    this.updateDomainStatus_PostStartup(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIStartup listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.startDomain(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIStartup listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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

