#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "RPGStatsSaveLibrary.generated.h"

class URPGStatsComponent;

/** Small synchronous local saves; call explicitly, not every frame. */
UCLASS()
class SAVEMYRPG_API URPGStatsSaveLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    /** Saves attributes only. Refuses to overwrite a different or newer save format. */
    UFUNCTION(BlueprintCallable, Category="RPG|Save")
    static bool SaveStats(const URPGStatsComponent* Component, const FString& SlotName, int32 UserIndex = 0);

    /** Missing, incompatible or invalid data leaves the component unchanged. */
    UFUNCTION(BlueprintCallable, Category="RPG|Save")
    static bool LoadStats(URPGStatsComponent* Component, const FString& SlotName, int32 UserIndex = 0);
};
