/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "client/ServerProxy1_9.h"
#include "client/Client.h"
#include "deskflow/ProtocolTypes.h"
#include "deskflow/ProtocolUtil.h"
#include "io/IStream.h"
#include <cstring>

ServerProxy1_9::ServerProxy1_9(Client *client, deskflow::IStream *stream, IEventQueue *events)
    : ServerProxy1_8(client, stream, events)
{
}

void ServerProxy1_9::acceptGlobalCaps()
{
  m_globalCaps = true;
  ProtocolUtil::writef(getStream(), MsgCapsAccept, GlobalCapsCapabilityVersion);
}

void ServerProxy1_9::proposeCapsLock(bool enabled, uint32_t sequence)
{
  if (m_globalCaps) {
    ProtocolUtil::writef(getStream(), MsgCapsProposal, uint32_t(enabled), sequence);
  }
}

ServerProxy::ConnectionResult ServerProxy1_9::parseMessage(const uint8_t *code)
{
  if (m_globalCaps && memcmp(code, MsgCapsState, 4) == 0) {
    uint8_t enabled = 0;
    uint32_t ack = 0;
    if (getStream()->getSize() != 5 || !ProtocolUtil::readf(getStream(), MsgCapsState + 4, &enabled, &ack) ||
        enabled > 1) {
      return ConnectionResult::Unknown;
    }
    client()->receiveCapsLock(enabled != 0, ack);
    return ConnectionResult::Okay;
  }
  return ServerProxy1_8::parseMessage(code);
}
