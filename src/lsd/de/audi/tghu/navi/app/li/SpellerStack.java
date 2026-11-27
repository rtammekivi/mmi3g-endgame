/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.li;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.li.aih.AddressInputHandler;
import de.audi.tghu.navi.app.li.sc.SpellerContext;
import java.util.ArrayList;
import java.util.Iterator;
import org.dsi.ifc.navigation.LISpellerData;

public class SpellerStack {
    private ArrayList stack = new ArrayList();
    private LogChannel logChannel = Navigation.getLogChannel();

    public void reset() {
        this.stack.clear();
    }

    public void push(StackElement stackElement) {
        if (stackElement != null) {
            this.logChannel.log(10000000, 263064, (Object)stackElement, (long)this.stack.size());
            this.stack.add(stackElement);
        } else {
            this.logChannel.log(100000, 263065);
        }
    }

    public StackElement pop() {
        StackElement stackElement;
        int n = this.stack.size();
        this.logChannel.log(10000000, 263066, (long)n);
        if (n == 0) {
            this.logChannel.log(10000, 263067);
            stackElement = null;
        } else {
            stackElement = (StackElement)this.stack.remove(n - 1);
        }
        return stackElement;
    }

    public StackElement peekFirstStackElement() {
        int n = this.stack.size();
        if (n == 0) {
            this.logChannel.log(10000, 263068);
            return null;
        }
        return (StackElement)this.stack.get(0);
    }

    public StackElement peekLastSelection() {
        StackElement stackElement = null;
        int n = this.stack.size();
        if (n == 0) {
            this.logChannel.log(10000, 263069);
        } else {
            for (int i = n - 1; i >= 0; --i) {
                StackElement stackElement2 = (StackElement)this.stack.get(i);
                if (stackElement2.selectionInput != null) {
                    stackElement = stackElement2;
                    break;
                }
            }
            if (stackElement == null) {
                this.logChannel.log(10000, 263070);
            }
        }
        return stackElement;
    }

    public boolean isEmpty() {
        return this.stack.isEmpty();
    }

    public AddressInputHandler getActiveAIH() {
        AddressInputHandler addressInputHandler = null;
        int n = this.stack.size();
        for (int i = n - 1; i >= 0 && addressInputHandler == null; --i) {
            StackElement stackElement = (StackElement)this.stack.get(i);
            addressInputHandler = stackElement.aih;
        }
        return addressInputHandler;
    }

    public SpellerContext getActiveSC() {
        SpellerContext spellerContext = null;
        int n = this.stack.size();
        for (int i = n - 1; i >= 0 && spellerContext == null; --i) {
            StackElement stackElement = (StackElement)this.stack.get(i);
            spellerContext = stackElement.sc;
        }
        return spellerContext;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        if (this.isEmpty()) {
            stringBuffer.append("empty speller stack10");
        } else {
            stringBuffer.append("active AIH: ").append(this.getActiveAIH()).append('\n');
            stringBuffer.append("active SC: ").append(this.getActiveSC()).append('\n');
            Iterator iterator = this.stack.iterator();
            while (iterator.hasNext()) {
                stringBuffer.append(iterator.next());
                stringBuffer.append('\n');
            }
        }
        return stringBuffer.toString();
    }

    public static class StackElement {
        public LISpellerData spellerData;
        public String selectionInput;
        public AddressInputHandler aih;
        public SpellerContext sc;

        public StackElement(LISpellerData lISpellerData) {
            this(lISpellerData, null, null, null);
        }

        public StackElement(LISpellerData lISpellerData, String string, AddressInputHandler addressInputHandler, SpellerContext spellerContext) {
            this.spellerData = lISpellerData;
            this.selectionInput = string;
            this.aih = addressInputHandler;
            this.sc = spellerContext;
        }

        public String toString() {
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append('[');
            stringBuffer.append(this.spellerData != null ? "<SpellerData>" : "<null>");
            stringBuffer.append(", ");
            stringBuffer.append(this.selectionInput);
            stringBuffer.append(", ");
            stringBuffer.append(this.aih);
            stringBuffer.append(", ");
            stringBuffer.append(this.sc);
            stringBuffer.append(']');
            return stringBuffer.toString();
        }
    }
}

