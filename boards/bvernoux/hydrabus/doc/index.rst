.. SPDX-FileCopyrightText: Copyright (c) 2026 Benjamin DELPY
.. SPDX-License-Identifier: Apache-2.0

.. zephyr:board:: hydrabus

Overview
********

Designed by `Benjamin Vernoux`_, HydraBus is an STM32F405RGT6 development
board with two native USB ports, a microSD socket and three expansion headers.
The Cortex-M4F runs at 168 MHz from an 8 MHz crystal. It has 1 MiB flash,
128 KiB SRAM, 64 KiB CCM RAM and
4 KiB backup SRAM. See the `HydraBus specifications`_ and `hardware sources`_.

The `manufacturer photograph`_ shows revision 1.5.
See :ref:`hydrabus-revisions` for the supported PCB revisions and their differences.

Hardware
********

.. zephyr:board-supported-hw::

Onboard connections
===================

.. list-table::
   :header-rows: 1
   :widths: 22 28 50

   * - Peripheral
     - MCU signals
     - Connection
   * - User LED
     - PA4, active high
     - ULED through JMP_ULED and a series resistor.
   * - User button
     - PA0, active high
     - UBTN through JMP_UBTN; external pull-down.
   * - USB1
     - PA11 D-, PA12 D+
     - OTG FS, ``zephyr_udc0``; default USB CDC ACM serial backend.
   * - USB2
     - PB14 D-, PB15 D+; PB13 VBUS
     - OTG HS with its internal **full-speed** PHY, ``zephyr_udc1``.
   * - microSD (J4)
     - PC8/PC9/PC10/PC11 D0/D1/D2/D3; PC12 CLK; PD2 CMD
     - 4-bit SDIO, disk ``SD``; no connected card-detect signal.
   * - Debug (J5)
     - PA14 SWCLK, PA13 SWDIO, NRST
     - Contacts 1--6: 3V3, SWCLK, GND, SWDIO, NRST, NC.
   * - RTC
     - Internal LSI; optional LSE on PC14/PC15
     - LSI is selected because the 32.768 kHz crystal is optional.
   * - Power and reset
     - 5 V VUSB, regulated 3.3 V, NRST
     - USB/PWR LEDs are supply indicators. RESET pulls NRST low.

Both USB ports operate at 12 Mbit/s; no external high-speed PHY is fitted.
USB1 has no MCU VBUS-sense or ID connection. USB2 ID reaches PB12 on revisions
1.1--1.4; PB12 is unconnected on revision 1.5. The port describes USB device
operation. The two USB VBUS inputs and the header VUSB contacts share the same
unprotected 5 V rail: use one power source. Revision 1.5 has separate 5.1 kohm
CC pull-downs on each USB-C port and no role or power-switch controller.

SDIO uses the STM32 disk driver (``CONFIG_DISK_ACCESS``), not the newer SDHC API
which does not support this STM32F4 controller. Its default clock is 24 MHz
(48 MHz divided by two). R13 pulls CMD and
D0--D2 up to 3.3 V; D3 has no board pull-up. The supplied STM32 pinctrl enables
the SD data/CMD pull-ups. VBAT is tied to 3.3 V, so RTC and backup SRAM do not
survive removal of board power without a hardware modification.

Expansion connector
===================

.. figure:: img/hydrabus_pinout.webp
   :alt: HydraBus revision 1.5 GPIOs and HydraFW pin assignments
   :target: https://hydrabus.com/wp-content/uploads/2024/01/HydraBus_1_0_HydraFW_Default_PinAssignment_A4.pdf

   Official HydraBus revision 1.5 pinout (click for PDF). Function labels
   show HydraFW assignments; Zephyr's routes are listed below.

``hydrabus_header`` implements :dtcompatible:`bvernoux,hydrabus-header` for all 43 GPIOs.
Its numbering follows the **complete** J1 (2x7), J2 and J3 (2x10) rows, including
power contacts. The board CAD numbers only the central signal headers; add
two to its J2/J3 signal-pad numbers to obtain the connector numbers below.

.. figure:: img/hydrabus_connectors.svg
   :name: hydrabus-connector-layout
   :alt: HydraBus top view: numbered contacts, MCU signals, USB, buttons, LEDs, microSD and SWD

   Complete connector numbering and onboard wiring. Italic bus labels are
   application-selectable routes; the microSD socket is on the underside.

Power, ground and BOOT0 have no GPIO mapping. Use the ``HYDRABUS_J1(pin)``,
``HYDRABUS_J2(pin)`` and ``HYDRABUS_J3(pin)`` macros from
:file:`include/zephyr/dt-bindings/gpio/hydrabus-header.h`.

These bus routes are declared in :file:`hydrabus.dts` and disabled until an
application or shield enables them:

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Node
     - Signals (complete connector contacts)
   * - ``spi1``
     - SCK PB3 (J1.7), MISO PB4 (J1.9), MOSI PB5 (J1.11)
   * - ``hydrabus_spi`` / ``spi2``
     - SCK PB10 (J1.4), MISO PC2 (J3.7), MOSI PC3 (J3.9)
   * - ``hydrabus_i2c`` / ``i2c1``
     - SCL PB6 (J1.12), SDA PB7 (J1.10); external pull-ups required
   * - ``hydrabus_serial`` / ``usart1``
     - TX PA9 (J2.16), RX PA10 (J2.14)
   * - ``usart2``
     - TX PA2 (J2.7), RX PA3 (J2.9)
   * - ``can1``
     - RX PB8 (J1.8), TX PB9 (J1.6); external CAN transceiver required

For example, enabling SPI2 and selecting PC1 as an active-low chip select uses:

.. code-block:: devicetree

   #include <zephyr/dt-bindings/gpio/hydrabus-header.h>

   &hydrabus_spi {
       status = "okay";
       cs-gpios = <&hydrabus_header HYDRABUS_J3(5) GPIO_ACTIVE_LOW>;
   };

GPIO mapping does not select alternate functions: the bus node's ``pinctrl-0``
sets SCK, MISO and MOSI. Other routes, ADC channels, DAC outputs and timer/PWM
channels are available through the STM32 SoC and pinctrl definitions; select
the needed pins in an application overlay. See the manufacturer's
`pin-function table`_. The ADC common clock is configured at 21 MHz.

Shared pins
-----------

* Open JMP_ULED or JMP_UBTN and disable the corresponding devicetree child
  before reusing PA4 or PA0. Since revision 1.2, closed JMP_UBTN also connects
  PA0 to BOOT0: an external level at reset can change the boot mode.
* USB1 shares PA11/PA12 with J2. Before reusing them, set
  ``CONFIG_BOARD_SERIAL_BACKEND_CDC_ACM=n``, disable ``board_cdc_acm_uart`` and
  ``usbotg_fs``, and disconnect USB1. Select another console backend if needed.
* SDIO shares PC8--PC12 and PD2 with J2/J3. Disable ``sdmmc1`` and remove the
  card before using those pins for another bus. The board pull-ups remain.
* PC14/PC15 are free only when the optional LSE crystal/capacitors are absent.
  PB3/PB4 also serve SWO/JTAG; SWD itself uses the separate J5 signals.
* PB2 is BOOT1 and has a 10 kohm pull-down from revision 1.2 onward. BOOT0 is
  a boot input, not a GPIO. Keep boot straps appropriate during reset.
* PA4/PA5 accept **3.3 V only**. All analog inputs must stay within the
  analog supply range, even when the pin is 5 V tolerant in digital mode.

.. _hydrabus-revisions:

Board revision history
**********************

HydraBus **1.0** is the board version; the numbers below are PCB revisions.
The target ``hydrabus`` covers their STM32F405 assemblies with one devicetree.
Revision links lead to the manufacturer's hardware files and change notes.

.. list-table::
   :header-rows: 1
   :widths: 15 85

   * - Revision
     - Relevant differences
   * - `1.1 <rev1.1_>`_
     - BOOT0 has a 2.2 kohm pull-down; UBTN does not drive it. PB2 has no board pull-down.
   * - `1.2 <rev1.2_>`_
     - GPIO labels on both PCB sides; UBTN/BOOT0 boot arrangement and PB2 10 kohm pull-down added.
   * - `1.2+ <rev1.2plus_>`_
     - MicroSD supply decoupling added (1 µF and 100 nF); minor routing cleanup.
   * - `1.3 <rev1.3_>`_
     - More robust Micro-USB connectors; unchanged MCU routing.
   * - `1.4 <rev1.4_>`_
     - Migration from Eagle to KiCad; 8 MHz SMD crystal and 18 pF load capacitors
       to address ROM USB DFU issues. Updated decoupling and component footprints.
   * - `1.5 <rev1.5_>`_
     - USB-C replaces Micro-USB, with new ESD protection; USB2 ID/PB12 is no longer connected.

Programming and debugging
*************************

.. zephyr:board-supported-runners::

USB DFU uses the STM32 ROM bootloader on **USB1** (VID:PID ``0483:df11``).
On revision 1.2 or later, close JMP_UBTN, hold UBTN, press and release RESET,
wait one second, then release UBTN. On revision 1.1, strap BOOT0 to 3.3 V
and PB2 to GND before resetting. Remove the BOOT0 strap after programming.

Build and flash an application, for example:

.. zephyr-app-commands::
   :zephyr-app: samples/hello_world
   :board: hydrabus
   :goals: build flash

Press RESET afterward to start the application. Its default serial backend
enumerates as USB CDC ACM on USB1; there is no USB-to-UART bridge.

For SWD, connect an external ST-LINK or J-Link to J5 and use
``west flash --runner stm32cubeprogrammer`` or ``west debug --runner jlink``.

.. _HydraBus specifications: https://hydrabus.com/hydrabus-1-0-hw-detailed/
.. _Benjamin Vernoux: https://github.com/bvernoux
.. _hardware sources: https://github.com/hydrabus/hydrabus/tree/master/hardware
.. _manufacturer photograph: https://hydrabus.github.io/hydrafw/HydraBus_V1_0_Rev1-5_Top_Bottom.jpg
.. _pin-function table: https://github.com/hydrabus/hydrabus/blob/master/hardware/HydraBus_1_0_pins.pdf
.. _rev1.1: https://github.com/hydrabus/hydrabus/tree/master/hardware/HydraBus_1_0_Rev1_1
.. _rev1.2: https://github.com/hydrabus/hydrabus/tree/master/hardware/HydraBus_1_0_Rev1_2
.. _rev1.2plus: https://github.com/hydrabus/hydrabus/tree/master/hardware/HydraBus_1_0_Rev1_2plus
.. _rev1.3: https://github.com/hydrabus/hydrabus/tree/master/hardware/HydraBus_1_0_Rev1_3
.. _rev1.4: https://github.com/hydrabus/hydrabus/tree/master/hardware/HydraBus_1_0_Rev1_4_Kicad
.. _rev1.5: https://github.com/hydrabus/hydrabus/tree/master/hardware/HydraBus_1_0_Rev1_5_Kicad
