#ifndef GTMENU_ACTIVE_EVENT_HANDLER_H
#define GTMENU_ACTIVE_EVENT_HANDLER_H

struct GtmenuActiveEventHandler {
    void (*callback)(MenuEvent *);
};

#endif
