ROUTE(
  .info = "Leave Nuneaton Via Greenfaulds",
  train("C00581", "NUN", "GRL"),
  bt(BT_JOURNEY, 970245577, "Greenfaulds Station", "Cumbernauld Town Centre"),
  bt(BT_JOURNEY, 970255266, "Cumbernauld Town Centre", "Dunfermline"),
)
