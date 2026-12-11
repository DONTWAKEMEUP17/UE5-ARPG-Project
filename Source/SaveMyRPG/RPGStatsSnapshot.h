#pragma once

#include "CoreMinimal.h"
#include "RPGStatsSnapshot.generated.h"

/** A copy of attribute values for saving/loading. It owns no UI or Actor references. */
USTRUCT(BlueprintType)
struct SAVEMYRPG_API FRPGStatsSnapshot
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="RPG|Stats")
    float CurrentHealth = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="RPG|Stats")
    float MaxHealth = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="RPG|Stats")
    float CurrentStamina = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="RPG|Stats")
    float MaxStamina = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="RPG|Stats")
    double XP = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="RPG|Stats")
    double MaxXP = 100.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="RPG|Stats")
    int32 Level = 1;

    bool IsValid() const
    {
        return FMath::IsFinite(CurrentHealth) && FMath::IsFinite(MaxHealth)
            && MaxHealth > 0.0f && CurrentHealth >= 0.0f && CurrentHealth <= MaxHealth
            && FMath::IsFinite(CurrentStamina) && FMath::IsFinite(MaxStamina)
            && MaxStamina > 0.0f && CurrentStamina >= 0.0f && CurrentStamina <= MaxStamina
            && FMath::IsFinite(XP) && XP >= 0.0 && FMath::IsFinite(MaxXP) && MaxXP > 0.0
            && Level >= 1 && (XP < MaxXP || Level == MAX_int32);
    }
};
