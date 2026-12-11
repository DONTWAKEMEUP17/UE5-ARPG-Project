#include "RPGStatsSaveLibrary.h"

#include "Kismet/GameplayStatics.h"
#include "RPGStatsComponent.h"
#include "RPGStatsSaveGame.h"

namespace
{
    bool IsValidSlot(const FString& SlotName, int32 UserIndex)
    {
        // Keep the old project's progress separate. Use e.g. RPGStats_Cpp instead.
        return UserIndex >= 0 && !SlotName.TrimStartAndEnd().IsEmpty()
            && SlotName.Equals(SlotName.TrimStartAndEnd())
            && !SlotName.Equals(TEXT("save1"), ESearchCase::IgnoreCase)
            && SlotName != TEXT(".") && SlotName != TEXT("..")
            && !SlotName.Contains(TEXT("/")) && !SlotName.Contains(TEXT("\\"))
            && !SlotName.Contains(TEXT(":"));
    }
}

bool URPGStatsSaveLibrary::SaveStats(const URPGStatsComponent* Component, const FString& SlotName, int32 UserIndex)
{
    if (!IsValid(Component) || !IsValidSlot(SlotName, UserIndex))
    {
        return false;
    }

    if (UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
    {
        const URPGStatsSaveGame* Existing = Cast<URPGStatsSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
        if (!Existing || Existing->SaveVersion != 1)
        {
            return false;
        }
    }

    URPGStatsSaveGame* Save = Cast<URPGStatsSaveGame>(UGameplayStatics::CreateSaveGameObject(URPGStatsSaveGame::StaticClass()));
    if (!Save)
    {
        return false;
    }
    Save->Stats = Component->GetStatsSnapshot();
    return Save->Stats.IsValid() && UGameplayStatics::SaveGameToSlot(Save, SlotName, UserIndex);
}

bool URPGStatsSaveLibrary::LoadStats(URPGStatsComponent* Component, const FString& SlotName, int32 UserIndex)
{
    if (!IsValid(Component) || !IsValidSlot(SlotName, UserIndex))
    {
        return false;
    }

    const URPGStatsSaveGame* Save = Cast<URPGStatsSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
    return Save && Save->SaveVersion == 1 && Component->RestoreStats(Save->Stats);
}
