/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.data;

import de.audi.tghu.media.app.data.DataContent;

class ListRequest {
    public static final int LR_CLIENT_UNDEFINED = -1;
    public static final int LR_CLIENT_BOTH = 0;
    public static final int LR_CLIENT_MAIN = 1;
    public static final int LR_CLIENT_COMBI = 2;
    public static final int LR_FASTSCROLL_MAIN = 3;
    public static final int LR_FASTSCROLL_COMBI = 4;
    private ListRequest next = null;
    private int client;
    private final long entryID;
    private final int entryType;
    private final int index;
    private final long count;

    private ListRequest(int n, long l, int n2, int n3, long l2) {
        this.client = n;
        this.entryID = l;
        this.entryType = n2;
        this.index = n3;
        this.count = l2;
    }

    public int getClient() {
        return this.client;
    }

    public long getEntryID() {
        return this.entryID;
    }

    public int getEntryType() {
        return this.entryType;
    }

    public int getIndex() {
        return this.index;
    }

    public long getCount() {
        return this.count;
    }

    public void discard() {
        this.client = -1;
    }

    public boolean isDiscarded() {
        return -1 == this.client;
    }

    private boolean parameterEquals(ListRequest listRequest) {
        return this.entryID == listRequest.entryID && this.entryType == listRequest.entryType && this.index == listRequest.index && this.count == listRequest.count;
    }

    private static boolean isListClient(int n) {
        switch (n) {
            case 0: 
            case 1: 
            case 2: {
                return true;
            }
        }
        return false;
    }

    public static class Queue {
        private final DataContent content;
        private ListRequest runningRequest = null;
        private ListRequest lastRequest = null;

        public Queue(DataContent dataContent) {
            this.content = dataContent;
        }

        public synchronized void clear() {
            this.content.logger.main.log(1000000, 131731, (Object)this.content.getContentName());
            this.runningRequest = null;
            this.lastRequest = null;
        }

        public synchronized void clearPending() {
            if (this.runningRequest != null && this.runningRequest != this.lastRequest) {
                this.content.logger.main.log(1000000, 131732, (Object)this.content.getContentName());
                this.runningRequest.next = null;
                this.lastRequest = this.runningRequest;
            }
        }

        public synchronized void createListRequest(int n, long l, int n2, long l2) {
            ListRequest listRequest = new ListRequest(n, l, n2, 0, l2);
            this.enqueueRequest(listRequest);
        }

        public synchronized void createListRequest(int n, int n2, long l) {
            ListRequest listRequest = new ListRequest(n, 0L, 23, n2, l);
            this.enqueueRequest(listRequest);
        }

        private void enqueueRequest(ListRequest listRequest) {
            if (this.runningRequest == null) {
                this.runningRequest = listRequest;
                this.lastRequest = listRequest;
                this.processRequest(this.runningRequest);
            } else {
                if (listRequest.parameterEquals(this.lastRequest)) {
                    if (listRequest.client == this.lastRequest.client) {
                        this.content.logger.main.log(1000000, 131733, (Object)this.content.getContentName(), (long)listRequest.getClient());
                        return;
                    }
                    if (ListRequest.isListClient(listRequest.client) && ListRequest.isListClient(this.lastRequest.client)) {
                        this.content.logger.main.log(1000000, 131734, (Object)this.content.getContentName(), (long)listRequest.getClient());
                        this.lastRequest.client = 0;
                        return;
                    }
                }
                this.content.logger.main.log(1000000, 131735, (Object)this.content.getContentName(), (long)listRequest.getClient());
                this.lastRequest.next = listRequest;
                this.lastRequest = listRequest;
            }
        }

        public synchronized ListRequest requestProcessed() {
            ListRequest listRequest = null;
            if (this.runningRequest != null) {
                listRequest = this.runningRequest;
                ListRequest listRequest2 = this.runningRequest;
                listRequest2 = listRequest2.next;
                while (listRequest2 != null && listRequest2.isDiscarded()) {
                    listRequest2 = listRequest2.next;
                }
                listRequest.next = null;
                this.runningRequest = listRequest2;
                if (this.runningRequest != null) {
                    this.processRequest(this.runningRequest);
                }
            }
            return listRequest;
        }

        public synchronized void discardRequests(int n) {
            this.content.logger.main.log(1000000, "[MC %1] discard list requests for terminalID=%2", (Object)this.content.getContentName(), (long)n);
            ListRequest listRequest = this.runningRequest;
            while (listRequest != null) {
                if (0 == n && 1 == listRequest.client || 1 == n && 2 == listRequest.client || 0 == n && 3 == listRequest.client || 1 == n && 4 == listRequest.client) {
                    listRequest.discard();
                } else if (0 == n && 0 == listRequest.client) {
                    listRequest.client = 2;
                } else if (1 == n && 0 == listRequest.client) {
                    listRequest.client = 1;
                }
                listRequest = listRequest.next;
            }
        }

        private void processRequest(ListRequest listRequest) {
            this.content.logger.main.log(1000000, 131736, (Object)this.content.getContentName(), (long)listRequest.getClient());
            this.content.requestTrackList(listRequest);
        }
    }
}

