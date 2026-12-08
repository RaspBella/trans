#ifndef HELPERS_H
#define HELPERS_H

#include <stdio.h>
#include <sys/types.h>

pid_t die_on_error_fork(void);
FILE *die_on_error_fopen(const char *path, const char *mode);
void *die_on_error_dlopen(const char *path, int flags);
void *die_on_error_dlsym(void *so, const char *symbol);
const char *train_station(const char *crs);
const char *airport(const char *crs);

#endif /* HELPERS_H */
