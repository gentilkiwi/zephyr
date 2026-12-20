.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _x_nucleo_nfc12a1:

X-NUCLEO-NFC12A1
################

Overview
********

The `X-NUCLEO-NFC12A1`_ is an Arduino UNO R3 expansion board with an
ST25R300 NFC transceiver, a 13.56 MHz PCB antenna and six host-controlled
LEDs. This definition describes the default SPI wiring; it adds no NFC driver.

.. figure:: images/x_nucleo_nfc12a1.webp
   :align: center
   :width: 240px
   :alt: STMicroelectronics X-NUCLEO-NFC12A1 NFC expansion board

   X-NUCLEO-NFC12A1 (image courtesy of STMicroelectronics, `UM3506`_).

Connections
***********

Connections follow UM3506 Rev 4, Figures 3 and 4.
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
     - U1.32 SCLK
     - SPI clock, host output
   * - D12 / CN5.5
     - U1.2 MISO
     - MISO, host input
   * - D11 / CN5.4
     - U1.31 MOSI
     - MOSI, host output
   * - D10 / CN5.3
     - U1.30 BSS
     - Active-low chip select; idle high
   * - A0 / CN8.1
     - U1.1 IRQ
     - Active-high interrupt; host input only
   * - D8 / CN5.1
     - U1.29 RESET
     - Optional host reset; active high
   * - A1 / CN8.2
     - LED1
     - Active-high indicator
   * - A2 / CN8.3
     - LED2
     - Active-high indicator
   * - A3 / CN8.4
     - LED3
     - Active-high indicator
   * - D7 / CN9.8
     - LED4
     - Active-high indicator
   * - D6 / CN9.7
     - LED5
     - Active-high indicator
   * - D5 / CN9.6
     - LED6
     - Active-high indicator

Hardware options
****************

IRQ is optional when polling interrupt registers; keep A0 and MISO as host
inputs while connected. Unused LED pins may stay low or high impedance;
disabling their devicetree nodes does not disconnect the resistor/LED loads.

ST3--ST6 connect D13--D10 to SPI, ST8 connects D8 to RESET, and ST10
connects A0 to IRQ. The six LED links are ST12/ST14/ST16/ST9/ST11/ST13.
The open bridges at D9, D4, A4 and A5 are spare pads, not fixed remappings.

D14 reaches TAD1 through ST2/R14 and D15 reaches TAD2 through ST1/R15.
The schematic marks R14/R15 **NC (not populated)**. These are analog/digital
test connections, not I2C. Check the fitted links before reusing D14/D15;
open ST2/ST1 to ensure isolation. If connected for measurement, keep the
host pins high impedance unless the selected test function permits driving.

RESET has a directly connected 330 kOhm pull-down (R17) and 100 nF capacitor
(C2), so D8 may remain high impedance. Open ST8 before reusing D8 for another
function. Reset pulses must meet the datasheet timing **at the chip pin**,
after charging C2 through R13; the boot delay starts after RESET falls low.

R13 is 18 kOhm, making the reset edge take milliseconds rather than
microseconds. X1 asserts RESET through R16 (1 kOhm); it resets the transceiver
directly and is not an independent GPIO button.

The Rev 2 bill of materials lists R14/R15 without the schematic's NC marking.
Their absence must therefore be checked on the actual board.

Configuration
*************

The host must provide ``arduino_header`` and ``arduino_spi``, with
SCK/MISO/MOSI routed to D13/D12/D11 by its SPI pin configuration. The overlay
selects CS on D10 and SPI mode 1 at up to 4 MHz. Use 8-bit words, MSB first.
CS setup/hold times are 25/25 ns; keep CS inactive for at least 100 ns
between transactions, as specified in the `ST25R300 datasheet`_.

Enable :kconfig:option:`CONFIG_SPI` and :kconfig:option:`CONFIG_GPIO`, then build with:

.. zephyr-app-commands::
   :app: path/to/your_app
   :board: your_board
   :shield: x_nucleo_nfc12a1
   :goals: build

Use ``SPI_DT_SPEC_GET`` and ``GPIO_DT_SPEC_GET`` with
``DT_NODELABEL(st25r300_x_nucleo_nfc12a1)`` to access the
:dtcompatible:`st,st25r300` connections. ``DEVICE_DT_GET`` on this node
requires an NFC driver. The application must initialize the control GPIOs
and implement the chip's startup sequence and communication.

Enable :kconfig:option:`CONFIG_LED` for the ``x_nucleo_nfc12a1_leds`` device,
or disable that group when managing its pins directly. Individual nodes are
``led1_x_nucleo_nfc12a1`` through ``led6_x_nucleo_nfc12a1``. Check for
host functions sharing header pins (such as an onboard LED on D13/SCK)
before enabling their drivers.

References
**********

* `X-NUCLEO-NFC12A1`_ product page
* `UM3506`_ user manual
* `Board schematic`_
* `Bill of materials`_
* `ST25R300 datasheet`_

.. _X-NUCLEO-NFC12A1:
   https://www.st.com/en/evaluation-tools/x-nucleo-nfc12a1.html

.. _UM3506:
   https://www.st.com/resource/en/user_manual/um3506-getting-started-with-the-nfc-card-reader-expansion-board-based-on-st25r300-for-stm32-and-stm8-nucleos-stmicroelectronics.pdf

.. _ST25R300 datasheet:
   https://www.st.com/resource/en/datasheet/st25r300.pdf

.. _Board schematic:
   https://www.st.com/resource/en/schematic_pack/x-nucleo-nfc12a1-schematic.pdf

.. _Bill of materials:
   https://www.st.com/resource/en/bill_of_materials/x-nucleo-nfc12a1-bom.pdf
