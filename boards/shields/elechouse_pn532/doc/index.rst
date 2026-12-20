.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _elechouse_pn532:

Elechouse PN532 V3/V4
#####################

The `Elechouse PN532`_ has a PCB antenna and selectable SPI, I2C or HSU (High
Speed UART). Elechouse specifies V4 as hardware/software compatible with V3.
These shields describe the hardware; no NFC driver is provided.

.. figure:: images/elechouse_pn532.webp
   :align: center
   :width: 240px
   :alt: Elechouse PN532 V4 module

   PN532 V4 (image courtesy of Elechouse).

Connections
***********

Supply VCC with **3.3--5 V** and connect GND. Select one interface before power-up:

=======================  ==============  ====================================
Shield                   Selector 1 / 2  Interface
=======================  ==============  ====================================
``elechouse_pn532_spi``  OFF / ON        J2: mode 0, LSB first, up to 5 MHz
``elechouse_pn532_i2c``  ON / OFF        JP1: address **0x24** (7-bit)
``elechouse_pn532_hsu``  OFF / OFF       JP1: **115200 baud, 8N1** at startup
=======================  ==============  ====================================

Numbering follows the `V3 schematic`_; identify contacts by their PCB labels.
J2 and auxiliary contacts use **3.3 V logic**. PWR is a supply LED.

SPI and control: J2
===================

=============  ==================  =========================================
Pin / label    PN532 pin           Connection / purpose
=============  ==================  =========================================
1 SCK          30 SCK/P72          Host SCK output
2 MISO         29 MISO/P71         Host MISO input
3 MOSI         28 MOSI/SDA/HSU_TX  Host MOSI output
4 SS           27 NSS/SCL/HSU_RX   Host chip select, active low
5 VCC / 6 GND  Supply / ground     3.3--5 V / common ground
7 IRQ          25 P70_IRQ          Optional active-low interrupt; host input
8 RSTO         26 RSTOUT_N         Reset-state output; **not a reset input**
=============  ==================  =========================================

I2C and HSU: JP1
================

JP1 is labelled **SCL/SDA** on the front and **RXD/TXD** on the back.
HSU names RX/TX from the **module's** perspective:

===========  =================  ===========  ============================
Pin / label  PN532 pin          I2C host     HSU host
===========  =================  ===========  ============================
1 SCL / RXD  27, level shifted  SCL (clock)  **TX output** to module RXD
2 SDA / TXD  28, level shifted  SDA (data)   **RX input** from module TXD
3 VCC        Supply             3.3--5 V     3.3--5 V
4 GND        Ground             GND          GND
===========  =================  ===========  ============================

I2C supports up to **400 kHz**, set by the host bus ``clock-frequency``. Add
SDA/SCL pull-ups to the host I/O supply: V3's R6/R7 are on the PN532 side of
the level shifters. Use ``reg = <0x24>``; ``0x48`` is the write-address byte.
HSU is a logic-level UART without flow control. Both modes need only these
four wires; IRQ and reset are optional.

JP1 shares PN532 pins with J2 SS/MOSI. Leave the unused interface disconnected.
IRQ and RSTO must remain host inputs if connected. Optional ``irq-gpios`` refers
to J2.7; ``reset-gpios`` refers to **J1.1**, never RSTO.

Auxiliary contacts: J1
======================

This unpopulated **1.27 mm** row requires a fine-pitch header or soldered wires
and has no default mapping. Positions run from RSTPDN to AUX1:

===========  =========  ==================================================
Pin / label  PN532 pin  Purpose / direction at module
===========  =========  ==================================================
1 RSTPDN     38         Active-low reset/power-down input
2 SIGIN      36         Serial signal-interface input
3 SIGOUT     35         Serial signal-interface output
4 SIGCLK     34         External secure-IC clock output (P34/SIC_CLK)
5 INT1       33         Interrupt input / firmware GPIO (P33_INT1)
6 INT0       32         Interrupt input / firmware GPIO (P32_INT0)
7 DBGTXD     31         Debug UART output, separate from HSU (P31/UART_TX)
8 DBGRXD     24         Debug UART input, separate from HSU (P30/UART_RX)
9 AUX2       13         Analog/digital test output
10 AUX1      12         Analog/digital test output
===========  =========  ==================================================

Leave unused contacts open. Configure PN532 functions before use; never drive
outputs or apply pulls to analog outputs. V3's R1/R9 bias RSTPDN: use open-drain
control if wired. Verify these V3 schematic connections on V4 before using J1.

Configuration
*************

In the board devicetree, label the connected host controller
``elechouse_pn532_spi``, ``elechouse_pn532_i2c`` or ``elechouse_pn532_serial``.
For example, ``elechouse_pn532_i2c: &i2c1 {};`` selects an existing controller.
Configure its pins as above. These labels must exist before the shield is
processed; application overlays are applied afterward.

SPI additionally needs ``elechouse_pn532_header``, a
:dtcompatible:`elechouse,pn532-header` GPIO mapping with SS at position 4.
I2C/HSU need no GPIO mapping by default. Build with ``--shield`` and the selected
name; enable the application's SPI/GPIO, I2C or serial support.
``SPI_DT_SPEC_GET`` applies the SPI rate and bit order; lower
``spi-max-frequency`` if the host or wiring requires it. The driver must also
handle the PN532 power-down wake-up delay.

See the `V3 user guide`_, `V3 schematic`_, `V4 wiring reference`_ and `PN532 datasheet`_.

.. _Elechouse PN532: https://www.elechouse.com/product/pn532-nfc-rfid-module-v4/
.. _V3 user guide: https://www.elechouse.com/elechouse/images/product/PN532_module_V3/PN532_%20Manual_V3.pdf
.. _V3 schematic: https://www.elechouse.com/elechouse/images/product/PN532_module_V3/PN532_shematic_drowing.pdf
.. _V4 wiring reference: https://www.elechouse.com/docs/pn532-v4/
.. _PN532 datasheet: https://www.nxp.com/docs/en/nxp/data-sheets/PN532_C1.pdf
