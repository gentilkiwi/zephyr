.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _gentilkiwi_st25tb_kameleon_shield:

gentilkiwi ST25TB kameleon for HydraBus
#######################################

ST25TB kameleon V0.1, designed by Benjamin DELPY (gentilkiwi), is a :zephyr:board:`hydrabus` shield
derived from Benjamin Vernoux's HydraNFC v1. It has a TRF7970A, a 13.56 MHz PCB antenna, 16 LEDs
and one button. This is the HydraBus version, separate from the MSP430 board.

.. figure:: st25tb_kameleon.webp
   :alt: ST25TB kameleon for HydraBus, PCB top view
   :width: 280px
   :align: center

   V0.1 PCB layout (Benjamin DELPY).

This hardware definition follows the September 4, 2024 schematic and PCB connectivity export.
NFC support is application-provided.

Connections
***********

VIN uses VUSB, VDD_I/O uses 3.3 V, the crystal is 13.56 MHz, and EN2 is grounded.
Tables and ``HYDRABUS_Jx()`` macros use :dtcompatible:`bvernoux,hydrabus-header` numbering.
The shield's CAD reverses each pair: HydraBus pins 1/2 mate with shield pins 2/1, and so on.

.. csv-table:: Transceiver connections (TRF7970A RHB pin numbers)
   :header: "Signal (chip pin)", "HydraBus header", "MCU", "Function"
   :widths: 27, 16, 10, 47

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
timing. The overlay performs no initialization. Optional signals remain connected: keep
transceiver outputs as host inputs and release MOD/ASK/OOK before selecting their output
functions. Coordinate direction and pin mux changes. PA5/PA7 can serve as SPI1 slave SCK/MOSI;
PA6 is loaded by LED15.

.. csv-table:: User controls (active high)
   :header: "Control", "Color / marking", "HydraBus header", "MCU"
   :widths: 17, 40, 25, 18

   "LED0", "Blue / 0", "J3.15", "PC6"
   "LED1", "Blue / 1", "J3.8", "PC13"
   "LED2", "Blue / 2", "J1.1", "PB0"
   "LED3", "Blue / 3", "J1.6", "PB9"
   "LED4", "Blue / 4", "J1.5", "PB2"
   "LED5", "Blue / 5", "J1.8", "PB8"
   "LED6", "Blue / 6", "J2.4", "PA15"
   "LED7", "Blue / 7", "J2.14", "PA10"
   "LED8", "White / EMU", "J1.9", "PB4"
   "LED9", "White / WRITE", "J1.11", "PB5"
   "LED10", "White / DETECT", "J1.12", "PB6"
   "LED11", "White / LEARN", "J1.7", "PB3"
   "LED12", "White / ?", "J3.17", "PC7"
   "LED13", "Red", "J2.18", "PA8"
   "LED14", "Green", "J2.16", "PA9"
   "LED15", "Blue", "J2.15", "PA6"
   "K1", "User button", "J1.10", "PB7"

LED resistors are 4.7 kOhm; K1 has a 47 kOhm pull-down. Use K1 without internal pulls.
LED markings refer to the original application; their use is application-defined.

The shield occupies the default SPI1, I2C1, USART1, USART2 and CAN1 routes. PB2 is also BOOT1;
PB3/PB4/PA15 overlap JTAG/SWO. Disable conflicting peripherals; disabling LED nodes leaves their
loads connected. USB, microSD, SWD and the HydraBus user LED/button remain available.

Usage
*****

Build for ``hydrabus`` with ``--shield gentilkiwi_st25tb_kameleon``, ``CONFIG_SPI`` and
``CONFIG_GPIO``. The :dtcompatible:`ti,trf7970a` node is ``trf7970a_gentilkiwi_st25tb_kameleon``.
Controls use lowercase control names with the ``_gentilkiwi_st25tb_kameleon`` suffix. Enable
``CONFIG_LED_GPIO``/``CONFIG_LED`` for LEDs and ``CONFIG_INPUT_GPIO_KEYS``/``CONFIG_INPUT`` for K1.

References
**********

* `ST25TB kameleon HydraBus project <https://github.com/gentilkiwi/st25tb_kiemul/tree/main/stm32_hydrabus>`_
* `Original HydraNFC hardware <https://github.com/hydrabus/hydranfc/tree/master/hardware>`_
* `TRF7970A datasheet <https://www.ti.com/lit/ds/symlink/trf7970a.pdf>`_
