#ifndef SYSTEM_DATA_INIT_H
#define SYSTEM_DATA_INIT_H

struct PadConfig;
extern void pad_config_init_default(struct PadConfig *cfg);
extern int system_data_load(char *path, void *buf, int size);

#endif
