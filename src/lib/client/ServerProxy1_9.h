/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once
#include "client/ServerProxy1_8.h"

//! Proxy for a server negotiated at 1.9; unsupported versions never accept Caps.
class ServerProxy1_9 : public ServerProxy1_8
{
public:
  ServerProxy1_9(Client *client, deskflow::IStream *stream, IEventQueue *events);
  ~ServerProxy1_9() override = default;
  //! Report version support, independently of opt-in and platform support.
  bool supportsGlobalCaps() const override
  {
    return true;
  }
  void acceptGlobalCaps() override;
  void proposeCapsLock(bool enabled, uint32_t sequence) override;

protected:
  ConnectionResult parseMessage(const uint8_t *code) override;

private:
  bool m_globalCaps = false;
};
