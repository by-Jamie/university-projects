# USB oscilloscope

A two-layer PCB design adapted from the Velleman EDU oscilloscope kit in Proteus. The project covers the analogue input circuitry, PIC18F24J50 controller and board layout.

[Schematic](Documentation/Schematic.PDF) · [PCB layout](Documentation/PCB.PDF) · [Bill of materials](Documentation/BOM.pdf)

## Review the design

Start with the schematic to follow the input signal through the impedance matching and amplification stages. The voltage reference and microcontroller sections show how the analogue circuitry connects to the digital side of the board.

The [Proteus project](OscilloscopeProject.pdsprj) contains the editable design. The [fabrication folder](FabricationFiles/) includes Gerber, drill and component placement files.

## Project scope

The board includes a USB interface. Firmware and host software for acquiring and displaying waveforms are outside the scope of this hardware project.

---

[← All projects](../README.md) · [Jamie O'Connor](https://github.com/by-Jamie)
