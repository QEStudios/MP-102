# MP-102 Macropad

The MP-102 Macropad features 10 MX-compatible keys and 2 rotary encoders with optional buttons. It uses a Raspberry Pi Pico (RP2040) or compatible microcontroller as the brains. It is designed to be easy to build, needing only a 3D printer and a soldering iron.

## Ordering parts

The MP-102 was designed to be built on a budget of around $35 AUD, using cheap parts ordered from China. I've put the relevant purchase links here as well as in the [`layout-and-bom.xlsx`](other/layout-and-bom.xlsx) file, but all of the parts are generic and can be bought from wherever you find easiest (or cheapest).

I ordered the Hot Melt Inserts from the link provided quite a while before I started this project, so I didn't personally factor this cost into the price of my own build of the MP-102.

[All prices in Australian Dollars as of 2024-09-06]
| Item                            | Price | Link                                                              |
|---------------------------------|-------|-------------------------------------------------------------------|
| 5pcs Rotary Encoder             | $5.27 | https://www.aliexpress.com/item/1005003070250718.html             |
| 10pcs Keycaps                   | $4.17 | https://www.aliexpress.com/item/1005005825113345.html             |
| 10pcs Key Switches              | $4.61 | https://www.aliexpress.com/item/1005006376024657.html             |
| Raspberry Pi Pico               | $4.32 | https://www.aliexpress.com/item/1005006293406528.html             |
| 10pcs Hotswap Sockets           | $2.65 | https://www.aliexpress.com/item/1005006737039916.html (dead link) |
| M2 OD3.5 Brass Threaded Inserts | $5.93 | https://www.aliexpress.com/item/1005006465779940.html (dead link) |
| USB C Cable                     | $2.39 | https://www.aliexpress.com/item/1005006065386047.html (dead link) |
| PCB                             | $5.20 | https://jlcpcb.com/                                               |

You will also need 10 pcs M2 x 12 bolts and 8 pcs M2 nuts.

### If you are ordering the parts from somewhere else, you will need:
- **1 pcs Raspberry Pi Pico (RP2040)**. A clone will do, as long as it can run QMK code. The only requirement is that it must have **castellated pins** to fit inside the provided case. You will be soldering it SMD-style onto the board.

- **10 pcs MX-style key switches, of your choice**. These should be compatible with the under-board hotswap connectors.

- **10 pcs Kailh-style hotswap sockets**. These are required due to the design of the PCB and case.

- **2 pcs EC12 rotary encoders** (you can substitute encoders without a button, if you want).

- **10 pcs MX-style "standard profile / full size" keycaps**. I use keycaps with a flat-top profile (as they use paper inserts for legends), but you can use another profile of your choosing, or even 3D print your keycaps!

- **2 pcs M2 OD3.5mm hot melt brass inserts**. The case was designed for inserts with a length of **4 mm**, but you could use shorter 3 mm (or longer 5 mm) inserts, if those are what you have available.

- **10 pcs M2 x 12 bolts** and **8 pcs M2 nuts**.

- **USB-C data cable**, you probably already have one laying around.

- Optional: **4 pcs rubber feet** (or other non-slip feet). The case is 3D printed and therefore quite slippery, especially on a desk mat, so putting non-slip feet onto the macropad will prevent any unwanted sliding.

## 3D Print and PCB Instructions

### 3D Prints

All 3D model files can be found in the [`3d-models/`](3d-models/) folder in this repository.

You might want to first print out [`usb-c-test-piece.stl`](/3d-models/usb-c-test-piece.stl) and make sure that your USB cable fits through the hole, as this is the size of the opening to the USB C port on the Pico.

There are two different files for the knobs, one with 0.1mm tolerences and one with 0.2mm tolerences. I recommend printing both and choosing the one which fits better for you. You can also use the horizontal expansion setting in your slicer to fine-tune this to your liking.

All files (excluding [`usb-c-test-piece.stl`](3d-models/usb-c-test-piece.stl)) need to be printed only once, apart from the knob file (either [`knob-0.1mm-clearance.stl`](3d-models/knob-0.1mm-clearance.stl) or [`knob-0.2mm-clearance.stl`](3d-models/knob-0.2mm-clearance.stl), which you need to print 2 of.

The top part of the case should slide onto the bottom part of the case. You'll be inserting the brass inserts into the two holes on the underside of the top part of the case, so ensure your tolerances are correct for that.

If you opt to print your own keycaps, you'll have to make sure they are MX-compatible, and you'll want your printer to be well-calibrated. Flat-top keycaps in PLA tend to be a bit slippery, but I haven't yet tested printing the keycaps in TPU.

### PCB

The PCB was designed in KiCad 7, and the project files for the PCB can be found in the [`pcb/`](pcb/) folder in this repository.

The gerber files have been included in the [`pcb/gerbers/`](pcb/gerbers/) folder, generated using KiCad 7. You can re-generate them yourself from the KiCad project files if you want, but the provided gerbers should work fine.

I ordered the PCBs from JLCPCB due to their very low price and shipping costs, but you can use whichever fab house you prefer. The board is under 100x100mm and has no special production requirements, to make it as affordable as possible.

Make sure to order the PCB with a thickness of 1.6mm as the case was designed for a PCB of that size.

<h2 id="flashing-the-firmware">Flashing The Firmware (DO THIS FIRST!)</h2>

Because the case obstructs physical access to the Pico, you will need to flash it with firmware *before* you assemble the macropad. I use [QMK](https://qmk.fm/) as the firmware, which lets you reprogram the macropad without needing physical access to the Pico's board, so all subsequent reprogramming can be done without opening up the macropad.

You can always reflash the macropad at any time by following these same instructions.

The following steps will install the provided QMK code onto the macropad.

### Option 1: Using precompiled UF2 (easiest)

This is the easiest of the two options. I have provided a generated UF2 file that contains a basic F13-F24 mapping, and assigns the left encoder to scrolling and the right encoder to volume.

1. [Download the latest UF2](https://github.com/QEStudios/MP-102/releases/latest) of the keymap you want from the releases page.

2. **If the board doesn't already have QMK firmware on it:** Hold down the *BOOT* button on the Pico while plugging it into your computer.

    **If the board already has QMK firmware on it:** Hold down the *top-left* key on the macropad while plugging it into your computer.

    The Pico should appear as a storage device in your file manager.

3. Copy the downloaded UF2 into the Pico's drive in your file manager. It should restart itself and be ready to use as a macropad.

### Option 2: Building from source

If you want to modify the QMK definitions to change keybinds and such, you should do this instead!

1. Install QMK by following [this guide](https://docs.qmk.fm/newbs_getting_started).

2. Copy the [`mp102/`](firmware/mp102/) directory from the `firmware/` folder in this repository into your QMK firmware folder's `keyboards/` directory.

3. **If on Linux:** Run `qmk flash -kb mp102 -km default` in your terminal.

    **If on Windows:** Start the "QMK MSYS" program from the start menu, and then run `qmk flash -kb mp102 -km default` in the terminal that appears.
    
    If the board already has QMK firmware on it, it should automatically be flashed and restart with the new code. Otherwise, plug the Pico into your computer while holding the BOOT button down, and it will be flashed with the QMK firmware.

    If you want to use a different keymap to the default one, change `default` in the command to the name of the keymap you want to use.

    If you have trouble getting QMK to flash the Pico directly, use `qmk compile` instead, and copy the `.uf2` file from your `qmk_firmware/` directory onto the Pico's drive in your file manager.

## Assembly

### Step A: Soldering

Solder the Raspberry Pi Pico first, and then the hotswap sockets. These parts need to be soldered onto the **BACK** of the PCB.

The two rotary encoders can then be soldered onto the **FRONT** of the PCB, taking care when soldering near the Pico.

### Step B: Hot Melt Brass Inserts

Use your soldering iron to gently press the brass inserts into the holes in the two corners of the top case half. The inserts should be flush with the surface of the hole. A trick I like to use is to push them in most of the way with the iron, and then quickly press them flush with the end of a metal ruler while they're still hot. If you have brass 

### Step C: Attaching The Case

Using eight M2 bolts and M2 screws, secure the PCB onto the bottom of the case. The heads of the bolts should be on the underside of the case, with the nuts on top of the PCB, clamping them together.

The top half of the case can be secured onto the bottom half using the last two M2 bolts, going through the bottom of the case into the threaded inserts.

### Step D: Inserting The Switches

Push each keyswitch into a cell in the plate. The top 2 rows should be oriented normally (with the pins facing towards the bottom of the macropad), and the bottom row with only 2 switches should be upside-down (with the pins facing towards the top of the macropad). If you don't rotate the bottom row of switches 180 degrees, they won't go into the sockets and therefore will be useless!

Once the keyswitches are all in the plate, you can press the whole plate into the PCB at once. This shouldn't require too much force. Make sure the switches are all snug against the PCB and there's no wobble when you actuate them.

You can then put the keycaps onto the switches. There shouldn't be any issue inserting the caps onto the bottom row of upside-down switches, as the stems are rotationally symmetric.

### Step E: Putting On The Knobs And Feet

You can then push the knobs onto the encoder shafts, and put feet onto the macropad.

**Your macropad is now assembled and ready for use!**

## Usage

The key mapping on the macropad is different depending on [which keymap you flashed](#flashing-the-firmware):

<details open>
<summary id="default-keymap"><code>default</code></summary>
<br>

The `default` keymap has the following key configuration:
```
    Scroll     Volume
    (F23)       (F24)
+-----+-----+-----+-----+
| F13 | F14 | F15 | F16 |
+-----+-----+-----+-----+
| F17 | F18 | F19 | F20 |
+-----+-----+-----+-----+
      | F21 | F22 |
      +-----+-----+
```
You can bind these F13-F24 keys to specific actions in your programs, or write an [AutoHotkey](https://www.autohotkey.com/) script to perform custom actions when you press a key.

---

</details>

<details>
<summary id="osu-mania-keymap"><code>osu-mania</code></summary>
<br>

The `osu-mania` keymap has the following key configuration:
```
    Scroll     Volume
    (F23)      (MUTE)
+-----+-----+-----+-----+
| F13 |GRAVE| ESC |ENTER|
+-----+-----+-----+-----+
|  D  |  F  |  J  |  K  |
+-----+-----+-----+-----+
      | UP  | DN  |
      +-----+-----+
```
This keymap was designed for use in the game [osu!mania](https://osu.ppy.sh/), for people who prefer different keyswitches for Mania vs normal computer use. It shouldn't require any rebinding from the default keybinds in osu!mania. You can rebind F13 and F23 to your own custom macros if you want.

---

</details>

<details>
<summary id="osu-mania-alt-keymap"><code>osu-mania-alt</code></summary>
<br>

The `osu-mania-alt` keymap has the following key configuration:
```
    Scroll     Volume
    (F23)      (MUTE)
+-----+-----+-----+-----+
| F13 |GRAVE| ESC |ENTER|
+-----+-----+-----+-----+
|  D  | UP  | DN  |  K  |
+-----+-----+-----+-----+
      |  F  |  J  |
      +-----+-----+
```
This is an alternate version of the [`osu-mania` keymap](#osu-mania-keymap) which moves the F and J keys to the bottom row. This might feel more ergonomic for some people.

</details>

## Contributing

*If you choose to contribute, you agree to your work being licensed according to the [Licences](#licences) section of this README.*

If you found an issue with this project, feel free to [create an issue](https://github.com/QEStudios/MP-102/issues) on github.

If you would like a custom keymap you created to be added to this repository, [create a pull request](https://github.com/QEStudios/MP-102/pulls) adding the keymap, and I'll take a look.

## Licences

The firmware (everything in the [`firmware/`](firmware/) directory) for this project is licensed under [GPL-2.0-or-later](LICENSES/GPL-2.0-or-later.txt), as per the [QMK license](https://qmk.fm/licence).

Everything else in this repository (including everything in the [`pcb/`](pcb/), [`3d-models/`](3d-models/) and [`other/`](other/) directories, and this README), is licensed under [CERN-OHL-W-2.0](LICENSES/CERN-OHL-W-2.0.txt).

You can find the full licence texts in the [`LICENCES/`](LICENCES/) directory.
