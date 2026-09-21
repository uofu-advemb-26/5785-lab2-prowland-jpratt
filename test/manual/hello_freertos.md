Manual test for hello_freertos
Parker and Jared

#Setup#
Wire the probe pico to the target pico w:
GP2 - SWCLK
GP3 - SWDIO
GND - GND
GP4 - GP1
GP5 - GP0
VSYS - VSYS

Plug in the probe only. Then run these:
cmake -B build -S .
cmake --build build
cmake --build build --target openocd_flash

It should say Verified OK at the end.
Check what serial port the board is on:
ls /dev/tty.*
Then open the serial port with correct port on your system:
screen /dev/tty.usbmodemXXXX 115200

Test steps
1. Watch the LED for 15 seconds. It should blink about once a second.
2. Keep watching. After every 5th blink, it stays off twice as long as normal.
3. Type hello. It should print HELLO.
4. Type WoRlD. It should print wOrLd.
5. Type 12345. It should print 12345.
6. Type @[`{ . It should print @[`{ with nothing changed.
7. Type fast for a few seconds. It should still echo right and the LED keeps blinking.

If all 7 work the test passes. If not write down which step and what it did instead.

Notes
We are just eyeballing the LED timing so this would not catch it being slightly off.
