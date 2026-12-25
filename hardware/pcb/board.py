"""Sun meter board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# An L: the plugs lie along the back wall, and the tray's opening for the battery and panel wires stays free
b = Board("sun_meter", "Sun meter board",
          outline=[(-1.6, -20), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, 10.3), (-1.6, 10.3, 0)],
          texts=[("SOLAR", -6.6, 19.3, {"size": 0.8})],
          notes=["Pins as in sun_meter.ino: D0 powers the light sensor (HIGH = on), D6 clock, D7 data."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0="UV_PWR", d6="UV_SCL", d7="UV_SDA")
b.battery(plug=(-15.3, 14.0), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.3, -9.0), schottky=(20.0, -9.0), zener_rot=90, schottky_rot=90)
# The sensor board brings its own pull-ups and capacitors, and D0 feeds it directly, as in the wired version
b.jst("J4", "XH", 4, "UV SENSOR", {1: "UV_PWR", 2: "GND", 3: "UV_SCL", 4: "UV_SDA"}, (5.0, -12.0), 90,
      {1: "V+", 2: "G", 3: "CL", 4: "DA"}, "Light sensor in the window post")
b.radio_caps(c10u=(24.6, -6.9), c100n=(24.6, -10.4))
run(b)
