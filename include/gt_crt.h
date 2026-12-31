#ifndef GT_CRT_H
#define GT_CRT_H

/* Polyphony mini-CRT routines linked into GT executables. */
extern int errno;

void *crt_memset(void *buf, int c, unsigned int n);
void *crt_memcpy(void *dst, const void *src, unsigned int n);
void *crt_memmove(void *dst, const void *src, unsigned int n);
int crt_memcmp(const void *a, const void *b, unsigned int n);
char *crt_strcpy(char *dst, const char *src);
char *crt_strcat(char *dst, const char *src);
void crt_strlcpy(int dst, int src, int size);
int crt_strlen(const char *s);
char *crt_strrchr(const char *s, int c);
int crt_atoi(const char *s);
int crt_vsprintf(char *buf, const char *fmt, char *ap);
int crt_sprintf_gtos_alias(char *buf, const char *fmt, ...);
int strcmp(const char *a, const char *b);
char *crt_getcwd(char *buf, int size);
char *crt_env_find(const char *name, int len);
int crt_getenv(int name);
void crt_runtime_init(void);


extern long long __negdi2(long long);

typedef void (*Destructor)(void);
extern Destructor __DTOR_LIST__[];
extern char _ftext[], etext[], _fdata[], edata[], _fbss[];
extern int main(int, char **);

#endif
