.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _hydranfc_v1_shield:

HydraNFC v1
###########

HydraNFC v1, designed by Benjamin Vernoux, is a :zephyr:board:`hydrabus` shield with a TI TRF7970A,
four LEDs and four buttons. Its 13.56 MHz antenna connects through U.FL or optional SMA.

.. figure:: hydranfc_v1.webp
   :alt: HydraNFC v1 shield and antenna
   :width: 550px
   :align: center

   HydraNFC v1 (image: Benjamin Vernoux).

This hardware definition follows the v1.1 Rev1 schematic. NFC support is application-provided.

Connections
***********

Mount on top of HydraBus. VUSB supplies VIN; the interface and buttons use 3.3 V. EN2 is grounded,
the crystal is 13.56 MHz, and D1 indicates power. Header numbering follows
:dtcompatible:`bvernoux,hydrabus-header`, including power pins. Chip pins refer to the RHB package.

.. csv-table:: Transceiver connections
   :header: "Signal (chip pin)", "Header", "HydraBus", "Function"
   :widths: 27, 12, 12, 49

   "SCK / DATA_CLK (26)", "J1.4", "PB10", "SPI2 clock, host output"
   "MISO / I/O_6 (23)", "J3.7", "PC2", "SPI2 input; also DM1 data or DM0 samples"
   "MOSI / I/O_7 (24)", "J3.9", "PC3", "SPI2 data, host output"
   "CS / I/O_4 (21)", "J3.5", "PC1", "Active-low chip select"
   "IRQ (13)", "J2.5", "PA1", "Active-high interrupt, host input"
   "EN (28)", "J1.2", "PB11", "Active-high transceiver enable"
   "I/O_0 (17)", "J2.9", "PA3", "Hold low for SPI with chip select"
   "I/O_1 (18)", "J2.7", "PA2", "Hold high for SPI with chip select"
   "I/O_2 (19)", "J3.3", "PC0", "High at startup; SDM transmit enable"
   "I/O_3 (20)", "J3.13", "PC5", "Optional SDM transmit data, host output"
   "I/O_5 (22)", "J3.11", "PC4", "Optional SDM/DM1 bit clock, host input"
   "MOD (14)", "J2.17", "PA7", "Direct modulation input or receiver data output"
   "ASK/OOK (12)", "J1.3", "PB1", "Modulation selection input or receiver output"
   "SYS_CLK (27)", "J2.13", "PA5", "Optional transceiver clock output, host input"

``hydrabus_spi`` provides SPI2; the shield selects mode 1, MSB first. The 10 MHz ceiling assumes
a load below 30 pF; TI recommends 2 MHz. Reduce it for the host or wiring. HydraBus selects 5.25 MHz
with this ceiling. The SCK/MISO/MOSI GPIO references identify the same pads for mode switching.

Software must hold EN low, set I/O_0/1/2 to 0/1/1, then raise EN and observe the datasheet startup
timing. These are MCU-driven signals; the overlay performs no initialization.

Optional signals remain connected. Keep IRQ, SYS_CLK and receive outputs as host inputs; release
MOD/ASK/OOK before selecting their receiver-output functions. Coordinate GPIO direction and
pin mux changes when switching modes. PA5/PA7 can serve as SPI1 slave SCK/MOSI for sampling;
SPI1 is disabled by default. I/O_0..7 also support the parallel interface.

.. csv-table:: User controls (active high)
   :header: "Control", "Header", "HydraBus"
   :widths: 30, 35, 35

   "D2", "J1.1", "PB0"
   "D3", "J1.7", "PB3"
   "D4", "J1.9", "PB4"
   "D5", "J1.11", "PB5"
   "K1", "J1.10", "PB7"
   "K2", "J1.12", "PB6"
   "K3", "J1.8", "PB8"
   "K4", "J1.6", "PB9"

LED resistors are 4.7 kOhm; button series resistors and pull-downs are 10 kOhm. Use inputs without
internal pulls. These connections occupy the default SPI1, I2C1 and CAN1 routes; I/O_0/1 occupy
USART2, and PB3/PB4 overlap SWO/JTAG. Disabling nodes leaves their circuits connected.
USB, microSD and the HydraBus user LED/button remain available.

Usage
*****

Build for ``hydrabus`` with ``--shield hydranfc_v1``, ``CONFIG_SPI`` and ``CONFIG_GPIO``.
The :dtcompatible:`ti,trf7970a` node is ``trf7970a_hydranfc_v1``. Controls use lowercase markings
with the ``_hydranfc_v1`` suffix. Enable ``CONFIG_LED_GPIO``/``CONFIG_LED`` for LEDs and
``CONFIG_INPUT_GPIO_KEYS``/``CONFIG_INPUT`` for buttons.

References
**********

* `HydraNFC v1 specifications <https://hydrabus.com/hydranfc-1-0-specifications/>`_
* `v1.1 Rev1 schematic and PCB <https://github.com/hydrabus/hydranfc/tree/master/hardware/HydraNFC_1_1_Rev1>`_
* `Manufacturer pinout <https://github.com/hydrabus/hydranfc/blob/master/hardware/HydraNFC_modes_and_pinout.pdf>`_
* `TRF7970A datasheet <https://www.ti.com/lit/ds/symlink/trf7970a.pdf>`_
