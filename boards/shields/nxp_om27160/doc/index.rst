.. SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
.. SPDX-License-Identifier: Apache-2.0

.. _nxp_om27160:

NXP OM27160
###########

The `OM27160`_ family uses **PN7160 or PN7161** with identical wiring; PN7161
adds **Apple ECP**. Choose the shield by host interface:

===================  =============  ===================
Shield               Module         Controller variants
===================  =============  ===================
``nxp_om27160_i2c``  OM27160A1(HN)  PN7160A1 / PN7161A1
``nxp_om27160_spi``  OM27160B1(HN)  PN7160B1 / PN7161B1
===================  =============  ===================

These definitions describe the hardware; no NFC driver is provided.

.. figure:: images/nxp_om27160.webp
   :align: center
   :width: 260px
   :alt: NXP OM27160 NFC controller module

   OM27160 module (image courtesy of NXP, `UM11496`_).

The default ``compatible = "nxp,pn7161", "nxp,pn7160"`` matches UM11496's PN7161
assembly. For PN7160, set ``compatible = "nxp,pn7160"`` on ``&nxp_om27160``.

Connections
***********

Supply **both** J1 rails and a common ground. VDD(PAD) sets the host I/O voltage;
VEN is referenced to VBAT. Follow the `PN7160/PN7161 datasheet`_'s power sequence.
Pin numbers follow UM11496 Rev 1.3, Figures 2/3 and Tables 2--5.

=========  ======================  =============================================
Connector  Controller pin          Connection / purpose
=========  ======================  =============================================
J1.1       6 VDD(PAD)              1.8 or 3.3 V host I/O supply
J1.2       12/28 VBAT; 13 VDD(UP)  2.8--5.5 V main/RF supply
J3.2       Ground                  Common ground
J3.3       8 IRQ                   Required active-high output; host input
J3.4       10 VEN                  Required enable input; low resets/powers down
J3.5       2 DWL_REQ               Optional download-mode input; R9 pulls it low
A1: J2.1   5 via R3                I2C SDA
A1: J2.2   7 via R4                I2C SCL
B1: J4.4   7 via R5                SPI SCK; host output
B1: J4.2   5 via R6                MISO; host input
B1: J4.1   3 via R7                MOSI; host output
B1: J4.3   1 via R8                Active-low SPI chip select
=========  ======================  =============================================

J3.1/J3.6 and J4.5/J4.6 are unconnected. CLK_REQ/WKUP_REQ are not exposed.
The module has no user LED or button.

* **A1:** I2C address **0x28**; 100/400 kHz, or up to 3.4 MHz in I2C High-speed
  mode. Fast-mode Plus (1 MHz) is not supported. Supply pull-ups to VDD(PAD).
* **B1:** SPI mode 0, MSB first, up to **7 MHz**; minimum CS setup/hold
  **142/37 ns** (datasheet Table 42).

Hardware options
================

A1 fits R1--R4 and leaves R5--R8 open; B1 does the opposite. The fitted chip
fixes the interface: resistor changes cannot convert A1 to B1. Leave the unused
header disconnected.

On A1, fit these **100 kohm** address resistors; leave the other two open.
Update both the devicetree unit address and ``reg`` if changed:

==============  ========
7-bit address   Fit
==============  ========
0x28 (default)  R12, R13
0x29            R10, R13
0x2a            R11, R12
0x2b            R10, R11
==============  ========

DWL_REQ can stay unwired: R9 (10 kohm) pulls it low. If wired,
add ``firmware-gpios`` to ``&nxp_om27160`` using connector ID ``0x35`` and
``GPIO_ACTIVE_HIGH``; keep it low during normal startup. Never drive IRQ.

Configuration
*************

Before loading the shield, the host devicetree must provide:

* ``nxp_om27160_i2c`` or ``nxp_om27160_spi`` on the connected bus controller,
  with pin configuration matching J2 or J4.
* ``nxp_om27160_header``, a :dtcompatible:`nxp,om27160-header` GPIO mapping:
  IRQ ``0x33``, VEN ``0x34`` and, for SPI, CS ``0x43``. IDs encode connector/pin.

Build with ``--shield nxp_om27160_i2c`` or ``--shield nxp_om27160_spi`` and enable
the application's I2C/SPI and GPIO support. OM29110 carrier-board routing is separate.
Set I2C ``clock-frequency`` on the host bus. ``SPI_DT_SPEC_GET`` applies the
SPI frequency and CS delays (rounded up to 1 microsecond with GPIO CS).
Lower ``spi-max-frequency`` if required by the host or wiring.

See `UM11496`_ for schematics, the `PN7160/PN7161 family`_ for chip variants,
and the `PN7160/PN7161 datasheet`_ for electrical limits.

.. _OM27160: https://www.nxp.com/design/design-center/development-boards-and-designs/PN7160-EVK
.. _UM11496: https://www.nxp.com/docs/en/user-manual/UM11496.pdf
.. _PN7160/PN7161 family: https://www.nxp.com/products/PN7160
.. _PN7160/PN7161 datasheet: https://www.nxp.com/docs/en/data-sheet/PN7160_PN7161.pdf
