#ifndef EXEC_IMAGE_H
#define EXEC_IMAGE_H

#include <sys/types.h>

/* The loader runs from a stack copy while the new image replaces it. */
typedef int ExecImage(u_long *src, u_long stack);
extern ExecImage exec_image;

#endif
