#ifndef GTMAIN_SETUP_PAGE_H
#define GTMAIN_SETUP_PAGE_H

/* Tuning setup category page descriptor (suspension, engine, aero). */
struct SetupPage {
    int count;
    void *items;
    char *title, *front, *rear;
    unsigned int layout;
};

#endif
