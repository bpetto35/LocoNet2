/****************************************************************************
 * 	Copyright (C) 2023 Alex Shepherd
 *
 * 	This library is free software; you can redistribute it and/or
 * 	modify it under the terms of the GNU Lesser General Public
 * 	License as published by the Free Software Foundation; either
 * 	version 2.1 of the License, or (at your option) any later version.
 *
 * 	This library is distributed in the hope that it will be useful,
 * 	but WITHOUT ANY WARRANTY; without even the implied warranty of
 * 	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * 	Lesser General Public License for more details.
 *
 * 	You should have received a copy of the GNU Lesser General Public
 * 	License along with this library; if not, write to the Free Software
 * 	Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 *
 *****************************************************************************
 * 	DESCRIPTION
 * 	This module provides functions that manage the sending and receiving of LocoNet packets.
 *
 * 	As bytes are received from the LocoNet, they are stored in a circular
 * 	buffer and after a valid packet has been received it can be read out.
 *
 * 	When packets are sent successfully, they are also appended to the Receive
 * 	circular buffer so they can be handled like they had been received from
 * 	another device.
 *
 * 	Statistics are maintained for both the send and receiving of packets.
 *
 * 	Any invalid packets that are received are discarded and the stats are
 * 	updated approproately.
 *
 *****************************************************************************/

#ifdef ARDUINO_ARCH_RENESAS

#include <LocoNetStreamUnoR4.h>

LocoNetStreamUnoR4::LocoNetStreamUnoR4 (UART * serialPort, LocoNetBus *bus) : LocoNetStream (bus)
{
    _serialPort = serialPort;
};

void LocoNetStreamUnoR4::start (void)
{
    begin (_serialPort);

    static_cast<UART*> (_serialPort)->begin (LOCONET_BAUD);
};

void LocoNetStreamUnoR4::finish (void) {}

void LocoNetStreamUnoR4::handleLocoNetActivityInterrupt (void)
{
    _LastLocoNetActivityMicros = micros();
}

bool LocoNetStreamUnoR4::isBusy (void)
{
    return (micros() - _LastLocoNetActivityMicros) < LocoNetRxByteMicros;
};

void LocoNetStreamUnoR4::beforeSend (void) {}

void LocoNetStreamUnoR4::afterSend (void) {}

void LocoNetStreamUnoR4::sendBreak (void) {}

#endif