.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _x_nucleo_nfc09a1:

X-NUCLEO-NFC09A1
################

Overview
********

The `X-NUCLEO-NFC09A1`_ is an Arduino UNO R3 expansion board with an
ST25R100 NFC transceiver, a 13.56 MHz PCB antenna and six host-controlled
LEDs. This definition describes the default SPI wiring; it adds no NFC driver.

.. figure:: images/x_nucleo_nfc09a1.webp
   :align: center
   :width: 240px
   :alt: STMicroelectronics X-NUCLEO-NFC09A1 NFC expansion board

   X-NUCLEO-NFC09A1 (image courtesy of STMicroelectronics, `UM3091`_).

Connections
***********

Connections follow UM3091 Rev 3, Figures 3 and 4.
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
     - U200.24 SCLK
     - SPI clock, host output
   * - D12 / CN5.5
     - U200.2 MISO
     - MISO, host input
   * - D11 / CN5.4
     - U200.23 MOSI
     - MOSI, host output
   * - D10 / CN5.3
     - U200.22 BSS
     - Active-low chip select; idle high
   * - A0 / CN8.1
     - U200.1 IRQ
     - Active-high interrupt; host input only
   * - D8 / CN5.1
     - U200.21 RESET
     - Required host control; low to operate
   * - A1 / CN8.2
     - LED101
     - Active-high indicator
   * - A2 / CN8.3
     - LED102
     - Active-high indicator
   * - A3 / CN8.4
     - LED103
     - Active-high indicator
   * - D7 / CN9.8
     - LED104
     - Active-high indicator
   * - D6 / CN9.7
     - LED105
     - Active-high indicator
   * - D5 / CN9.6
     - LED106
     - Active-high indicator

Hardware options
****************

IRQ is optional when polling interrupt registers; keep A0 and MISO as host
inputs while connected. Unused LED pins may stay low or high impedance;
disabling their devicetree nodes does not disconnect the resistor/LED loads.

ST1--ST4 connect D13--D10 to SPI; ST6 and R108 connect D8 to RESET;
ST15 connects A0 to IRQ. LED101--LED103 use ST16--ST18, and LED104--LED106
use ST7--ST9. Open the appropriate bridge to disconnect a signal. The other
open header bridges are spare pads, not predefined alternate signal routes.

**D8 control is required on the unmodified shield.** R211 and R212 are not
populated: R211 isolates RESET from the R210/C216 pull-down network
(330 kOhm/100 nF), while R212 is an optional ground strap. The host must
establish a defined RESET level and hold D8 low to operate; high asserts
reset. After power-up or reset release, allow the datasheet boot time before
accessing SPI.

To omit host reset control, isolate D8 (open ST6 or remove R108) and provide
a hardware bias, for example R212 to ground. Never drive D8 high against
that strap. Fitting R211 instead connects the pull-down and optional S200
button circuit; fit S200 if absent. For button operation, leave D8 high
impedance or disconnected and R212 absent.

TAD1/TAD2 are test connections at P201/P200, not Arduino signals. No I2C or
UART header interface is provided.

Configuration
*************

The host must provide ``arduino_header`` and ``arduino_spi``, with
SCK/MISO/MOSI routed to D13/D12/D11 by its SPI pin configuration. The overlay
selects CS on D10 and SPI mode 1 at up to 4 MHz. Use 8-bit words, MSB first.
CS setup/hold times are 25/25 ns; keep CS inactive for at least 100 ns
between transactions, as specified in the `ST25R100 datasheet`_.

Enable :kconfig:option:`CONFIG_SPI` and :kconfig:option:`CONFIG_GPIO`, then build with:

.. zephyr-app-commands::
   :app: path/to/your_app
   :board: your_board
   :shield: x_nucleo_nfc09a1
   :goals: build

Use ``SPI_DT_SPEC_GET`` and ``GPIO_DT_SPEC_GET`` with
``DT_NODELABEL(st25r100_x_nucleo_nfc09a1)`` to access the
:dtcompatible:`st,st25r100` connections. ``DEVICE_DT_GET`` on this node
requires an NFC driver. The application must initialize the control GPIOs
and implement the chip's startup sequence and communication.

Enable :kconfig:option:`CONFIG_LED` for the ``x_nucleo_nfc09a1_leds`` device,
or disable that group when managing its pins directly. Individual nodes are
``led1_x_nucleo_nfc09a1`` through ``led6_x_nucleo_nfc09a1``. Check for
host functions sharing header pins (such as an onboard LED on D13/SCK)
before enabling their drivers.

References
**********

* `X-NUCLEO-NFC09A1`_ product page
* `UM3091`_ user manual
* `Board schematic`_
* `Bill of materials`_
* `ST25R100 datasheet`_

.. _X-NUCLEO-NFC09A1:
   https://www.st.com/en/evaluation-tools/x-nucleo-nfc09a1.html

.. _UM3091:
   https://www.st.com/resource/en/user_manual/um3091-getting-started-with-the-nfc-card-reader-expansion-board-based-on-st25r100-for-stm32-nucleos-stmicroelectronics.pdf

.. _ST25R100 datasheet:
   https://www.st.com/resource/en/datasheet/st25r100.pdf

.. _Board schematic:
   https://www.st.com/resource/en/schematic_pack/x-nucleo-nfc09a1-schematic.pdf

.. _Bill of materials:
   https://www.st.com/resource/en/bill_of_materials/x-nucleo-nfc09a1-bom.pdf
