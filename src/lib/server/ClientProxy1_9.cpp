/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "server/ClientProxy1_9.h"
#include "deskflow/OptionTypes.h"
#include "deskflow/ProtocolTypes.h"
#include "deskflow/ProtocolUtil.h"
#include "io/IStream.h"
#include "server/Server.h"
#include <cstring>

ClientProxy1_9::ClientProxy1_9(const std::string &name, deskflow::IStream *stream, Server *server, IEventQueue *events)
    : ClientProxy1_8(name, stream, server, events)
{
}

void ClientProxy1_9::setOptions(const OptionsList &options)
{
  bool current = false;
  if (!globalCapsOptedIn() || !getServer()->readGlobalCaps(current)) {
    ClientProxy1_8::setOptions(options);
    return;
  }
  auto advertised = options;
  advertised.push_back(OptionGlobalCapsCapability);
  advertised.push_back(GlobalCapsCapabilityVersion);
  m_capsOffered = true;
  ClientProxy1_8::setOptions(advertised);
}

void ClientProxy1_9::sendGlobalCaps(bool enabled)
{
  if (m_globalCaps) {
    ProtocolUtil::writef(getStream(), MsgCapsState, uint32_t(enabled), m_capsAck);
  }
}

bool ClientProxy1_9::parseMessage(const uint8_t *code)
{
  if (m_capsOffered && memcmp(code, MsgCapsAccept, 4) == 0) {
    uint32_t version = 0;
    if (getStream()->getSize() != 4 || !ProtocolUtil::readf(getStream(), MsgCapsAccept + 4, &version) ||
        version != GlobalCapsCapabilityVersion) {
      return false;
    }
    if (!m_globalCaps) {
      bool current = false;
      if (!getServer()->readGlobalCaps(current)) {
        return false;
      }
      m_globalCaps = true;
      sendGlobalCaps(current);
    }
    return true;
  }

  if (!m_globalCaps || memcmp(code, MsgCapsProposal, 4) != 0) {
    return ClientProxy1_8::parseMessage(code);
  }
  uint8_t enabled = 0;
  uint32_t sequence = 0;
  if (getStream()->getSize() != 5 || !ProtocolUtil::readf(getStream(), MsgCapsProposal + 4, &enabled, &sequence) ||
      enabled > 1 || sequence == 0) {
    return false;
  }
  // With ordered transport, ignore duplicates and half-range-old serials.
  if (m_capsAck != 0 && (sequence == m_capsAck || sequence - m_capsAck >= (uint32_t{1} << 31))) {
    return true;
  }
  const auto previousAck = m_capsAck;
  m_capsAck = sequence;
  if (!getServer()->synchronizeCapsLock(enabled != 0)) {
    m_capsAck = previousAck;
    return false;
  }
  return true;
}
