ROUTE(
  INFO(SINGLE|EXTRA, .extra = "Try teach Maya 3x3, and BG"),
  train("W34206", "CRE", "GLC"),
  train("W69015", "GLQ", "BHG"),
  bt(BT_JOURNEY, 888230979, "Bathgate", "Edinburgh"),
  bus("Lothian City", "14", "Leith Street", "Greendykes"),
  bus("Lothian City", "14", "Greendykes", "South Bridge"),
  bt(BT_JOURNEY, 888473724, "Edinburgh", "Bathgate"),
)
