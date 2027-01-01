#include <SKSE/SKSE.h>
#include <RE/Skyrim.h>

#include "Input/InputHandler.h"

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
    SKSE::Init(a_skse);

    auto* inputManager = RE::BSInputDeviceManager::GetSingleton();
    if (!inputManager) {
        return false;
    }

    inputManager->AddEventSink(NarakaLauncher::InputHandler::GetSingleton());
    return true;
}
