ROUTE(
  INFO(SINGLE|WCA, .wca = "NewcastleBBO2026"),
  train("W83679", "BHG", "EDB"),
  train("G25687", "EDB", "NCL"),
  train("C32723", "NCL", "BLO"),
  train("C32735", "BLO", "MCE"),
  train("C32739", "MCE", "DOT"),
  train("C32750", "DOT", "NCL"),
  bt(BT_JOURNEY, 972125579, "Newcastle Station", "Dilston Road"),
)
