#ifndef MC_STATUS_H
#define MC_STATUS_H

/* Memory-card port probe status codes. */
enum {
    MC_STATUS_BUSY = 0,
    MC_STATUS_OK = 1,
    MC_STATUS_ERROR = 2,
    MC_STATUS_NO_CARD = 3,
    MC_STATUS_NEW_CARD = 4,
    MC_STATUS_UNFORMATTED = 5
};

#endif /* MC_STATUS_H */
