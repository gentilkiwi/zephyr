.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _x_nucleo_nfc05a1:

X-NUCLEO-NFC05A1
################

The `X-NUCLEO-NFC05A1`_ Arduino UNO R3 shield has an ST25R3911B NFC
transceiver, a 13.56 MHz PCB antenna and six host-controlled LEDs.
This definition describes the default SPI wiring; no NFC driver is provided.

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

Y200 is the 27.12 MHz reference crystal, declared by ``clock-frequency``.

.. table:: Default Arduino connections

   ================  ============  ======================================
   Arduino / header  Destination   Function
   ================  ============  ======================================
   D13 / CN5.6       U200.31 SCLK  SPI clock, host output
   D12 / CN5.5       U200.29 MISO  MISO, host input
   D11 / CN5.4       U200.30 MOSI  MOSI, host output
   D10 / CN5.3       U200.32 /SS   Active-low chip select; idle high
   A0 / CN8.1        U200.27 IRQ   Active-high interrupt; host input only
   A1 / CN8.2        LED101        Active-high indicator
   A2 / CN8.3        LED102        Active-high indicator
   A3 / CN8.4        LED103        Active-high indicator
   D5 / CN9.6        LED104        Active-high indicator
   D4 / CN9.5        LED105        Active-high indicator
   D7 / CN9.8        LED106        Active-high indicator
   ================  ============  ======================================

Hardware options
****************

IRQ is optional for polling. Keep connected A0/IRQ and MISO as host inputs.
Unused LED pins may stay low or high impedance; disabling their devicetree
nodes does not disconnect the resistor/LED loads.

.. table:: Solder-link alternatives

   ======  ================  =====================================
   Signal  Default           Alternative
   ======  ================  =====================================
   SCK     D13, J100 closed  D3, J104 open
   CS      D10, J101 closed  D9 via J102 or D8 via J103, both open
   ======  ================  =====================================

Open the original link before closing an alternative to avoid tying host
pins together. Update the host SPI pin configuration for SCK, or ``cs-gpios`` for CS.

P200/P201 expose CSO/CSI for capacitive sensing, outside the Arduino headers.
Antenna trim pins stay within the matching network. J201 bypasses the RF regulator:
leave it open unless adapting the supply according to the datasheet.
There is no reset input or user button.

Configuration
*************

Provide ``arduino_header`` and ``arduino_spi`` with host pin configuration
SCK/MISO/MOSI = D13/D12/D11. The overlay sets CS on D10, SPI mode 1 and a
6 MHz limit at 3.3 V. Use 8-bit words, MSB first; reduce
``spi-max-frequency`` if required by the host or wiring. Minimum CS setup/hold:
25/300 ns; keep CS inactive for at least 100 ns between transactions
(see the `ST25R3911B datasheet`_).

Enable :kconfig:option:`CONFIG_SPI` and :kconfig:option:`CONFIG_GPIO`, then build with:

.. zephyr-app-commands::
   :app: path/to/your_app
   :board: your_board
   :shield: x_nucleo_nfc05a1
   :goals: build

Access :dtcompatible:`st,st25r3911b` through
``DT_NODELABEL(st25r3911b_x_nucleo_nfc05a1)`` with
``SPI_DT_SPEC_GET`` and ``GPIO_DT_SPEC_GET``. Implement GPIO initialization,
chip startup and communication in the application or a driver; ``DEVICE_DT_GET``
requires a driver.

Enable :kconfig:option:`CONFIG_LED` for ``x_nucleo_nfc05a1_leds``, or disable
this group to manage its pins directly. LED nodes run from
``led1_x_nucleo_nfc05a1`` to ``led6_x_nucleo_nfc05a1``. Check for shared
host functions before enabling drivers, such as an onboard LED on D13/SCK.

See `UM2252`_, `ST25R3911B datasheet`_, `Bill of materials`_.

.. _X-NUCLEO-NFC05A1: https://www.st.com/en/evaluation-tools/x-nucleo-nfc05a1.html
.. _UM2252: https://www.st.com/resource/en/user_manual/um2252-getting-started-with-the-xnucleonfc05a1-nfc-card-reader-expansion-board-based-on-st25r3911b-for-stm32-nucleo-stmicroelectronics.pdf
.. _ST25R3911B datasheet: https://www.st.com/resource/en/datasheet/st25r3911b.pdf
.. _Bill of materials: https://www.st.com/resource/en/bill_of_materials/x-nucleo-nfc05a1_bom.pdf
