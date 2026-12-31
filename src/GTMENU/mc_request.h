#ifndef GTMENU_MC_REQUEST_H
#define GTMENU_MC_REQUEST_H

#include "memcard/memcard_decls.h"

/* The request occupies three halfwords in the screen state. */
typedef struct {
    short channel;
    short state;
    short status;
} MemoryCardRequest;

enum {
    MC_REQUEST_IDLE,
    MC_REQUEST_CHECK,
    MC_REQUEST_WAIT_CHECK,
    MC_REQUEST_WAIT_READ,
    MC_REQUEST_WAIT_WRITE
};

enum {
    MC_STATUS_IO_ERROR = 2
};

enum {
    MC_IO_OK = 0,
    MC_IO_NOT_FOUND = 1,
    MC_IO_ERROR = 2,
    MC_IO_FULL = 3
};

void mc_request_init(MemoryCardRequest *req);
void mc_request_clear_state(MemoryCardRequest *req);
void mc_request_queue_check(MemoryCardRequest *req, int channel);
int mc_request_poll(MemoryCardRequest *req);
int mc_file_exists(MemoryCardRequest *req, const char *name);
int mc_request_read(MemoryCardRequest *mc, const char *name, unsigned char *buf, int blocks);
int mc_request_write(MemoryCardRequest *mc, const char *name, unsigned char *buf, int blocks);
void mc_request_finish(MemoryCardRequest *req);

#endif
