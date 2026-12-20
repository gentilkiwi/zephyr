/*
 * SPDX-FileCopyrightText: Copyright (c) 2026 Benjamin DELPY
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_INCLUDE_DT_BINDINGS_GPIO_HYDRABUS_HEADER_H_
#define ZEPHYR_INCLUDE_DT_BINDINGS_GPIO_HYDRABUS_HEADER_H_

/* Contact numbers on the complete J1 (2x7), J2 and J3 (2x10) rows. */
#define HYDRABUS_J1(pin) (0x100 + (pin))
#define HYDRABUS_J2(pin) (0x200 + (pin))
#define HYDRABUS_J3(pin) (0x300 + (pin))

#endif /* ZEPHYR_INCLUDE_DT_BINDINGS_GPIO_HYDRABUS_HEADER_H_ */
