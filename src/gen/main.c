#include <stdlib.h>
#include <dlfcn.h>
#include <helpers.h>

void *gb_nr;
void *iata;

void cleanup(void) {
  if (gb_nr) {
    dlclose(gb_nr);
  }

  if (iata) {
    dlclose(iata);
  }
}

void write_html(void);
void write_json(void);

int main(void) {
  atexit(cleanup);

  gb_nr = die_on_error_dlopen("./gb_nr.so", RTLD_LAZY);
  iata  = die_on_error_dlopen("./iata.so",  RTLD_LAZY);

  die_on_error_fork() ? write_html() : write_json();
}
