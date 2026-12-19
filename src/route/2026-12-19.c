ROUTE(
  INFO(SINGLE|WCA, .wca = "ManchesterDuals2026"),
  train("Y53419", "BHG", "HYM"),
  train("G06413", "HYM", "PRE"),
  train("Y45943", "PRE", "MAN"),
  bt(BT_JOURNEY, 978707045, "Manchester Piccadilly", "Plymouth Grove"),
  bt(BT_JOURNEY, 978901547, "Plymouth Grove", "Manchester Piccadilly"),
  train("W09284", "MAN", "LAN"),
  bt(BT_JOURNEY, 978958432, "Lancaster Bus Station", "Lancaster Business Park"),
)
