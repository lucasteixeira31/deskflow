/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once
#include "server/ClientProxy1_8.h"

//! Proxy for a client that negotiated protocol 1.9; Caps remains opt-in.
class ClientProxy1_9 : public ClientProxy1_8
{
public:
  ClientProxy1_9(const std::string &name, deskflow::IStream *stream, Server *server, IEventQueue *events);
  ~ClientProxy1_9() override = default;
  void setOptions(const OptionsList &) override;
  //! Publish only after this connection has accepted the capability.
  void sendGlobalCaps(bool) override;

protected:
  bool parseMessage(const uint8_t *code) override;

private:
  bool m_capsOffered = false;
  bool m_globalCaps = false;
  uint32_t m_capsAck = 0;
};
