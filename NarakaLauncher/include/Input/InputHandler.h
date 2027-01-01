#pragma once

#include <RE/Skyrim.h>

namespace NarakaLauncher
{
    class InputHandler final : public RE::BSTEventSink<RE::InputEvent*>
    {
    public:
        static InputHandler* GetSingleton();

        RE::BSEventNotifyControl ProcessEvent(
            RE::InputEvent* const* a_events,
            RE::BSTEventSource<RE::InputEvent*>* a_eventSource) override;

    private:
        InputHandler() = default;
        bool shiftHeld_{ false };
        bool launcherHeld_{ false };
    };
}
