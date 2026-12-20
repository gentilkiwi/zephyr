.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _x_nucleo_nfc05a1:

X-NUCLEO-NFC05A1
################

Overview
********

The `X-NUCLEO-NFC05A1`_ is an Arduino UNO R3 expansion board with an
ST25R3911B NFC transceiver, a 13.56 MHz PCB antenna and six host-controlled
LEDs. This definition describes the default SPI wiring; it adds no NFC driver.

.. figure:: images/x_nucleo_nfc05a1.webp
   :align: center
   :width: 240px
   :alt: STMicroelectronics X-NUCLEO-NFC05A1 NFC expansion board

   X-NUCLEO-NFC05A1 (image courtesy of STMicroelectronics, `UM2252`_).

Connections
***********

Connections follow UM2252 Rev 2, Figures 3 and 4.
Supply 5 V on CN6.5 and 3.3 V on CN6.4; logic levels are 3.3 V.
IOREF (CN6.2) is tied to 3V3: use a host with 3.3 V IOREF.
Ground is on CN5.7 and CN6.6/.7. The power LED indicates the 3.3 V rail.

Y200 is a 27.12 MHz crystal, recorded by ``clock-frequency`` in the overlay.
The chip also supports 13.56 MHz crystals on other boards.

.. list-table:: Default Arduino connections
   :header-rows: 1
   :widths: 25 30 45

   * - Arduino / header
     - Destination
     - Function
   * - D13 / CN5.6
     - U200.31 SCLK
     - SPI clock, host output
   * - D12 / CN5.5
     - U200.29 MISO
     - MISO, host input
   * - D11 / CN5.4
     - U200.30 MOSI
     - MOSI, host output
   * - D10 / CN5.3
     - U200.32 /SS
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
   * - D5 / CN9.6
     - LED104
     - Active-high indicator
   * - D4 / CN9.5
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
     - Default
     - Alternative
   * - SCK
     - D13, J100 closed
     - D3, J104 open
   * - CS
     - D10, J101 closed
     - D9 via J102 or D8 via J103, both open

Open the original link before closing an alternative: otherwise two host
pins are connected together. Moving SCK also requires changing the host SPI
pin configuration; moving CS requires changing ``cs-gpios``.

P200/P201 are optional capacitive-sensor connections to CSO/CSI; they are
not Arduino GPIOs. The antenna trim pins remain within the matching network.
J201 bypasses the RF regulator and is open by default; leave it open unless
the supply configuration is deliberately changed according to the datasheet.
There is no reset input or user button on this shield.

Configuration
*************

The host must provide ``arduino_header`` and ``arduino_spi``, with
SCK/MISO/MOSI routed to D13/D12/D11 by its SPI pin configuration. The overlay
selects CS on D10 and SPI mode 1 at up to 4 MHz. Use 8-bit words, MSB first.
CS setup/hold times are 25/300 ns; keep CS inactive for at least 100 ns
between transactions, as specified in the `ST25R3911B datasheet`_.

Enable :kconfig:option:`CONFIG_SPI` and :kconfig:option:`CONFIG_GPIO`, then build with:

.. zephyr-app-commands::
   :app: path/to/your_app
   :board: your_board
   :shield: x_nucleo_nfc05a1
   :goals: build

Use ``SPI_DT_SPEC_GET`` and ``GPIO_DT_SPEC_GET`` with
``DT_NODELABEL(st25r3911b_x_nucleo_nfc05a1)`` to access the
:dtcompatible:`st,st25r3911b` connections. ``DEVICE_DT_GET`` on this node
requires an NFC driver. The application must initialize the control GPIOs
and implement the chip's startup sequence and communication.

Enable :kconfig:option:`CONFIG_LED` for the ``x_nucleo_nfc05a1_leds`` device,
or disable that group when managing its pins directly. Individual nodes are
``led1_x_nucleo_nfc05a1`` through ``led6_x_nucleo_nfc05a1``. Check for
host functions sharing header pins (such as an onboard LED on D13/SCK)
before enabling their drivers.

References
**********

* `X-NUCLEO-NFC05A1`_ product page
* `UM2252`_ user manual
* `Bill of materials`_
* `ST25R3911B datasheet`_

.. _X-NUCLEO-NFC05A1:
   https://www.st.com/en/evaluation-tools/x-nucleo-nfc05a1.html

.. _UM2252:
   https://www.st.com/resource/en/user_manual/um2252-getting-started-with-the-xnucleonfc05a1-nfc-card-reader-expansion-board-based-on-st25r3911b-for-stm32-nucleo-stmicroelectronics.pdf

.. _ST25R3911B datasheet:
   https://www.st.com/resource/en/datasheet/st25r3911b.pdf

.. _Bill of materials:
   https://www.st.com/resource/en/bill_of_materials/x-nucleo-nfc05a1_bom.pdf
