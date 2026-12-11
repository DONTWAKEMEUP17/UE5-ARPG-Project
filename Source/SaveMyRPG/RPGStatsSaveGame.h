#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "RPGStatsSnapshot.h"
#include "RPGStatsSaveGame.generated.h"

/** New stats-only format. Does not replace or migrate legacy BP_SaveGame. */
UCLASS()
class SAVEMYRPG_API URPGStatsSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="RPG|Save")
    int32 SaveVersion = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="RPG|Save")
    FRPGStatsSnapshot Stats;
};
