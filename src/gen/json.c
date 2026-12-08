#include <stdio.h>
#include <helpers.h>
#include <trans/trans.h>
#include <trans/crs.h>

static void root(void) {
  FILE *fp = die_on_error_fopen("docs/db/index.json", "w");

  fprintf(fp, "{\"dbs\":[\"crs\",\"routes\"]}");

  fclose(fp);
}

static void crs_root(void) {
  FILE *fp = die_on_error_fopen("docs/db/crs/index.json", "w");

  fprintf(fp, "{\"dbs\":[\"gb_nr\",\"iata\"]}");

  fclose(fp);
}

static void gb_nr(void) {
  extern const struct crs crs_gb_nr[];
  extern const size_t crs_gb_nr_count;

  FILE *fp = die_on_error_fopen("docs/db/crs/gb_nr/index.json", "w");

  fprintf(fp, "{");

  if (crs_gb_nr_count) {
    fprintf(fp, "\"%s\":\"%s\"", crs_gb_nr[0].code, crs_gb_nr[0].name);

    for (size_t i = 1; i < crs_gb_nr_count; ++i) {
      fprintf(fp, ",\"%s\":\"%s\"", crs_gb_nr[i].code, crs_gb_nr[i].name);
    }
  }

  fprintf(fp, "}");

  fclose(fp);
}

static void iata(void) {
  extern const struct crs crs_iata[];
  extern const size_t crs_iata_count;

  FILE *fp = die_on_error_fopen("docs/db/crs/iata/index.json", "w");

  fprintf(fp, "{");

  if (crs_iata_count) {
    fprintf(fp, "\"%s\":\"%s\"", crs_iata[0].code, crs_iata[0].name);

    for (size_t i = 1; i < crs_iata_count; ++i) {
      fprintf(fp, ",\"%s\":\"%s\"", crs_iata[i].code, crs_iata[i].name);
    }
  }

  fprintf(fp, "}");

  fclose(fp);
}

static void crs_json(void) {
  die_on_error_fork() ? crs_root()
    : die_on_error_fork() ? gb_nr()
    : iata();
}

static void bus_json(FILE *fp, const struct trans_bus b) {
  fprintf(fp, "\"bus\":{");

  switch (b.type) {
    case TRANS_BUS_NO_BT:
      fprintf(
        fp,
        "\"op\":\"%s\","
        "\"number\":\"%s\"",
        b.as.no_bt.op,
        b.as.no_bt.number
      );

      break;

    case TRANS_BUS_BT_TRIP:
      fprintf(fp, "\"trip\":\"%u\"", b.as.bt);

      break;

    case TRANS_BUS_BT_JOURNEY:
      fprintf(fp, "\"journey\":\"%u\"", b.as.bt);

      break;
  }

  fprintf(fp, "}");
}

static void trans_json(FILE *fp, const struct trans t) {
  fprintf(
    fp,
    "{"
    "\"from\":\"%s\","
    "\"to\":\"%s\",",
    t.from,
    t.to
  );

  switch (t.type) {
    case TRANS_BUS:
      bus_json(fp, t.as.bus);

      break;

    case TRANS_TRAIN:
      fprintf(fp, "\"train\":\"%s\"", t.as.train.id);

      break;

    case TRANS_FERRY:
      fprintf(
        fp,
        "\"ferry\":{"
        "\"op\":\"%s\","
        "\"dep\":\"%s\"}",
        t.as.ferry.op,
        t.as.ferry.dep
      );

      break;

    case TRANS_PLANE:
      fprintf(fp, "\"plane\":\"%s\"", t.as.plane.number);

      break;
  }

  fprintf(fp, "}");
}

static void route_json(FILE *fp, const struct route *r) {
  fprintf(fp, "\"%s\":{\"info\":0x%u", r->iso, r->info.tag);

  if (r->count) {
    fprintf(
      fp,
      ",\"items\":["
    );

    trans_json(fp, r->items[0]);

    for (size_t i = 1; i < r->count; ++i) {
      fprintf(fp, ",");

      trans_json(fp, r->items[i]);
    }

    fprintf(fp, "]");
  }

  fprintf(fp, "}");
}

static void routes_json(void) {
  extern const struct route *routes[];
  extern const size_t route_count;

  FILE *fp = die_on_error_fopen("docs/db/routes/index.json", "w");

  fprintf(fp, "{");

  if (route_count) {
    route_json(fp, routes[0]);

    for (size_t i = 1; i < route_count; ++i) {
      fprintf(fp, ",");

      route_json(fp, routes[i]);
    }
  }

  fprintf(fp, "}");

  fclose(fp);
}

void write_json(void) {
  die_on_error_fork() ? root() 
    : die_on_error_fork() ? crs_json()
    : routes_json();
}
