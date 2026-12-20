.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _gentilkiwi_kpn512:

gentilkiwi kPN512
#################

The `kPN512`_ V1.0 has an NXP PN512 in HVQFN32, a PCB antenna and two 2.54 mm
headers: **H1 (5 pins)** and **H2 (7 pins)**. It is wired for SPI (A1 low, A0 high).
This shield describes the hardware; no NFC driver is provided.

.. figure:: images/gentilkiwi_kpn512.webp
   :align: center
   :width: 680px
   :alt: kPN512 component-side PCB layout, with H2 above H1 and antenna on the right

   Component side, antenna on the right (gentilkiwi, CC BY 4.0).

Connections
***********

Supply **3.3 V** and use 3.3 V logic. SPI uses mode 0, MSB first, up to **10 MHz**.
Headers fit **above or below** the PCB with unchanged numbering: pin 1 has a
**square pad**. Both rows count left to right in the component-side view above;
the bottom view is mirrored. Follow the silkscreen.

======  ======  ==========  =======================================
Header  Signal  U1 pin      Purpose / direction at module
======  ======  ==========  =======================================
H1.1    GND     Ground      Common ground
H1.2    +3.3V   Supply      3.3 V supply
H1.3    NRSTPD  6           Active-low reset/power-down input
H1.4    SIGIN   7           Optional serial signal-interface input
H1.5    SIGOUT  8           Optional serial signal-interface output
H2.1    CLK     29 D5/SCK   SPI clock input
H2.2    MOSI    30 D6/MOSI  SPI data input
H2.3    MISO    31 D7/MISO  SPI data output
H2.4    CS      24 ALE/NSS  Active-low SPI chip select input
H2.5    IRQ     23          Interrupt output; host input
H2.6    AUX1    19          Optional analog/digital test output
H2.7    AUX2    20          Optional analog/digital test output
======  ======  ==========  =======================================

The overlay declares **CS, IRQ and NRSTPD**. R45 pulls NRSTPD to 3.3 V (10 kohm):
assert low using open drain, then release to high impedance. IRQ is declared
active low with a pull-up; match the PN512 configuration and keep the host pin
as an input, even when polling. Remove ``irq-gpios`` or ``reset-gpios`` only if unwired.

For optional **SIGIN, SIGOUT, AUX1/AUX2** wiring, map their header pins and add
``nxp,sigin-gpios``, ``nxp,sigout-gpios``,
``nxp,aux1-gpios`` or ``nxp,aux2-gpios`` to ``&gentilkiwi_kpn512``. Configure the
PN512 before driving SIGIN; keep SIGOUT/AUX host pins as inputs without pulls.
For analog AUX use, select an analog input instead of a GPIO property. R25/R26 are
optional **1 kohm AUX1/AUX2-to-ground** footprints, not fitted in the reference BOM.
Unused signals may remain open. The board has no user LED or button.

Configuration
*************

Before loading ``--shield gentilkiwi_kpn512``, provide ``gentilkiwi_kpn512_spi`` on
the host SPI controller and ``gentilkiwi_kpn512_header``, a
:dtcompatible:`gentilkiwi,kpn512-header` GPIO mapping: CS ``0x24``, IRQ ``0x25``,
NRSTPD ``0x13``. IDs encode header/pin (``0x24`` = H2.4). Configure the host's
CLK/MISO/MOSI pins and enable the application's SPI/GPIO support.

See the `kPN512`_ hardware project and `PN512 datasheet`_.

.. _kPN512: https://oshwlab.com/gentilkiwi/kpn512_board
.. _PN512 datasheet: https://www.nxp.com/docs/en/data-sheet/PN512.pdf
