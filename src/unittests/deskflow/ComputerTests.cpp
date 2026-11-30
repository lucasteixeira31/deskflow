/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ComputerTests.h"

#include "base/Event.h"
#include "deskflow/Computer.h"
#include "deskflow/PlatformComputer.h"

#include <QTest>

namespace {

class SecondaryComputer : public PlatformComputer
{
public:
  SecondaryComputer() : PlatformComputer(nullptr) {}

  void updateKeyMap() override {}
  void updateKeyState() override {}
  void enable() override {}
  void disable() override {}
  void enter() override {}
  bool canLeave() override { return true; }
  void leave() override {}
  bool setClipboard(ClipboardID, const IClipboard *clipboard) override
  {
    if (clipboard == nullptr) {
      ++grabCount;
    }
    return true;
  }
  void checkClipboards() override {}
  void openScreensaver(bool) override {}
  void closeScreensaver() override {}
  void screensaver(bool) override {}
  void resetOptions() override {}
  void setOptions(const OptionsList &) override {}
  void setSequenceNumber(uint32_t) override {}
  std::string getSecureInputApp() const override { return {}; }
  bool isPrimary() const override { return false; }

  void *getEventTarget() const override { return const_cast<SecondaryComputer *>(this); }
  bool getClipboard(ClipboardID, IClipboard *) const override { return false; }
  void getShape(int32_t &x, int32_t &y, int32_t &width, int32_t &height) const override
  {
    x = y = width = height = 0;
  }
  void getCursorPos(int32_t &x, int32_t &y) const override { x = y = 0; }
  void reconfigure(uint32_t) override {}
  uint32_t activeSides() override { return 0; }
  void warpCursor(int32_t, int32_t) override {}
  uint32_t registerHotKey(KeyID, KeyModifierMask) override { return 0; }
  void unregisterHotKey(uint32_t) override {}
  void fakeInputBegin() override {}
  void fakeInputEnd() override {}
  int32_t getJumpZoneSize() const override { return 0; }
  bool isAnyMouseButtonDown(uint32_t &) const override { return false; }
  void getCursorCenter(int32_t &x, int32_t &y) const override { x = y = 0; }
  void fakeMouseButton(ButtonID, bool) override {}
  void fakeMouseMove(int32_t, int32_t) override {}
  void fakeMouseRelativeMove(int32_t, int32_t) const override {}
  void fakeMouseWheel(ScrollDelta) const override {}
  void fakeKeyDown(KeyID, KeyModifierMask, KeyButton, const std::string &) override {}
  bool fakeKeyRepeat(KeyID, KeyModifierMask, int32_t, KeyButton, const std::string &) override { return true; }

  int grabCount = 0;

protected:
  void updateButtons() override {}
  IKeyState *getKeyState() const override { return nullptr; }
  void handleSystemEvent(const Event &) override {}
};

} // namespace

void ClipboardDisabledTests::enableClipboardDisabled_doesNotClaimSelections()
{
  auto *platform = new SecondaryComputer;
  deskflow::Computer computer(platform, nullptr);
  computer.enable(false);
  QCOMPARE(platform->grabCount, 0);
}

void ClipboardDisabledTests::enableClipboardEnabled_claimsSelections()
{
  auto *platform = new SecondaryComputer;
  deskflow::Computer computer(platform, nullptr);
  computer.enable();
  QCOMPARE(platform->grabCount, kClipboardEnd);
}

QTEST_MAIN(ClipboardDisabledTests)

void ClipboardDisabledTests::initTestCase()
{
  m_log.setFilter(LogLevel::Level::Debug);
}
