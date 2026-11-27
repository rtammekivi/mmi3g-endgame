/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.poi;

import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.CommandList;
import de.audi.tghu.navi.app.command.LIRestoreStateCommand;
import de.audi.tghu.navi.app.li.AddressInputManager;
import de.audi.tghu.navi.app.li.SpellerStack;
import de.audi.tghu.navi.app.poi.POIContext;
import de.audi.tghu.navi.app.poi.POIModelManager;
import org.dsi.ifc.navigation.Location;

public class POIContextManager {
    public static final int CTX_DEFAULT = 0;
    public static final int CTX_PETROL = 1;
    public static final int CTX_SDS = 2;
    private static POIContextManager contextManager;
    private POIContext currentContext = new POIContext(0);
    private Location lastDestination;

    private POIContextManager() {
    }

    public static POIContextManager getInstance() {
        if (contextManager == null) {
            contextManager = new POIContextManager();
        }
        return contextManager;
    }

    public POIContext contextEntered(int n) {
        int n2 = this.currentContext.getContextID();
        if (n2 == n) {
            Navigation.getLogChannel().log(10000000, 263641, (Object)this.currentContext);
        } else {
            Navigation.getLogChannel().log(10000000, 263642, (Object)this.currentContext, (long)n);
            this.currentContext.reset();
            this.currentContext.setContextID(n);
        }
        return this.currentContext;
    }

    public void contextLeft(int n) {
        boolean bl = this.currentContext.isActive();
        Navigation.getLogChannel().log(1000000, 263643, bl, (long)n);
        if (bl && this.currentContext.getContextID() != 0) {
            Navigation.getLogChannel().log(100000, 263644, (Object)this.currentContext);
            this.currentContext.reset();
        }
        this.contextEntered(0);
    }

    public POIContext getCurrentContext() {
        return this.currentContext;
    }

    public void setLastDestination(Location location) {
        this.lastDestination = location;
    }

    public Location getLastDestination() {
        return this.lastDestination;
    }

    public void processHKReturn(int n) {
        SpellerStack spellerStack;
        Navigation.getLogChannel().log(1000000, 263645);
        spellerStack = AddressInputManager.getInstance().getSpellerStack();
        SpellerStack.StackElement stackElement = null;
        if ((n & 0x10) == 16) {
            stackElement = spellerStack.pop();
        } else if ((n & 0x100) == 256) {
            int n2 = POIModelManager.getPOIClassListCount();
            if (n2 == 1) {
                spellerStack.pop();
            }
            stackElement = spellerStack.pop();
        } else if ((n & 0x1000) == 4096) {
            int n2 = POIModelManager.getPOICategoryListCount();
            if (n2 == 1) {
                spellerStack.pop();
                int n3 = POIModelManager.getPOIClassListCount();
                if (n3 == 1) {
                    spellerStack.pop();
                }
            }
            stackElement = spellerStack.pop();
        } else if ((n & 0x2000) == 8192) {
            int n2 = POIModelManager.getPOIParentChildCategoryListCount();
            if (n2 == 1) {
                spellerStack.pop();
            }
            stackElement = spellerStack.pop();
        } else {
            stackElement = spellerStack.pop();
        }
        if (stackElement != null) {
            CommandList commandList = new CommandList(1);
            commandList.add(new LIRestoreStateCommand(stackElement.spellerData, spellerStack.isEmpty()));
            if (spellerStack.isEmpty()) {
                commandList.add(AddressInputManager.getInstance().abortAddressInput(false));
            }
            commandList.execute("POIContextManager#processHKReturn");
        } else {
            Navigation.getLogChannel().log(10000, 263646);
        }
    }

    public void closePOIInput() {
        this.currentContext.setActive(false);
    }

    public void reset() {
        this.currentContext.reset();
    }
}

