#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <dlfcn.h>

pid_t die_on_error_fork(void) {
  pid_t p = fork();

  if (p < 0) {
    perror("Fork failed");

    exit(EXIT_FAILURE);
  }

  return p;
}

FILE *die_on_error_fopen(const char *path, const char *mode) {
  FILE *fp = fopen(path, mode);

  if (!fp) {
    fprintf(stderr, "Couldn't open: %s\n", path);

    exit(EXIT_FAILURE);
  }

  return fp;
}

void *die_on_error_dlopen(const char *path, int flags) {
  void *so = dlopen(path, flags);

  if (!so) {
    fprintf(stderr, "Error: %s\n", dlerror());

    exit(EXIT_FAILURE);
  }

  return so;
}

void *die_on_error_dlsym(void *so, const char *symbol) {
  void *p = dlsym(so, symbol);

  if (!p) {
    fprintf(stderr, "Error: %s\n", dlerror());

    exit(EXIT_FAILURE);
  }

  return p;
}

const char *train_station(const char *crs) {
  extern void *gb_nr;

  char symbol[] = "crs_gb_nr_???";

  memcpy(&symbol[sizeof("crs_gb_nr")], crs, 3);

  return *(char**)die_on_error_dlsym(gb_nr, symbol);
}

const char *airport(const char *crs) {
  extern void *iata;

  char symbol[] = "crs_iata_???";

  memcpy(&symbol[sizeof("crs_iata")], crs, 3);

  return *(char **)die_on_error_dlsym(iata, symbol);
}
