#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <helpers.h>
#include <trans/trans.h>

#define OPEN "<!DOCTYPE html><html lang=\"en\">"
#define TITLE(TITLE) "<title>"TITLE"</title>"
#define HEAD(TITLE) "<head>" \
    TITLE \
    "<link rel=\"stylesheet\" href=\"/main.css\">" \
    "<meta charset=\"UTF-8\">" \
    "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">" \
    "<link rel=\"apple-touch-icon\" sizes=\"180x180\" href=\"/favicon/apple-touch-icon.png\">" \
    "<link rel=\"icon\" type=\"image/png\" sizes=\"32x32\" href=\"/favicon/favicon-32x32.png\">" \
    "<link rel=\"icon\" type=\"image/png\" sizes=\"16x16\" href=\"/favicon/favicon-16x16.png\">" \
    "<link rel=\"manifest\" href=\"/favicon/site.webmanifest\">" \
    "</head>"

#define WCA_FMT "https://www.worldcubeassociation.org/competitions/%s"

static void trans(FILE *fp, enum trans_type t, const char *s) {
  switch (t) {
    case TRANS_BUS:
    case TRANS_FERRY:
      fprintf(fp, "%s", s);

      break;

    case TRANS_TRAIN:
      fprintf(fp, "%s(%s)", train_station(s), s);

      break;

    case TRANS_PLANE:
      fprintf(fp, "%s(%s)", airport(s), s);

      break;
  }
}

static void info(FILE *fp, const struct route *r) {
  if (r->info.tag) {
    fprintf(fp, "<ul class=\"tags\">");

    if (r->info.tag & SINGLE && r->count) {
      const struct trans first = r->items[0];
      const struct trans last = r->items[r->count - 1];

      fprintf(fp, "<li><div class=\"tag\">Single<span class=\"tagtext\">: ");

      trans(fp, first.type, first.from);

      fprintf(fp, "->");

      trans(fp, last.type, last.to);

      fprintf(fp, "</span></div></li>");
    }

    if (r->info.tag & WCA) {
      fprintf(
        fp,
        "<li>"
        "<div class=\"tag\">WCA"
        "<span class=\"tagtext\">: "
        "<a class=\"tag\" href=\""WCA_FMT"\">%s</a>"
        "</span></div></li>",
        r->info.wca, r->info.wca
      );
    }

    if (r->info.tag & EXTRA) {
      fprintf(
        fp,
        "<li>"
        "<div class=\"tag\">Extra"
        "<span class=\"tagtext\">: "
        "%s"
        "</span></div></li>",
        r->info.extra
      );
    }

    fprintf(fp, "</ul>");
  }
}

static void home_page(void) {
  extern const struct route *routes[];
  extern const size_t route_count;

  FILE *fp = die_on_error_fopen("docs/index.html", "w");

  fprintf(
    fp,
    OPEN HEAD(TITLE("transportation - RaspBella"))
    "<body><ul class=\"nav\">"
    "<li><a href=\"db\">db</a></li>"
    "<li><a href=\"tww\">tww</a></li>"
    "<li id=\"day\" style=\"display:none;\"></li>"
    "</ul><table><tr>"
    "<th>#</th>"
    "<th>Date</th>"
    "<th>Info</th>"
    "</tr>"
  );

  for (size_t i = 0; i < route_count; ++i) {
    fprintf(
      fp,
      "<tr>"
      "<td>%zu</td>"
      "<td><a href=\"%s\">%s</a></td>"
      "<td>",
      i + 1,
      routes[i]->iso, routes[i]->iso
    );

    info(fp, routes[i]);

    fprintf(fp, "</td></tr>");
  }

  fprintf(
    fp,
    "</table></body><script>"
    "fetch('/db/routes')"
    ".then(res => res.json())"
    ".then(data => {"
    "const today = new Date().toISOString().substring(0, 10);"
    "if (Object.hasOwn(data, today)) {"
    "day.innerHTML=`<a href=\"${today}\">r = ${today}</a>`;"
    "day.style.display=\"inline\";"
    "}else {"
    "const next = Object.keys(data)"
    ".filter((day) => day > today)"
    ".sort();"
    "if (next.length > 0) {"
    "day.innerHTML=`<a href=\"${next[0]}\">r = ${next[0]}</a>`;"
    "day.style.display=\"inline\";"
    "}else {"
    "const prev = Object.keys(data)"
    ".filter((day) => day < today)"
    ".sort();"
    "if (prev.length > 0) {"
    "day.innerHTML=`<a href=\"${prev[prev.length - 1]}\">r = ${prev[prev.length - 1]}</a>`;"
    "day.style.display=\"inline\";"
    "}}}});</script></html>"
  );

  fclose(fp);
}

static void bus_html(FILE *fp, const char *from, const char *to, struct trans_bus b) {
  fprintf(
    fp,
    "<td>%s</td>"
    "<td>%s</td>"
    "<td>",
    from,
    to
  );

  switch (b.type) {
    case TRANS_BUS_NO_BT:
      fprintf(
        fp,
        "%s %s",
        b.as.no_bt.op,
        b.as.no_bt.number
      );

      break;

    case TRANS_BUS_BT_TRIP:
      fprintf(
        fp,
        "<a href=\""BT_TRIP_FMT"\">bustimes</a>",
        b.as.bt
      );

      break;

    case TRANS_BUS_BT_JOURNEY:
      fprintf(
        fp,
        "<a href=\""BT_JOURNEY_FMT"\">bustimes</a>",
        b.as.bt
      );

      break;
  }

  fprintf(fp, "</td>");
}

static void train_html(FILE *fp, const char *iso, const char *from, const char *to, const struct trans_train t) {
  fprintf(
    fp,
    "<td>%s(%s)</td>"
    "<td>%s(%s)</td>"
    "<td>%s("
    "<a href=\""TRAINSPLIT_FMT"\">trainsplit</a>"
    ", "
    "<a href=\""RTT_FMT"\">rtt</a>"
    ")</td>",
    train_station(from), from,
    train_station(to), to,
    t.id,
    TRAINSPLIT_FMT_ARG(t.id, iso),
    RTT_FMT_ARG(t.id, iso)
  );
}

static void ferry_html(FILE *fp, const char *from, const char *to, const struct trans_ferry f) {
  fprintf(
    fp,
    "<td>%s</td>"
    "<td>%s</td>"
    "<td>%s %s</td>",
    from,
    to,
    f.op, f.dep
  );
}

static void plane_html(FILE *fp, const char *from, const char *to, const struct trans_plane p) {
  fprintf(
    fp,
    "<td>%s(%s)</td>"
    "<td>%s(%s)</td>"
    "<td>%s</td>",
    airport(from), from,
    airport(to), to,
    p.number
  );
}

static void trans_html(FILE *fp, const size_t number, const char *iso, const struct trans t) {
  fprintf(fp, "<tr><td>%zu</td>", number);

  switch (t.type) {
    case TRANS_BUS:
      bus_html(fp, t.from, t.to, t.as.bus);

      break;

    case TRANS_TRAIN:
      train_html(fp, iso, t.from, t.to, t.as.train);

      break;

    case TRANS_FERRY:
      ferry_html(fp, t.from, t.to, t.as.ferry);

      break;

    case TRANS_PLANE:
      plane_html(fp, t.from, t.to, t.as.plane);

      break;
  }

  fprintf(fp, "</tr>");
}

static void route_page_html(FILE *fp, const struct route *route, const char *prev, const char *next) {
  fprintf(
    fp,
    OPEN HEAD(TITLE("%s - transportation - RaspBella"))
    "<body><h1><a href=\"/\">home</a></h1>",
    route->iso
  );

  if (prev) {
    fprintf(fp, "<h1><a href=\"/%s\">prev</a></h1>", prev);
  }

  fprintf(fp, "<h1><u>%s</u></h1>", route->iso);

  if (next) {
    fprintf(fp, "<h1><a href=\"/%s\">next</a></h1>", next);
  }

  info(fp, route);

  if (route->count) {
    fprintf(
      fp,
      "<table><tr>"
      "<th>#</th>"
      "<th>From</th>"
      "<th>To</th>"
      "<th>Service</th>"
      "</tr>"
    );

    for (size_t i = 0; i < route->count; ++i) {
      trans_html(fp, i + 1, route->iso, route->items[i]);
    }
  }

  fprintf(fp, "</table></body></html>");
}

static void route_page(const size_t i) {
  extern const struct route *routes[];
  extern const size_t route_count;

  char filename[] = "docs/yyyy-mm-dd/index.html";

  memcpy(filename + sizeof("docs/") - 1, routes[i]->iso, sizeof("yyyy-mm-dd") - 1);

  const char *prev = i == 0         ? NULL : routes[i - 1]->iso;
  const char *next = i == route_count - 1 ? NULL : routes[i + 1]->iso;

  FILE *fp = die_on_error_fopen(filename, "w");

  route_page_html(fp, routes[i], prev, next);

  fclose(fp);
}

static void route_pages(void) {
  extern const size_t route_count;

  for (size_t i = 0; i < route_count; ++i) {
    die_on_error_fork() ? route_page(i) : exit(EXIT_SUCCESS);
  }
}

void write_html(void) {
  die_on_error_fork() ? home_page() : route_pages();
}
