.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _x_nucleo_nfc13a1:

X-NUCLEO-NFC13A1
################

Overview
********

The `X-NUCLEO-NFC13A1`_ is an Arduino UNO R3 expansion board with an
ST25R210 NFC transceiver, a 13.56 MHz PCB antenna and six host-controlled
LEDs. This definition describes the default SPI wiring; it adds no NFC driver.

.. figure:: images/x_nucleo_nfc13a1.webp
   :align: center
   :width: 240px
   :alt: STMicroelectronics X-NUCLEO-NFC13A1 NFC expansion board

   X-NUCLEO-NFC13A1 (image courtesy of STMicroelectronics, `UM3632`_).

Connections
***********

Connections follow XN$NFC13A1A schematic, 14 January 2026, sheets 3 and 4.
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
     - U200.28 SCLK
     - SPI clock, host output
   * - D12 / CN5.5
     - U200.2 MISO
     - MISO, host input
   * - D11 / CN5.4
     - U200.27 MOSI
     - MOSI, host output
   * - D10 / CN5.3
     - U200.26 BSS
     - Active-low chip select; idle high
   * - A0 / CN8.1
     - U200.1 IRQ
     - Active-high interrupt; host input only
   * - D8 / CN5.1
     - U200.25 RESET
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

.. note::

   UM3632 Rev 2 Tables 1/2 differ from the XN$NFC13A1A schematic. This
   definition follows schematic sheets 3/4: D8 is RESET, and LEDs 4--6 use
   D7/D6/D5. D14/D15 are optional test connections described below.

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

R13 is 1 kOhm. The schematic marks the X1 reset button NC; do not assume
it is fitted. If fitted, its R16 (10 kOhm) cannot raise RESET while D8 is
actively driven low through R13. Release D8 to high impedance or open ST8
to use the button. X1 is not an independent GPIO input.

Configuration
*************

The host must provide ``arduino_header`` and ``arduino_spi``, with
SCK/MISO/MOSI routed to D13/D12/D11 by its SPI pin configuration. The overlay
selects CS on D10 and SPI mode 1 at up to 4 MHz. Use 8-bit words, MSB first.
CS setup/hold times are 25/25 ns; keep CS inactive for at least 100 ns
between transactions, as specified in the `ST25R210 datasheet`_.

Enable :kconfig:option:`CONFIG_SPI` and :kconfig:option:`CONFIG_GPIO`, then build with:

.. zephyr-app-commands::
   :app: path/to/your_app
   :board: your_board
   :shield: x_nucleo_nfc13a1
   :goals: build

Use ``SPI_DT_SPEC_GET`` and ``GPIO_DT_SPEC_GET`` with
``DT_NODELABEL(st25r210_x_nucleo_nfc13a1)`` to access the
:dtcompatible:`st,st25r210` connections. ``DEVICE_DT_GET`` on this node
requires an NFC driver. The application must initialize the control GPIOs
and implement the chip's startup sequence and communication.

Enable :kconfig:option:`CONFIG_LED` for the ``x_nucleo_nfc13a1_leds`` device,
or disable that group when managing its pins directly. Individual nodes are
``led1_x_nucleo_nfc13a1`` through ``led6_x_nucleo_nfc13a1``. Check for
host functions sharing header pins (such as an onboard LED on D13/SCK)
before enabling their drivers.

References
**********

* `X-NUCLEO-NFC13A1`_ product page
* `UM3632`_ user manual
* `Board schematic`_
* `ST25R210 datasheet`_

.. _X-NUCLEO-NFC13A1:
   https://www.st.com/en/evaluation-tools/x-nucleo-nfc13a1.html

.. _UM3632:
   https://www.st.com/resource/en/user_manual/um3632-getting-started-with-the-nfc-card-reader-expansion-board-based-on-st25r210-for-stm32-and-stm8-nucleos-stmicroelectronics.pdf

.. _ST25R210 datasheet:
   https://www.st.com/resource/en/datasheet/st25r210.pdf

.. _Board schematic:
   https://www.st.com/resource/en/schematic_pack/x-nucleo-nfc13a1-schematic.pdf
