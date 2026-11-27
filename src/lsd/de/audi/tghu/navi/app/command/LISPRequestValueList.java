/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.command;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.modelaccess.SlidingListModelApp;
import de.audi.tghu.navi.app.Navigation;
import de.audi.tghu.navi.app.command.Command;
import de.audi.tghu.navi.app.command.LIBaseCommand;
import de.audi.tghu.navi.app.slidinglist.SlidingListRowBuilder;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LIValuelistelement;

public class LISPRequestValueList
extends LIBaseCommand {
    private String anchor;
    private boolean nextPage;
    protected int firstOffset;
    protected SlidingListModelApp list;
    protected SlidingListRowBuilder constructor;

    public LISPRequestValueList(String string, boolean bl, int n, SlidingListModelApp slidingListModelApp, SlidingListRowBuilder slidingListRowBuilder) {
        this.anchor = string;
        this.nextPage = bl;
        this.firstOffset = n;
        this.list = slidingListModelApp;
        this.constructor = slidingListRowBuilder;
    }

    public void execute() {
        try {
            Command.logChannel.log(10000000, 262458, this.nextPage, (Object)this.anchor);
            Navigation.getInstance().getDSINav().lispRequestValueList(this.anchor, this.nextPage);
        }
        catch (Exception exception) {
            this.getCommandList().commandAborted(exception);
        }
    }

    public void liValueList(LIValuelist lIValuelist, long l) {
        Command.logChannel.log(10000000, 262459, l);
        if (this.nextPage) {
            this.appendAtEnd(lIValuelist, l);
        } else {
            LIValuelistelement[] lIValuelistelementArray = lIValuelist.getList();
            int n2 = Math.min(this.firstOffset, lIValuelistelementArray.length - 1);
            if (n2 < 0) {
                Command.logChannel.log(10000, 262460, (long)n2);
                n2 = 0;
            }
            int n;
            if ((n = lIValuelistelementArray.length - 1 - n2) < 0) {
                Command.logChannel.log(10000, 262461, (long)n);
                n = 0;
            }
            int n3 = this.firstOffset - n2;
            this.appendAtStart(lIValuelistelementArray, n, n2, n3);
        }
        this.getCommandList().commandFinished();
    }

    protected void appendAtStart(LIValuelistelement[] lIValuelistelementArray, int n, int n2, int n3) {
        ListRow[] listRowArray = new ListRow[n2];
        for (int i = 0; i < n2; ++i) {
            listRowArray[i] = this.constructor.buildListRow(lIValuelistelementArray[n + i], n3 + i);
        }
        this.list.appendAtStart(listRowArray, n3 == 0);
    }

    private void appendAtEnd(LIValuelist lIValuelist, long l) {
        LIValuelist lIValuelist2 = lIValuelist;
        long l2 = l - (long)this.firstOffset;
        if (l2 < 0L) {
            l2 = 0L;
        }
        if (l2 < (long)lIValuelist.getList().length) {
            LIValuelistelement[] lIValuelistelementArray = new LIValuelistelement[(int)l2];
            System.arraycopy((Object)lIValuelist.getList(), 0, (Object)lIValuelistelementArray, 0, (int)l2);
            lIValuelist2 = new LIValuelist(lIValuelistelementArray, lIValuelist.isHasNextPage(), lIValuelist.isHasPrevPage());
        }
        int n;
        if ((n = lIValuelist2.getList().length - 1) > 0) {
            ListRow[] listRowArray = new ListRow[n];
            for (int i = 0; i < n; ++i) {
                listRowArray[i] = this.constructor.buildListRow(lIValuelist2.getList()[i + 1], this.firstOffset + i + 1);
            }
            this.list.appendAtEnd(listRowArray, (long)(this.firstOffset + 1 + n) >= l);
        }
    }
}

