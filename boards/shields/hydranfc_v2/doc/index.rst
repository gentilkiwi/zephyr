.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _hydranfc_v2_shield:

HydraNFC v2
###########

HydraNFC v2, designed by Benjamin Vernoux, is a :zephyr:board:`hydrabus` shield with an ST25R3916,
four LEDs, two buttons and a differential antenna with automatic tuning.

.. figure:: hydranfc_v2.webp
   :alt: HydraNFC v2 R1.5, differential antenna and HydraBus
   :width: 550px
   :align: center

   HydraNFC v2 R1.5 kit (image: Benjamin Vernoux).

This hardware definition follows the manufacturer's firmware. NFC support is application-provided.

Connections
***********

Mount on top of HydraBus. The shield uses VUSB, 3.3 V and a 27.12 MHz crystal. Header numbering
follows :dtcompatible:`bvernoux,hydrabus-header`, including power pins. Chip pins refer to QFN32.

.. csv-table:: SPI and interrupt connections
   :header: "Signal (chip pin)", "Header", "HydraBus", "Function"
   :widths: 27, 12, 12, 49

   "SCK / SCLK (30)", "J1.4", "PB10", "SPI2 clock, host output"
   "MISO / MISO_SDA (32)", "J3.7", "PC2", "SPI2 data, host input"
   "MOSI (31)", "J3.9", "PC3", "SPI2 data, host output"
   "CS / BSS (29)", "J3.5", "PC1", "Active-low chip select"
   "IRQ (27)", "J2.5", "PA1", "Active-high interrupt, host input"

``hydrabus_spi`` provides SPI2; the shield selects mode 1, MSB first and a 10 MHz ceiling
(5.25 MHz on HydraBus). Reduce it for the host or wiring. IRQ is optional for polling;
PA1 must remain an input.

.. csv-table:: User controls (active high)
   :header: "Control", "Header", "HydraBus"
   :widths: 30, 35, 35

   "D1", "J1.1", "PB0"
   "D2", "J1.7", "PB3"
   "D3", "J1.9", "PB4"
   "D4", "J1.11", "PB5"
   "K1", "J1.8", "PB8"
   "K2", "J1.6", "PB9"

Use button inputs without internal pulls, as in HydraFW. LEDs occupy the default SPI1 route
and PB3/PB4 debug pins; buttons occupy CAN1. Disabling nodes leaves their circuits connected.

Auxiliary paths
***************

PA5/J2.13 (SPI1_SCK) receives MCU_CLK (28), derived from the crystal, separate from SPI2 SCK.
PA6/J2.15 (SPI1_MISO) shares MOSI (31) with PC3; continuity was verified on one board.

In transparent mode, MOSI controls modulation and MISO carries digitized reception, bypassing
framing and FIFO. SPI2 command ``0xdc`` takes effect when BSS/PC1 rises; the next SPI transaction
ends this mode. MCU_CLK is required for synchronous framing.

SPI1 as a slave can use PA5 as clock input and PA6 as data output, optionally using DMA.
Keep PA6 as an input for SPI2; release PC3 before driving PA6. SPI1 remains disabled here.
Current NFC firmware drives PC3 as a GPIO and leaves PA5/PA6/PA7 as inputs without pulls.

Usage
*****

Build for ``hydrabus`` with ``--shield hydranfc_v2``, ``CONFIG_SPI`` and ``CONFIG_GPIO``.
The :dtcompatible:`st,st25r3916` node is ``st25r3916_hydranfc_v2``. Controls use lowercase markings
with the ``_hydranfc_v2`` suffix. Enable ``CONFIG_LED_GPIO``/``CONFIG_LED`` for LEDs and
``CONFIG_INPUT_GPIO_KEYS``/``CONFIG_INPUT`` for buttons.

References
**********

* `HydraNFC v2 specifications <https://hydrabus.com/hydranfc-shield-v2-specifications/>`_
* `Manufacturer firmware and pin definitions <https://github.com/hydrabus/hydrafw_hydranfc_shield_v2/tree/24c714fecdb0840e9c51a26bbd03bcde3858a70c/src/hydranfc_v2>`_
* `ST25R3916 datasheet <https://www.st.com/resource/en/datasheet/st25r3916.pdf>`_
* `STM32F405 datasheet (SPI and alternate functions) <https://www.st.com/resource/en/datasheet/stm32f405rg.pdf>`_
