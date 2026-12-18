/* SPDX-License-Identifier: Apache-2.0
 * Port tests. Link this with your port and call bt_port_check once, on the phone
 * or on a computer. It needs no Botam core.
 *
 * It never places a call, sends a message, opens a USSD code or uses the network.
 * The tests that need a person and a SIM are in docs/10-tests.md. */
#ifndef BT_PORT_CHECK_H
#define BT_PORT_CHECK_H
#include "botam/port.h"
typedef enum { BT_CHECK_PASS, BT_CHECK_FAIL, BT_CHECK_SKIP } bt_check_result;
typedef void (*bt_check_report)(void *arg, bt_check_result result, const char *what);
/* Returns the number of failures. */
int bt_port_check(const bt_port *port, bt_check_report report, void *arg);
#endif
