.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _x_nucleo_nfc03a1:

X-NUCLEO-NFC03A1
################

Overview
********

The `X-NUCLEO-NFC03A1`_ is an Arduino UNO R3 expansion board with a
CR95HF/ST25R95 NFC transceiver, a PCB antenna and four general-purpose LEDs.
This shield definition uses the ST25R95 SPI interface. Board schematics and
connections are documented in `UM2479`_ and `UM1799`_. No NFC driver is provided.

.. figure:: images/x_nucleo_nfc03a1.jpg
   :align: center
   :width: 240px
   :alt: STMicroelectronics X-NUCLEO-NFC03A1 NFC expansion board

   X-NUCLEO-NFC03A1 (image courtesy of STMicroelectronics, `UM2479`_).

Connections
***********

The shield uses 3.3 V power and logic. CN6 pin 2 (IOREF) is tied to CN6 pin 4
(3V3); use a host with 3.3 V IOREF. Connections follow UM2479, Tables 1 and 2
and Figures 4 through 6. Its CN5/CN6/CN8/CN9 connector names correspond to
CN1/CN2/CN3/CN4 on the MB1171-D silkscreen. U1 uses the VFQFPN32 package.

.. list-table:: Arduino UNO R3 connections
   :header-rows: 1
   :widths: 15 15 25 45

   * - Arduino
     - Connector
     - Destination
     - Function
   * - D13
     - CN5.6
     - U1.18 SPI_SCK
     - SPI clock, host output
   * - D12
     - CN5.5
     - U1.16 SPI_MISO
     - MISO, host input
   * - D11
     - CN5.4
     - U1.17 SPI_MOSI
     - MOSI, host output
   * - D10
     - CN5.3
     - U1.15 SPI_SS
     - Active-low chip select; idle high
   * - D9
     - CN5.2
     - U1.19 SSI_0
     - High selects SPI; 3.3 kOhm pull-up (R10)
   * - D8
     - CN5.1
     - U1.12 IRQ_IN
     - Active-low wake-up input; 3.3 kOhm pull-up (R12)
   * - D2
     - CN9.3
     - U1.14 IRQ_OUT
     - Active-low data-ready interrupt; 3.3 kOhm pull-up (R13)
   * - D7 / D6 / D5 / D4
     - CN9.8 / .7 / .6 / .5
     - LED1 / LED2 / LED3 / LED4
     - Active-high indicators, independently controlled by the host
   * - 3V3 / IOREF
     - CN6.4 / .2
     - 3.3 V rail
     - Transceiver supply; IOREF is connected to this rail
   * - GND
     - CN5.7, CN6.6 / .7
     - Ground
     - Common ground

SSI_1 (U1.20) has a 3.3 kOhm pull-down (R11) and is not connected to the host.
The board has a 27.12 MHz crystal and no user button. Other Arduino signals
are unconnected. Keep SSI_0 high before pulsing IRQ_IN low for at least 10 microseconds;
the complete startup timing is specified in the `ST25R95 datasheet`_.

Hardware options
****************

SPI supports modes 0 and 3, using the same D10--D13 connections. For mode 3,
set both ``spi-cpol`` and ``spi-cpha`` on the transceiver node. Response readiness
can be checked through IRQ_OUT on D2 or by polling over SPI.

When polling, keep D2 and MISO as host inputs. D9 may stay high impedance
or high for SPI while R10 provides its pull-up. D8 still needs the wake-up
pulse and must return high afterwards. Unused LED pins may stay low or
high impedance; disabling their nodes does not disconnect the LED loads.

The CR95HF profile also supports UART, as described in the `CR95HF datasheet`_
and `ST's profile clarification`_. Drive D9 (SSI_0) low before startup, keeping
SSI_1 low. D8 then carries host TX to U1.12 (UART_RX), and D2 carries U1.14
(UART_TX) to host RX. The initial UART settings are 57600 baud, 8 data bits,
no parity and 2 stop bits. Selecting UART through D9 needs no soldering.
These are D8/D2 connections, not the Arduino D1/D0 serial pins; a UART
configuration must route the host peripheral accordingly.

The ST25R95 datasheet specifies SPI only. ST confirms that the device on this
shield can be used in either profile; UART requires a separate CR95HF
configuration and is not enabled by this SPI overlay.

The following 0-ohm links select the direction of each 3.3 kOhm pull resistor.

.. list-table:: Bias options
   :header-rows: 1
   :widths: 30 35 35

   * - Signal / pull resistor
     - Default fitted link
     - Unpopulated alternative
   * - SSI_0 / R10 (D9)
     - R6 to 3V3
     - R8 to GND
   * - SSI_1 / R11
     - R7 to GND
     - R5 to 3V3
   * - IRQ_IN / R12 (D8)
     - R17 to 3V3
     - R15 to GND
   * - IRQ_OUT / R13 (D2)
     - R16 to 3V3
     - R14 to GND

Remove the original link before fitting its alternative: fitting both shorts
3V3 to ground. These options change biasing only, not connector assignments.
SPI and UART both require SSI_1 low.

Configuration
*************

Select ``x_nucleo_nfc03a1`` with a host that provides ``arduino_header`` and
``arduino_spi``. The host's SPI pin configuration must route SCK, MISO and MOSI
to D13, D12 and D11 respectively. The overlay supplies CS on D10 and uses
SPI mode 0 at up to 2 MHz. Use 8-bit words, MSB first, and respect the
`ST25R95 datasheet`_ startup and transaction timing.

Enable :kconfig:option:`CONFIG_SPI` and :kconfig:option:`CONFIG_GPIO`, then build with:

.. zephyr-app-commands::
   :app: path/to/your_app
   :board: your_board
   :shield: x_nucleo_nfc03a1
   :goals: build

Use ``SPI_DT_SPEC_GET`` and ``GPIO_DT_SPEC_GET`` with
``DT_NODELABEL(st25r95_x_nucleo_nfc03a1)`` to access the
:dtcompatible:`st,st25r95` connections. ``DEVICE_DT_GET`` on this node
requires an NFC driver. The application must initialize the control GPIOs
and implement the chip's startup sequence and communication.

Enable :kconfig:option:`CONFIG_LED` for the ``x_nucleo_nfc03a1_leds`` device,
or disable that group when managing its pins directly. Individual nodes are
``led1_x_nucleo_nfc03a1`` through ``led4_x_nucleo_nfc03a1``. Check for
host functions sharing header pins (such as an onboard LED on D13/SCK)
before enabling their drivers.

References
**********

* `X-NUCLEO-NFC03A1`_ product page
* `UM2479`_ and `UM1799`_ user manuals and schematics
* `ST25R95 datasheet`_ and `CR95HF datasheet`_
* `ST's profile clarification`_

.. _X-NUCLEO-NFC03A1:
   https://www.st.com/en/evaluation-tools/x-nucleo-nfc03a1.html

.. _UM2479:
   https://www.st.com/resource/en/user_manual/um2479-getting-started-with-xnucleonfc03a1-nfc-card-reader-board-based-on-st25r95-for-stm32-nucleo-stmicroelectronics.pdf

.. _UM1799:
   https://www.st.com/resource/en/user_manual/um1799-getting-started-with-xnucleonfc03a1-nfc-card-reader-board-based-on-cr95hf-for-stm32-nucleo-stmicroelectronics.pdf

.. _ST25R95 datasheet:
   https://www.st.com/resource/en/datasheet/st25r95.pdf

.. _CR95HF datasheet:
   https://www.st.com/resource/en/datasheet/cr95hf.pdf

.. _ST's profile clarification:
   https://community.st.com/st25-nfc-rfid-tags-and-readers-54/differences-between-st95hf-and-st25r95-60604
