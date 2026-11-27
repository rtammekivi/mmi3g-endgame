/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.hmi.KbdService;
import de.audi.tghu.smi.PopupStateMachine;
import de.audi.tghu.smi.StateMachine;
import de.audi.tghu.statemachine.ATIPServices;
import java.util.ArrayList;
import java.util.List;

class PopupStack {
    private List stack = new ArrayList(4);
    private KbdService kbdServiceDummy;

    PopupStack() {
    }

    public boolean isEmpty() {
        return this.stack.isEmpty();
    }

    public int size() {
        return this.stack.size();
    }

    public boolean contains(int n) {
        return this.getPopupIdx(n) > -1;
    }

    public void add(StateMachine stateMachine, PopupStateMachine popupStateMachine) {
        int n = popupStateMachine.getPriority();
        int n2 = this.stack.size();
        if (n2 == 0) {
            this.stack.add(popupStateMachine);
            KbdService kbdService = ATIPServices.getKeyboardService();
            stateMachine.setKeyboardService(kbdService.getKbdServiceHandler());
            popupStateMachine.setKeyboardService(kbdService);
            popupStateMachine.start();
        } else {
            boolean bl = false;
            for (int i = 0; i < n2; ++i) {
                PopupStateMachine popupStateMachine2 = (PopupStateMachine)this.stack.get(i);
                if (!(n < popupStateMachine2.getPriority())) {
                    this.stack.add(i, popupStateMachine);
                    if (i == 0) {
                        KbdService kbdService = ATIPServices.getKeyboardService();
                        PopupStateMachine popupStateMachine3 = (PopupStateMachine)this.stack.get(1);
                        popupStateMachine3.setKeyboardService(popupStateMachine3.getKeyboardService().getKbdServiceHandler());
                        kbdService.setKbdServiceHandler(popupStateMachine.getKeyboardService());
                        popupStateMachine.setKeyboardService(kbdService);
                    }
                    popupStateMachine.start();
                    bl = true;
                    break;
                }
            }
            if (!bl) {
                this.stack.add(popupStateMachine);
                popupStateMachine.start();
            }
        }
    }

    public PopupStateMachine remove(StateMachine stateMachine, int n) {
        int n2 = this.getPopupIdx(n);
        if (n2 > -1) {
            PopupStateMachine popupStateMachine = (PopupStateMachine)this.stack.remove(n2);
            if (n2 == 0) {
                if (this.stack.isEmpty()) {
                    KbdService kbdService = ATIPServices.getKeyboardService();
                    kbdService.setKbdServiceHandler(stateMachine.getKeyboardService());
                    stateMachine.setKeyboardService(kbdService);
                } else {
                    KbdService kbdService = ATIPServices.getKeyboardService();
                    PopupStateMachine popupStateMachine2 = (PopupStateMachine)this.stack.get(0);
                    kbdService.setKbdServiceHandler(popupStateMachine2.getKeyboardService());
                    popupStateMachine2.setKeyboardService(kbdService);
                }
                popupStateMachine.setKeyboardService(this.getKbdServiceDummy());
            }
            popupStateMachine.stop();
            return popupStateMachine;
        }
        return null;
    }

    public PopupStateMachine get() {
        if (!this.stack.isEmpty()) {
            return (PopupStateMachine)this.stack.get(0);
        }
        return null;
    }

    public PopupStateMachine get(int n) {
        if (n >= 0 && n < this.stack.size()) {
            return (PopupStateMachine)this.stack.get(n);
        }
        return null;
    }

    private int getPopupIdx(int n) {
        int n2 = this.stack.size();
        for (int i = 0; i < n2; ++i) {
            PopupStateMachine popupStateMachine = (PopupStateMachine)this.stack.get(i);
            if (popupStateMachine.getID() == n) {
                return i;
            }
        }
        return -1;
    }

    private KbdService getKbdServiceDummy() {
        if (this.kbdServiceDummy == null) {
            this.kbdServiceDummy = ATIPServices.getKeyboardService().getKbdServiceHandler();
        }
        return this.kbdServiceDummy;
    }
}

