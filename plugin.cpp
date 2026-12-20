#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
using namespace RE;

namespace EveryCellHasWater {
    void SetHasWaterFlag() {
        TESDataHandler* dataHandler = TESDataHandler::GetSingleton();
        if (!dataHandler) {
            return;
        }
        auto cells = dataHandler->interiorCells;
        ConsoleLog::GetSingleton()->Print("Found %zu cells", cells.size());
        for (auto* cell : cells) {
            if (!cell) {
                continue;
            }
            cell->cellFlags |= TESObjectCELL::Flag::kHasWater;
            ConsoleLog::GetSingleton()->Print("Set HasWater flag for cell: %s", cell->GetName());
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