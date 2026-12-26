# Sun Meter

A small solar sensor that you can print and build yourself. It tells you the UV index and the brightness of the sky over your terrace, garden or playground. It sends by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

![The sun meter: a small case with a solar panel, and beside it a post with a round white window on top, on one bracket](docs/images/hero.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> **The UV index from this unit is a guide only, not health advice.** It can be wrong, also on the low side, and it knows nothing about your skin, your medicines or how long you stay out. For decisions about your health, use your weather service and your doctor.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

## What it does

- **UV index and light**, every 15 minutes, and within about five minutes when the UV index has moved by 1.
- **A window that is chosen for UV.** Glass and most clear plastics hold back the rays that matter most here, so it is a thin disc of white PTFE.
- **Can be calibrated at home**, with nothing but a clear day.
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery inside.
- **Goes on a wall, a parapet or a flat post** with four screws, and has a hole for a safety cord.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  S[UV and light sensor under its window] -- 4 wires --> A[Solar case]
  A -- LoRa --> R[Home receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Where to put it](#where-to-put-it) · [Calibrate it](#calibrate-it) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the sun meter on a wall: the sensor under its white window on the left, the solar case with radio and battery beside it, both on one bracket](docs/images/cutaway.png)

![Exploded view of the sun meter with its parts named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified.

## How it works

The chip, a Lite-On LTR390-UV, counts ultraviolet light and visible light one after the other. The program turns the counts into a UV index and into lux.

**The UV index** is an international scale for how strongly the sun's rays can burn skin.

| UV index | Called |
|---|---|
| 0 to 2 | Low |
| 3 to 5 | Moderate |
| 6 to 7 | High |
| 8 to 10 | Very high |
| 11 and more | Extreme |

These are the bands that [the US Environmental Protection Agency gives](https://19january2021snapshot.epa.gov/sunsafety/uv-index-scale-0_.html), following the World Health Organization. In the middle of the day, much of India [reaches the upper bands](https://www.deccanherald.com/science/bengaluru-fights-invisible-enemy-as-the-uv-index-soars-as-high-as-13-3926320).

**The window** does three jobs. PTFE lets part of the UV through, it stands years of sun and rain, and it spreads the light, so that a low sun counts in a more natural way than through a clear pane. The price is that much of the light is lost, and how much depends on the sheet. That is why each unit has to be [calibrated](#calibrate-it).

**Do not replace it with something that only looks similar.**

| Material | For this window |
|---|---|
| PTFE sheet, 0.5 mm, pure white ("virgin") | Yes |
| Fused quartz | Lets UV through, but does not spread the light. Needs a new calibration |
| Window glass, acrylic, polycarbonate, PETG | No. They usually hold back much or all of the short UV |
| White acrylic or white HDPE instead of PTFE | No, unknown and easily mixed up with PTFE |

## Parts and cost

The electronics cost about **₹2,610**, plus about ₹780 for the window, printing and assembly, so about **₹3,390** in all. Prices are before delivery, seen in December 2026, so check them before you order. Those marked "est." are our estimates. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,613** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| Waveshare UV Sensor (C) with LTR390-UV, 27 × 20 mm ([Hubtronics](https://hubtronics.in/uv-sensor-c?tag=390)) | 1 | 638 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| **Window, printing and assembly** | | **780 (est.)** |
| Pure white PTFE sheet, 0.5 mm, a piece of 100 × 100 mm, and a silicone O-ring, 28 mm inside and 2 mm thick | | 170 |
| ASA filament, light colour, about 220 g | | 240 |
| Stainless screws: M2.5 × 10 mm pan head (18), M2.5 × 14 mm pan head (3), M2.5 × 12 mm countersunk with nuts (4) | | 170 |
| Four push-on jumper wires (female, 2.54 mm, 30 cm) and a 4-pin header, neutral-cure silicone, foam tape and soft foam, insulating tape, thin cable ties, heat-shrink | | 200 |

Other LTR390 boards up to 27 × 20 mm should work too, such as Adafruit's. We have not found the exact place of the chip and the plug on the Waveshare board: the chip should sit under the middle of the window, and nothing on the board may stand more than 4.5 mm above it. If it does, make `tall` in [`board_holder.part.txt`](hardware/source/board_holder.part.txt) smaller. One distributor lists the chip as obsolete, so check that before you plan a series.

You also need four 4 mm screws with washers, and with wall plugs for masonry, and a metre of 3 mm cord.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. [`sun_meter_plate.3mf`](hardware/sun_meter_plate.3mf) is a ready-arranged plate with one whole set, for a bed of 256 × 256 mm. [The STEP file](hardware/sun_meter.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `sun_meter_bracket` | 1 | 5, 60% | Prints lying on its side, which makes the arm strong. Do not turn it |
| `window_post` | 1 | 4, 20% | Top down, so that the O-ring gets a smooth groove |
| `window_cap` | 1 | 4, solid | Top down |
| `board_holder` | 1 | 3, 15% | |
| `base`, `sunshade` | 1 each | 4, 30% | The solar case, shared with other sensors |
| `hood` | 1 | 4, 20% | 38.4 mm high in print |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use a 0.4 mm nozzle, 0.2 mm layers and ASA, which stands the sun. A light colour keeps the battery cooler.

**Do not mix old and new prints.** On 25 December 2026 the hood, the window post and the board holder became 3 mm taller, so that the circuit board fits and the window still stands above the panel. Print all three from the present files. The post is now 53 mm high and the holder 42.4 mm.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Sensor board VCC (or VIN) | D0 on the XIAO, with its pin to the radio board cut |
| Sensor board GND | GND |
| Sensor board SCL | D6 |
| Sensor board SDA | D7 |

> [!IMPORTANT]
> **Cut the XIAO's D0 pin before you join the two boards.** The radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. With the pin in place, about 0.33 mA would flow all the time while the unit sleeps, some 8 mAh a day, and a press on the button would short the sensor's supply. We read this in Seeed's board files and have not measured it.
>
> 1. With the USB socket at the top, D0 is the first pin on the left. Cut it flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that one pin out instead.
> 2. Solder the wire to D0 on the XIAO itself.
> 3. Join the boards. With no battery, no USB and the sensor not connected, measure between D0 and 3V3. If the meter shows about 10 kΩ, the pin still touches: take the boards apart and look again.

VCC goes to D0 and not to 3V3, because the program switches the sensor off between readings. The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#sun-meter).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The sensor stays on its own small board under the window and gets a plug. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/sun_meter_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Two things differ from the hand wiring.** D0 is not joined to the radio board here, so **the XIAO's D0 pin stays uncut**. And a small transistor (Q1) protects the XIAO from a reversed battery. Check the polarity with a meter all the same.

**To order it**, send [`sun_meter_gerbers.zip`](hardware/pcb/fabrication/sun_meter_gerbers.zip) to a board maker: 2 layers, 1.6 mm, lead-free finish. The [parts list](hardware/pcb/fabrication/sun_meter_parts_list.csv) and the [placement file](hardware/pcb/fabrication/sun_meter_placement.csv) are for having the small parts fitted. We left the shop part numbers empty, so whoever orders fills them in and checks each part's direction in the maker's preview. The [circuit diagram](hardware/pcb/fabrication/sun_meter_schematic.pdf), the [assembly drawing](hardware/pcb/fabrication/sun_meter_assembly_drawing.pdf) and the KiCad 9 files are in [`hardware/pcb`](hardware/pcb).

| Plug | Type | What goes in |
|---|---|---|
| J1 BATTERY | JST PH, 2 pins, 2.0 mm | Battery, + and − as printed |
| J2 SOLAR | JST XH, 2 pins, 2.5 mm | Panel, + and − as printed |
| J3 HEAT SW | JST XH, 3 pins | Heat switch, on the **outer two** pins |
| J4 UV SENSOR | JST XH, 4 pins | Sensor board: V+ to VCC, G to GND, CL to SCL, DA to SDA |

**Putting it together**

1. Solder the small parts, or have the board maker do it. Then solder the four sockets by hand.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes, and check that they touch neither each other nor another pad. Solder the 14 pins and then the two wires.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. **Cut every pin on the underside to 2 mm or less.** Then check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and load the program. Then take USB off, check the battery's polarity with a meter at the plug, and plug it in.

**In the case**

- It needs the taller hood of the present files.
- **Stick insulating (Kapton) tape over the heads of the three tray screws.** They are steel and sit under the board, close to its pins.
- Lay the board on strips of non-conducting foam tape, 2.5 mm thick. Do not screw it down: the battery is underneath. Cable ties do not hold it either, because the board covers or misses the tray's slots.
- Stick a pad of soft foam, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. In the 3D model there is 5.7 mm of space up to the hood's roof, so the closed hood presses the pad lightly and keeps the board down. Measure your own: the foam should be 1 to 1.5 mm thicker than the space. If the hood does not close without force, take thinner foam.
- The four sensor wires get an XH plug at one end and push-on ends at the other. Lead the **push-on ends** down through the hole in the case base, because the plug is too wide for it.
- Finish all soldering before the battery goes into the case.

With the board, steps 2 and 3 of the [assembly](#assembly) fall away, and in step 6 the board takes the place of the two radio boards.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**. The UV sensor needs no library.
3. Open `firmware/sun_meter`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

These steps are for the hand-wired unit. With the [circuit board](#circuit-board), read that section first.

First load the firmware and try everything on the table. **Finish all soldering before the battery goes into the case.** If the battery's plug has to be changed, cut and join one wire at a time, so that its two wires never touch.

**The parts on the bench**

1. Solder four wires of about 5 cm to VCC, GND, SDA and SCL of the sensor board, and their other ends to the 4-pin header. Put heat-shrink on each pin's joint.
2. **Cut the XIAO's D0 pin**, as the [wiring section](#wiring) says, and solder the battery lead to the BAT pads. Then take four push-on wires of 30 cm, and solder their bare ends to D0, D6, D7 and GND of the XIAO. Label the push-on ends, because they all look alike later. Only now join the two boards, and **check D0 with the meter**.
3. Finish the panel, diode and heat switch wiring from the table above.
4. Cut a 36 mm disc from the PTFE sheet with scissors. Do not touch its middle, and wipe it with alcohol.

**The case**

5. Lead the four push-on ends down through the hole in the case base, one after the other.
6. Tape the battery to the base with the heat switch touching it, then screw the tray over them with the three **M2.5 × 14 mm** screws. Shorter ones barely grip, and the boards could shift onto the battery. Lay the joined boards on foam tape and strap them to the tray with a cable tie through the two slots at that end. Leave the other two slots empty: the battery bay's wall blocks them, and a tie over the battery would take the room it needs to swell.
7. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve and the screws with silicone. Stick the LoRa antenna flat inside the hood's long wall.
8. **Check the battery's plus and minus with a meter before you plug it in**, on both halves of the plug: the battery's + must meet the wire to BAT+. JST plugs are sold with either wire order, and a wrong one can destroy the board or make the battery dangerous. Then plug it in and close the hood with four M2.5 × 10 mm screws. Later, the two at the back can be reached with a thin screwdriver through the two 6 mm holes in the bracket, once it is off its wall.

**On the bracket**

9. Screw the bracket on now with four screws, because the case will cover the upper two. Its whole back must lie flat on something firm. Do not hang it on straps or cable ties: see [Where to put it](#where-to-put-it).
10. Lead the four wires down through the arm's hole near the wall plate. Put a ring of silicone around that hole, and screw the case on from below with four M2.5 × 10 mm screws.
11. Lay the wires in the groove under the arm, and lead them up through the front hole and through the board holder. Screw the holder on from below with two M2.5 × 10 mm screws.
12. Push the wires onto the header in the holder's pocket, and check each one against the table. Fix the sensor board on top with foam tape and a thin cable tie at its end, with the chip up and in the middle.
13. See that it sends, then slide the window post over the holder and screw it on from below with four M2.5 × 10 mm screws, for now without silicone.
14. Lay the O-ring in its groove and the PTFE disc on it. Put on the cap and tighten its four M2.5 × 10 mm screws crosswise, until the cap touches the post.
15. [Calibrate it](#calibrate-it). Only then seal around the foot of the post, and fill the groove under the arm with silicone.
16. Tie the cord through the round hole in the bracket's upper corner **and around something firm** that does not depend on the bracket's screws, such as a railing or an eye screw of its own.

## Where to put it

- **Under the open sky.** Much of the UV comes from the blue sky and not straight from the sun. Halfway up a wall the meter sees only half the sky and reads too low. Best is the side of a terrace parapet or of a thick wooden post, with the window about level with its top. Keep the screws as far from the edge as their plugs ask for.
- **No shade from about 9 to 4 o'clock**, not even from a wire or a branch.
- **Level.** Lay a spirit level on the window's cap, both ways.
- **Where you can reach it**, because the window has to be wiped.
- **On the inner side of the parapet**, so that nothing can fall on the people below.
- **Not on a railing, a pipe or a round pole.** With straps alone the bracket came out too weak when it was pushed sideways on a round pipe (a factor of 1.4, and we want at least 2), and its arm is in the way of a strap round a level rail. The slots in its plate are only for a steel band as a second hold beside the screws.

## Calibrate it

Until you do this, the UV index is little more than a guess: it could be half or double. The program starts with the assumption that a fifth of the UV reaches the chip. We estimated that, and have not measured it.

Choose a day without clouds, within an hour of the time when the sun is highest (about 12:30 in most of India). Do not look at the sun, and cover your own skin.

**First, measure the window**

1. On the receiver's web page, set the time between readings to 60 seconds. Note the UV index once it is steady. Call it **A**.
2. Undo the four screws under the window post, and lift the post off with its window. The bare chip now sees the sky. Keep your shadow away, and do not touch the chip.
3. Wait for the next two reports and note the UV index. Call it **B**. It looks far too high, which is right.
4. Put the post back and see that A comes back. If it does not, a cloud or haze has passed: start again.
5. Set **Reading multiplied by** to **1000 × B ÷ A**. For example, A = 12.0 and B = 50.4 give 4200.

If B is more than about ten times A, the sheet is too thick, or it is not PTFE.

**Then, compare**

Look up the UV index for your place, day and hour at a weather service, on a cloudless day. If your reading is off by more than a third, trust the service, and multiply the setting by *its value ÷ your reading*. This step matters, because the maker's own data sheets disagree: the first said 2300 counts for a UV index of 1, and those since 2023 say 1400. The program uses 1400. A few comparisons on different days are better than one.

The light has its own number, `LIGHT_PER_MILLE` in [`config.h`](firmware/sun_meter/config.h). Work it out from the light readings in the same way, if you need the lux to be right.

At the end, set the time between readings back to 900 seconds. Repeat all this once a year, and after changing the disc.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Open the card's settings and give it a name. The receiver can also show a warning when the UV index passes a limit that you choose there.

| Setting | At first | What it does |
|---|---|---|
| **Time between readings** (`period_s`) | 900 s | How often it reports. Quick changes come sooner |
| **Reading multiplied by** (`scale_per_mille`) | 5000 | Makes up for the window, in thousandths. Only for the UV index. See [Calibrate it](#calibrate-it) |

It reports:

| Name | Meaning |
|---|---|
| `uv_index` | UV index, in steps of 0.1 |
| `light_lux` | Brightness. Full sun is about 100,000 lux |
| `sensor_fault` | The sensor board did not answer three times in a row, so look at its wires. The other two are then left out |
| `battery_mv`, `charging`, `battery_low` | Its battery |

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set scale_per_mille 4200`. Close the Serial Monitor and the sensor starts again with them.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 15}` | `00 01 88 0E` | Minutes between readings, 1 to 720 |
| `{"scale_per_mille": 4200}` | `00 06 D0 41` | What the window takes away from the UV index |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked.

## Battery life

**These are estimates. Nothing has been measured.** With the home receiver it should use about 3 mAh a day, and somewhat more on days when clouds come and go. A 500 mAh cell would then last **roughly four months without any sun**. In direct sun the panel should refill a day's use in well under an hour. **In a hand-wired unit, all these figures need the [cut D0 pin](#wiring).** Without the cut it would use about 11 mAh a day, and the cell would last about six weeks. LoRaWAN over a long distance uses more. Below 3.55 V it reports only once an hour and does not look at the sky in between.

To charge by USB, take the bracket down, undo the hood's four screws (the rear two through the 6 mm holes in the bracket) and lift the hood off in a dry place. The panel's wires stay on, so do not pull. The heat switch stops charging by the sun above 40 °C, but not charging by USB.

## Limits and cautions

- **A guide only.** Do not use it to decide how long somebody can stay in the sun. A low reading does not mean that there is no risk, and a report can be late or get lost.
- **The chip sees other UV than the skin.** It answers to light from about 280 to 430 nm, while the UV index counts mostly the short end of that. The two go together only roughly, so expect larger errors in the morning and evening, under clouds, and behind or near glass.
- **Not for lamps.** Do not use it for tanning lamps, germicidal lamps or welding.
- **A dirty window reads low.** Wipe it with a soft wet cloth every few weeks, and after dust storms. Change the disc when it is scratched or yellow.
- **Clouds.** Each reading is a moment, not an average. Broken clouds make it jump.
- **It must not fall.** Tie the safety cord, and check the cord and the screws after storms and once a year. Do not hang it above a street or a path.
- **Strength is only a calculation.** We checked the bracket on a computer, on four wall screws at 60 °C: 10 kg pushing down on the case, pulling it away or pushing it sideways, and someone leaning on the window's end with 6 kg in a storm. The lowest result was an estimated 3.3 times the strength it needs. Under its own weight for ten years it was 7. The screws, the plugs, the wall, shaking and poor prints were not checked.
- **Battery.** Do not use a swollen, dented or unprotected cell.
- **The case and the post** are meant to shed rain but are not sealed against standing water. If mist shows under the window, open the post and dry it.
- **Lightning.** Do not make it the highest point, and stay away from it in a storm.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the sun meter and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 195 x 165 x 160 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The UV index beside a calibrated instrument, from sunrise to sunset, in clear, hazy and cloudy weather, for a whole year.
- How much UV the PTFE lets through at each wavelength and angle, how much that differs from sheet to sheet, and how it ages.
- The window's seal in a monsoon, and mist inside the post.
- The bracket and its screws with real loads, heat and shaking.
- Radio range, battery life, and the fit of the printed parts.
- The circuit board: nobody has made one yet.

**Improve**

- Use a sensor with a filter that follows the skin's response, or one with separate UVA and UVB channels such as the AS7331.
- Mould the window as a small raised dome, so that water and dust run off and a low sun is measured better.
- Calibrate every unit at the factory under a lamp of known strength.
- Average over several minutes, and correct for the height of the sun.
- Go from the [carrier board](#circuit-board) to one board with its own certified radio module, and join the sensor to it with a sealed, locking plug.
- Add a vent that lets damp out.
- Give every unit its own radio key at the factory.
- Add a mount for railings and round poles that is bolted, with a V behind it, and test it.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| UV index and its measurement | ISO/CIE 17166 for the skin's response, WMO and WHO guides on the UV index, calibration by an accredited laboratory |
| Claims about health | Medical device rules, if it is ever sold with advice for a person |
| Water and dust | IEC 60529 (IP rating) |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Electrical safety and EMC | IEC 62368-1, EN 301 489 |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/sun_meter`](firmware/sun_meter) | The program. `sun_meter.ino`, `sun_logic.h` and `ltr390.h` are about the sun. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad 9 files, `fabrication` for the board maker, and the check reports |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
