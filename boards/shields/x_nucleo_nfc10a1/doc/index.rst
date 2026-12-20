.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _x_nucleo_nfc10a1:

X-NUCLEO-NFC10A1
################

The `X-NUCLEO-NFC10A1`_ Arduino UNO R3 shield has an ST25R200 NFC
transceiver, a 13.56 MHz PCB antenna and six host-controlled LEDs.
This definition describes the default SPI wiring; no NFC driver is provided.

.. figure:: images/x_nucleo_nfc10a1.webp
   :align: center
   :width: 240px
   :alt: STMicroelectronics X-NUCLEO-NFC10A1 NFC expansion board

   X-NUCLEO-NFC10A1 (image courtesy of STMicroelectronics, `UM3414`_).

Connections
***********

Connections follow UM3414 Rev 2, Figures 3 and 4.
Supply 5 V on CN6.5 and 3.3 V on CN6.4; logic levels are 3.3 V.
IOREF and the Arduino RESET pin are unconnected.
Ground is on CN5.7 and CN6.6/.7. The power LED indicates the 3.3 V rail.

.. table:: Default Arduino connections

   ================  =============  ======================================
   Arduino / header  Destination    Function
   ================  =============  ======================================
   D13 / CN5.6       U200.24 SCLK   SPI clock, host output
   D12 / CN5.5       U200.2 MISO    MISO, host input
   D11 / CN5.4       U200.23 MOSI   MOSI, host output
   D10 / CN5.3       U200.22 BSS    Active-low chip select; idle high
   A0 / CN8.1        U200.1 IRQ     Active-high interrupt; host input only
   D8 / CN5.1        U200.21 RESET  Required host control; low to operate
   A1 / CN8.2        LED101         Active-high indicator
   A2 / CN8.3        LED102         Active-high indicator
   A3 / CN8.4        LED103         Active-high indicator
   D7 / CN9.8        LED104         Active-high indicator
   D6 / CN9.7        LED105         Active-high indicator
   D5 / CN9.6        LED106         Active-high indicator
   ================  =============  ======================================

Hardware options
****************

IRQ is optional for polling. Keep connected A0/IRQ and MISO as host inputs.
Unused LED pins may stay low or high impedance; disabling their devicetree
nodes does not disconnect the resistor/LED loads.

ST1--ST4 connect D13--D10 to SPI; ST6 and R108 connect D8 to RESET;
ST15 connects A0 to IRQ. LED101--LED103 use ST16--ST18, and LED104--LED106
use ST7--ST9. Open a signal's bridge to disconnect it. Other open header bridges
are spare pads, not predefined alternate routes.

**D8 control is required on the unmodified shield.** R211 and R212 are not
populated: absent R211 isolates the R210/C216 pull-down (330 kOhm/100 nF);
R212 is an optional ground strap. The host must establish a defined RESET level:
D8 low to operate, high to reset. Allow the datasheet boot time after power-up
or reset release before SPI access.

To omit host reset control, isolate D8 (open ST6 or remove R108) and bias RESET,
for example with R212 to ground. Never drive D8 high against that strap.
Fitting R211 connects the pull-down and optional S200 button; fit S200 if absent.
For button operation, leave D8 high impedance or disconnected and R212 absent.

TAD1/TAD2 are test connections at P201/P200, not Arduino signals. No I2C or
UART header interface is provided.

Configuration
*************

Provide ``arduino_header`` and ``arduino_spi`` with host pin configuration
SCK/MISO/MOSI = D13/D12/D11. The overlay sets CS on D10, SPI mode 1 and a
10 MHz limit at 3.3 V. Use 8-bit words, MSB first; reduce
``spi-max-frequency`` if required by the host or wiring. Minimum CS setup/hold:
25/25 ns; keep CS inactive for at least 100 ns between transactions
(see the `ST25R200 datasheet`_).

Enable :kconfig:option:`CONFIG_SPI` and :kconfig:option:`CONFIG_GPIO`, then build with:

.. zephyr-app-commands::
   :app: path/to/your_app
   :board: your_board
   :shield: x_nucleo_nfc10a1
   :goals: build

Access :dtcompatible:`st,st25r200` through
``DT_NODELABEL(st25r200_x_nucleo_nfc10a1)`` with
``SPI_DT_SPEC_GET`` and ``GPIO_DT_SPEC_GET``. Implement GPIO initialization,
chip startup and communication in the application or a driver; ``DEVICE_DT_GET``
requires a driver.

Enable :kconfig:option:`CONFIG_LED` for ``x_nucleo_nfc10a1_leds``, or disable
this group to manage its pins directly. LED nodes run from
``led1_x_nucleo_nfc10a1`` to ``led6_x_nucleo_nfc10a1``. Check for shared
host functions before enabling drivers, such as an onboard LED on D13/SCK.

See `UM3414`_, `ST25R200 datasheet`_, `Board schematic`_, `Bill of materials`_.

.. _X-NUCLEO-NFC10A1: https://www.st.com/en/evaluation-tools/x-nucleo-nfc10a1.html
.. _UM3414: https://www.st.com/resource/en/user_manual/um3414-getting-started-with-the-nfc-card-reader-expansion-board-based-on-st25r200-for-stm32-nucleos-stmicroelectronics.pdf
.. _ST25R200 datasheet: https://www.st.com/resource/en/datasheet/st25r200.pdf
.. _Board schematic: https://www.st.com/resource/en/schematic_pack/x-nucleo-nfc10a1-schematic.pdf
.. _Bill of materials: https://www.st.com/resource/en/bill_of_materials/x-nucleo-nfc10a1-bom.pdf
