#include "Input/InputHandler.h"

namespace NarakaLauncher
{
    namespace
    {
        // DirectInput scan codes used by Skyrim's keyboard input events.
        constexpr std::uint32_t kLeftShiftScanCode = 0x2A;
        constexpr std::uint32_t kRightShiftScanCode = 0x36;

        // Skyrim mouse button IDs: 0 = left, 1 = right.
        constexpr std::uint32_t kRightMouseButton = 1;
    }

    InputHandler* InputHandler::GetSingleton()
    {
        static InputHandler singleton;
        return std::addressof(singleton);
    }

    RE::BSEventNotifyControl InputHandler::ProcessEvent(
        RE::InputEvent* const* a_events,
        RE::BSTEventSource<RE::InputEvent*>*)
    {
        if (!a_events) {
            return RE::BSEventNotifyControl::kContinue;
        }

        for (auto* event = *a_events; event; event = event->next) {
            if (event->GetEventType() != RE::INPUT_EVENT_TYPE::kButton) {
                continue;
            }

            const auto* button = event->AsButtonEvent();
            if (!button) {
                continue;
            }

            const bool isDown = button->IsDown();
            const bool isUp = button->IsUp();
            const auto device = button->GetDevice();
            const auto idCode = button->GetIDCode();

            if (device == RE::INPUT_DEVICE::kKeyboard &&
                (idCode == kLeftShiftScanCode || idCode == kRightShiftScanCode)) {
                if (isDown) {
                    shiftHeld_ = true;
                } else if (isUp) {
                    // Keep Shift active if the other Shift key is still held.
                    // This basic handler tracks the most recently released key;
                    // see docs/INPUT.md for the limitation and next step.
                    shiftHeld_ = false;
                }
                continue;
            }

            if (device == RE::INPUT_DEVICE::kMouse && idCode == kRightMouseButton) {
                if (isDown && shiftHeld_ && !launcherHeld_) {
                    launcherHeld_ = true;
                    // TODO v0.2: Dispatch Launcher request to the combat system.
                    // Do not play animation or apply damage from the input thread.
                } else if (isUp) {
                    launcherHeld_ = false;
                }
            }
        }

        return RE::BSEventNotifyControl::kContinue;
    }
}
