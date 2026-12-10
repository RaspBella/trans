ROUTE(
  INFO(SINGLE|WCA, .wca = "SouthportAutumn2026"),
  train("P24125", "SOP", "WGW"),
  train("W33290", "WGN", "PNR"),
  train("W85211", "PNR", "HYM"),
  bt(BT_JOURNEY, 935559389, "Queensferry Street", "Dunfermline"),
)
