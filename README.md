# COE718 Media Center

Open **MediaCenter.uvprojx** in Keil ÂµVision. Target **MediaCenter** uses the MCB1700 with LPC1768, Arm Compiler 5.06 update 7, Keil LPC1700_DFP 2.7.2 and ARM CMSIS (project version 5.8.0). Build with **Project â†’ Rebuild all target files**. The prebuilt flash image is **Objects/MediaCenter.hex**. On the lab PC, connect the board's power and its debug probe, choose the probe used in your lab under **Options for Target â†’ Debug**, and select **Flash â†’ Download**. Reset/run the board. The USB device port used for PC audio is separate from the debug probe.

| Screen | Joystick controls | Expected result |
| --- | --- | --- |
| Menu | Up/down, then press inward | Highlight wraps across four choices. |
| Photo gallery | Left/right, press to exit | Browse three images, with a number and caption. Left from the first wraps to the last. |
| MP3 player | Press inward or move left to exit | Connect a data cable between the PC and the board's USB device port. Open the player, select the new USB speaker in the PC sound settings and open **pc_media/Nyan_Cat.mp3** on the PC and play it. The potentiometer adjusts volume. Exiting disconnects the USB device. |
| Snake | Steer with four directions, press to exit | Eat yellow food. A wall or body collision ends the round. Up restarts after a loss or win. Best score lasts until board reset. |
| Stopwatch | Up to start, pause or resume. Down to stop and reset. Press to exit. | Displays minutes and seconds. Exiting clears the counter. |

## How the program works

- **src/main.c** sets up the Lab 2 display/joystick and a 10 ms SysTick. Two matching samples confirm a transition. Holding Select opens a screen once. Release before pressing again.
- **src/media.c** routes one joystick event to the current screen. Snake uses two fixed coordinate arrays on a 16 Ã— 10 grid. Every 250 ms it checks the next head position before shifting the segments. A normal move may enter the vacating tail cell. The stopwatch adds the difference between ticks while running. Neither application uses a blocking delay.
- **src/display.c** draws the active screen with the Lab 2 GLCD functions. The three 40 Ã— 32 pictures occupy 7,680 bytes of flash. Each is displayed at 160 Ã— 128 using one enlarged row in RAM. The RGB565 arrays are in **assets/pictures.c**, beside the board BMPs and full-size source PNGs.
- **audio/usbdmain.c** adapts the manual's USB speaker example. The PC decodes the MP3. The course USB stack receives 32 kHz mono PCM through endpoint 3. Timer 0 feeds the DAC and periodically reads the completed potentiometer conversion without waiting. USB hardware waits use a finite counter and report an error instead of looping forever. Entering the player initializes the stream and connects USB. Exiting disconnects it, disables the endpoint DMA and interrupts, stops Timer 0, and leaves the DAC at its midpoint.
- **audio/DMA.sct** reserves USB SRAM for the example. The linker must place `UDCA` at **0x20080000**. The Lab 2 startup uses a 2 KiB main stack here to leave room for drawing and interrupts. Code builds below 32 KiB of flash.

## Course sources and assets

The Media Center handout Â§Â§2.1â€“2.4 and Appendix A1 supply the menu, USB streaming and RGB565 requirements. The Week 8 summary supplies the Snake and stopwatch design. Lab 2 supplies GLCD, fonts and joystick files from its Blinky_ULp project. The joystick files have only final-newline fixes. SysTick timing follows the course Blinky code and the timer discussion in Lab 3a Â§2.2. The three supplied lecture attachments are overview material. Board-specific USB details come from the example named in the project handout.

The U: drive was unavailable. The Keil/NXP support sources were obtained from the [course example folder in a public mirror](https://github.com/awaisirshad1/COE718-Labs/tree/a74c1c5611811a336842255968dff61f106528d7/Project/Examples/USBAudio). The starter headers and copyright notices are retained. Integration edits adapt the register and clock names to the installed LPC1768 pack, split the standalone example into enter/exit operations, clear audio state, and correct the endpoint event mask. The menu, graphics, Snake, stopwatch and tests are project code.

The gallery now shows Tralalero Tralala, Bombardiro Crocodilo and Ballerina Cappuccina. See **assets/SOURCES.md** for the image origins. The original three BMPs are retained but are not displayed. **pc_media/Nyan_Cat.mp3** is the audio loop served by [Nyan Cat](https://www.nyan.cat/). It plays on the PC; no MP3 decoding or song storage was added to the firmware.

## Verification and remaining board checks

The Keil rebuild log is **build.txt**. The host test substitutes LCD and audio I/O, then runs the actual application and renderer. It checks LCD bounds and every gallery scanline, two audio enter/exit cycles, Snake's tail, collisions and full-board win, plus stopwatch rollover, pause, resume, reset and exit. Run from the project folder with GCC:

```powershell
gcc -std=c99 -Wall -Wextra -Werror -Isrc -Iboard -Iassets src/media.c src/display.c assets/pictures.c tests/media_test.c -o "$env:TEMP/media_test.exe"
& "$env:TEMP/media_test.exe"
```

No board or debug probe was detected during development. On the MCB1700, record these observations for the demo and final report:

1. Browse all three images. Check colours, orientation, and that one inward press enters or exits exactly once.
2. Select the audio device on the PC, play an MP3, and check audible playback. Turn counterclockwise to test for louder output and clockwise for quieter output. Exit during playback, confirm the PC loses the USB speaker, then reopen and play again.
3. Eat food, steer into the wall or body, restart, and check that the round score resets and the best score persists.
4. Time 60 seconds against a separate clock. Record the actual displayed time, pause for 10 seconds, resume, and verify the paused interval is excluded.


## November 26 update and board retest

The user reported that selecting MP3 froze the board. The exact hardware flag causing the freeze has not been observed in a debugger. The revised program bounds USB clock, command, endpoint and packet waits; removes the ADC busy-wait from the 32 kHz interrupt; starts Timer 0 only after USB setup succeeds; and keeps SysTick above the audio interrupts. The Lab 2 GLCD and joystick drivers are unchanged.

Release the joystick after entering MP3, then press inward again **or move LEFT** to return. This also works on the USB error screen in the host tests. If setup fails, report the number shown: **1** = USB clocks, **2** = command acknowledgement, **3** = command data, **4** = endpoint realization, **5** = received packet. An error identifies a failed wait, not necessarily a bad cable. If the controller itself cannot accept a disconnect command, unplug its device cable before retrying.

Host regression test (requires Python and GCC):

```powershell
python tests/run_usb_test.py
```

This runs the actual wait/start/stop functions with ready and stuck mock registers. It excludes the unrelated legacy DMA descriptor builder, whose cast-lvalue syntax requires Keil. It does not emulate real enumeration, USB transfers, interrupt timing or sound.

**Retest on the board:** enter and exit with no audio cable; connect USB and play Nyan Cat; exit during playback; re-enter and select the USB speaker again; browse all three new photos. Record any error number or persistent freeze. The build and PC tests are not confirmation that the revised firmware works on the physical board.
