#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
using namespace RE;

namespace EveryCellHasWater {
    void SetHasWaterFlag() {
        TESDataHandler* dataHandler = TESDataHandler::GetSingleton();
        if (!dataHandler) {
            return;
        }
        auto cells = dataHandler->GetFormArray<RE::TESObjectCELL>();
        for (auto* cell : cells) {
            if (!cell) {
                continue;
            }
            if (!cell->IsInteriorCell()) {
                continue;
            }
            cell->cellFlags |= TESObjectCELL::Flag::kHasWater;
        }
    }

    SKSEPluginLoad(const SKSE::LoadInterface* skse) {
        SKSE::Init(skse);
        SKSE::GetMessagingInterface()->RegisterListener([](SKSE::MessagingInterface::Message* message) {
            if (message->type == SKSE::MessagingInterface::kDataLoaded) {
                SetHasWaterFlag();
            }
        });

        return true;
    }
}