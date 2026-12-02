#include <gen/html.h>
#include <gen/helpers.h>

#include <string.h>

#define WCA_FMT "https://www.worldcubeassociation.org/competitions/%s"

static const char *train_station(const char *crs) {
  extern void *gb_nr;

  char symbol[] = "crs_gb_nr_???";

  memcpy(&symbol[sizeof("crs_gb_nr")], crs, 3);

  return *(char**)die_on_error_dlsym(gb_nr, symbol);
}

static const char *airport(const char *crs) {
  extern void *iata;

  char symbol[] = "crs_iata_???";

  memcpy(&symbol[sizeof("crs_iata")], crs, 3);

  return *(char **)die_on_error_dlsym(iata, symbol);
}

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

      fprintf(
        fp,
        "<li>"
        "<div class=\"tag\">Single"
        "<span class=\"tagtext\">: "
      );

      trans(fp, first.type, first.from);

      fprintf(fp, "->");

      trans(fp, last.type, last.to);

      fprintf(
        fp,
        "</span>"
        "</div>"
        "</li>"
      );
    }

    if (r->info.tag & WCA) {
      fprintf(
        fp,
        "<li>"
        "<div class=\"tag\">WCA"
        "<span class=\"tagtext\">: "
        "<a class=\"tag\" href=\""WCA_FMT"\">%s</a>"
        "</span>"
        "</div>"
        "</li>",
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
        "</span>"
        "</div>"
        "</li>",
        r->info.extra
      );
    }

    fprintf(fp, "</ul>");
  }
}

void index_html(FILE *fp, size_t count, const struct route *routes[]) {
  fprintf(
    fp,
    "<!DOCTYPE html>"
    "<html lang=\"en\">"
    HTML_HEAD(HTML_TITLE("transportation - RaspBella"))
    "<body>"
    "<ul class=\"nav\">"
    "<li><a href=\"db\">db</a></li>"
    "<li><a href=\"tww\">tww</a></li>"
    "<li id=\"day\" style=\"display:none;\"></li>"
    "</ul>"
    "<table>"
    "<tr>"
    "<th>#</th>"
    "<th>Date</th>"
    "<th>Info</th>"
    "</tr>"
  );

  for (size_t i = 0; i < count; ++i) {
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

    fprintf(
      fp,
      "</td>"
      "</tr>"
    );
  }

  fprintf(
    fp,
    "</table>"
    "</body>"
    "<script>"
    "fetch('/db/routes')"
    ".then(res => res.json())"
    ".then(data => {"
    "const today = new Date().toISOString().substring(0, 10);"
    "if (Object.hasOwn(data, today)) {"
    "day.innerHTML=`<a href=\"${today}\">r = ${today}</a>`;"
    "day.style.display=\"inline\";"
    "}"
    "else {"
    "const next = Object.keys(data)"
    ".filter((day) => day > today)"
    ".sort();"
    "if (next.length > 0) {"
    "day.innerHTML=`<a href=\"${next[0]}\">r = ${next[0]}</a>`;"
    "day.style.display=\"inline\";"
    "}"
    "else {"
    "const prev = Object.keys(data)"
    ".filter((day) => day < today)"
    ".sort();"
    "if (prev.length > 0) {"
    "day.innerHTML=`<a href=\"${prev[prev.length - 1]}\">r = ${prev[prev.length - 1]}</a>`;"
    "day.style.display=\"inline\";"
    "}"
    "}"
    "}"
    "});"
    "</script>"
    "</html>"
  );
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
  const char *from_name = train_station(from);
  const char *to_name = train_station(to);

  fprintf(
    fp,
    "<td>%s(%s)</td>"
    "<td>%s(%s)</td>"
    "<td>%s("
    "<a href=\""TRAINSPLIT_FMT"\">trainsplit</a>"
    ", "
    "<a href=\""RTT_FMT"\">rtt</a>"
    ")</td>",
    from_name, from,
    to_name, to,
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
  const char *from_name = airport(from);
  const char *to_name = airport(to);

  fprintf(
    fp,
    "<td>%s(%s)</td>"
    "<td>%s(%s)</td>"
    "<td>%s</td>",
    from_name, from,
    to_name, to,
    p.number
  );
}

static void trans_html(FILE *fp, size_t number, const char *iso, const struct trans t) {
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

void route_index_html(FILE *fp, const char *prev, const struct route *route, const char *next) {
  fprintf(
    fp,
    "<!DOCTYPE html>"
    "<html lang=\"en\">"
    HTML_HEAD(HTML_TITLE("%s - transportation - RaspBella"))
    "<body>"
    "<h1><a href=\"/\">home</a></h1>",
    route->iso
  );

  if (prev) {
    fprintf(
      fp,
      "<h1><a href=\"/%s\">prev</a></h1>",
      prev
    );
  }

  fprintf(
    fp,
    "<h1><u>%s</u></h1>",
    route->iso
  );

  if (next) {
    fprintf(
      fp,
      "<h1><a href=\"/%s\">next</a></h1>",
      next
    );
  }

  info(fp, route);

  if (route->count) {
    fprintf(
      fp,
      "<table>"
      "<tr>"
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

  fprintf(
    fp,
    "</table>"
    "</body>"
    "</html>"
  );
}
