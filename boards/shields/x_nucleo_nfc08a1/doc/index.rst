.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _x_nucleo_nfc08a1:

X-NUCLEO-NFC08A1
################

Overview
********

The `X-NUCLEO-NFC08A1`_ is an Arduino UNO R3 expansion board with an
ST25R3916B NFC transceiver, a 13.56 MHz PCB antenna and six host-controlled
LEDs. This definition describes the default SPI wiring; it adds no NFC driver.

.. figure:: images/x_nucleo_nfc08a1.webp
   :align: center
   :width: 240px
   :alt: STMicroelectronics X-NUCLEO-NFC08A1 NFC expansion board

   X-NUCLEO-NFC08A1 (image courtesy of STMicroelectronics, `UM3007`_).

Connections
***********

Connections follow UM3007 Rev 3, Figures 3 and 4.
Supply 5 V on CN6.5 and 3.3 V on CN6.4; logic levels are 3.3 V.
IOREF and the Arduino RESET pin are unconnected.
Ground is on CN5.7 and CN6.6/.7. The power LED indicates the 3.3 V rail.

.. list-table:: Default Arduino connections
   :header-rows: 1
   :widths: 25 30 45

   * - Arduino / header
     - Destination
     - Function
   * - D13 / CN5.6
     - U200.30 SCLK
     - SPI clock, host output
   * - D12 / CN5.5
     - U200.32 MISO
     - MISO, host input
   * - D11 / CN5.4
     - U200.31 MOSI
     - MOSI, host output
   * - D10 / CN5.3
     - U200.29 BSS
     - Active-low chip select; idle high
   * - A0 / CN8.1
     - U200.27 IRQ
     - Active-high interrupt; host input only
   * - A1 / CN8.2
     - LED101
     - Active-high indicator
   * - A2 / CN8.3
     - LED102
     - Active-high indicator
   * - A3 / CN8.4
     - LED103
     - Active-high indicator
   * - A4 / CN8.5
     - LED104
     - Active-high indicator
   * - A5 / CN8.6
     - LED105
     - Active-high indicator
   * - D7 / CN9.8
     - LED106
     - Active-high indicator

Hardware options
****************

IRQ is optional when polling interrupt registers; keep A0 and MISO as host
inputs while connected. Unused LED pins may stay low or high impedance;
disabling their devicetree nodes does not disconnect the resistor/LED loads.

.. list-table:: Solder-link alternatives
   :header-rows: 1
   :widths: 15 35 50

   * - Signal
     - Default closed link
     - Alternative open link
   * - IRQ
     - A0 / ST11
     - D9 / ST9
   * - CS
     - D10 / ST8
     - D8 / ST10 or D5 / ST15
   * - SCK
     - D13 / ST5
     - D3 / ST19
   * - LED102
     - A2 / ST14
     - D4 / ST17
   * - LED103
     - A3 / ST16
     - D2 / ST3
   * - LED106
     - D7 / ST1
     - D6 / ST13

Open the original link before closing an alternative to avoid connecting
two host outputs together. Update the corresponding GPIO property, or the
host SPI pin configuration when moving SCK.

I2C is a hardware option at address 0x50: remove R205 and fit R204 to pull
I2C_EN (pin 20) to VDD_D, then close ST2 (D15 to SCLK/SCL) and ST4 (D14 to
MISO/SDA). R116/R117 provide optional pull-up footprints. Open ST5/ST6 to
isolate D13/D12 from these shared nets; never run SPI and I2C on them together.
The SPI overlay does not enable this option. On hosts that connect A4/A5 to
SDA/SCL, isolate LED104/LED105 through ST18/ST20 before using that bus.

The antenna tuning pins stay within the matching network. MCU_CLK is not
connected to the Arduino headers. There is no reset input or user button.

Configuration
*************

The host must provide ``arduino_header`` and ``arduino_spi``, with
SCK/MISO/MOSI routed to D13/D12/D11 by its SPI pin configuration. The overlay
selects CS on D10 and SPI mode 1 at up to 4 MHz. Use 8-bit words, MSB first.
CS setup/hold times are 25/25 ns; keep CS inactive for at least 100 ns
between transactions, as specified in the `ST25R3916B datasheet`_.

Enable :kconfig:option:`CONFIG_SPI` and :kconfig:option:`CONFIG_GPIO`, then build with:

.. zephyr-app-commands::
   :app: path/to/your_app
   :board: your_board
   :shield: x_nucleo_nfc08a1
   :goals: build

Use ``SPI_DT_SPEC_GET`` and ``GPIO_DT_SPEC_GET`` with
``DT_NODELABEL(st25r3916b_x_nucleo_nfc08a1)`` to access the
:dtcompatible:`st,st25r3916b` connections. ``DEVICE_DT_GET`` on this node
requires an NFC driver. The application must initialize the control GPIOs
and implement the chip's startup sequence and communication.

Enable :kconfig:option:`CONFIG_LED` for the ``x_nucleo_nfc08a1_leds`` device,
or disable that group when managing its pins directly. Individual nodes are
``led1_x_nucleo_nfc08a1`` through ``led6_x_nucleo_nfc08a1``. Check for
host functions sharing header pins (such as an onboard LED on D13/SCK)
before enabling their drivers.

References
**********

* `X-NUCLEO-NFC08A1`_ product page
* `UM3007`_ user manual
* `Board schematic`_
* `ST25R3916B datasheet`_

.. _X-NUCLEO-NFC08A1:
   https://www.st.com/en/evaluation-tools/x-nucleo-nfc08a1.html

.. _UM3007:
   https://www.st.com/resource/en/user_manual/um3007-getting-started-with-the-nfc-card-reader-expansion-board-based-on-st25r3916b-for-stm32-and-stm8-nucleos-stmicroelectronics.pdf

.. _ST25R3916B datasheet:
   https://www.st.com/resource/en/datasheet/st25r3916b.pdf

.. _Board schematic:
   https://www.st.com/resource/en/schematic_pack/x-nucleo-nfc08a1-schematic.pdf
