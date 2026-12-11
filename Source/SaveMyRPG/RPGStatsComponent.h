#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RPGStatsSnapshot.h"
// UE generates reflection code for this class. Keep this as the last include.
#include "RPGStatsComponent.generated.h"

// Blueprint can bind events to these notifications later. No widget is needed here.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRPGResourceChanged, float, CurrentValue, float, MaxValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRPGExperienceChanged, double, CurrentXP, double, RequiredXP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRPGLevelChanged, int32, PreviousLevel, int32, NewLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRPGDepleted);

/** Standalone attributes. This component does not control movement, UI or saving. */
UCLASS(ClassGroup=(RPG), meta=(BlueprintSpawnableComponent))
class SAVEMYRPG_API URPGStatsComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    URPGStatsComponent();

    // BlueprintPure getters expose state without allowing direct writes.
    UFUNCTION(BlueprintPure, Category="RPG|Health")
    float GetCurrentHealth() const { return CurrentHealth; }

    UFUNCTION(BlueprintPure, Category="RPG|Health")
    float GetMaxHealth() const { return MaxHealth; }

    UFUNCTION(BlueprintPure, Category="RPG|Health")
    bool IsDead() const { return CurrentHealth <= 0.0f; }

    UFUNCTION(BlueprintPure, Category="RPG|Stamina")
    float GetCurrentStamina() const { return CurrentStamina; }

    UFUNCTION(BlueprintPure, Category="RPG|Stamina")
    float GetMaxStamina() const { return MaxStamina; }

    UFUNCTION(BlueprintPure, Category="RPG|Experience")
    double GetXP() const { return XP; }

    UFUNCTION(BlueprintPure, Category="RPG|Experience")
    double GetMaxXP() const { return MaxXP; }

    UFUNCTION(BlueprintPure, Category="RPG|Experience")
    int32 GetLevel() const { return Level; }

    /** Returns whether health is depleted after the operation. */
    UFUNCTION(BlueprintCallable, Category="RPG|Health")
    bool DecreaseHealth(float Damage);

    UFUNCTION(BlueprintCallable, Category="RPG|Health")
    void IncreaseHealth(float Amount);

    /** Raising the maximum does not automatically heal the owner. */
    UFUNCTION(BlueprintCallable, Category="RPG|Health")
    void IncreaseMaxHealth(float Amount);

    /** Depletes available stamina, then returns whether it is empty.
     *  This does not check whether an action can afford its full stamina cost. */
    UFUNCTION(BlueprintCallable, Category="RPG|Stamina")
    bool DecreaseStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category="RPG|Stamina")
    void IncreaseStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category="RPG|Stamina")
    void IncreaseMaxStamina(float Amount);

    /** Preserves excess XP; returns the number of levels gained. */
    UFUNCTION(BlueprintCallable, Category="RPG|Experience")
    int32 IncreaseXP(double Amount);

    UFUNCTION(BlueprintPure, Category="RPG|Save")
    FRPGStatsSnapshot GetStatsSnapshot() const;

    /** Validates all values before changing anything; refreshes UI without replaying death/level-up effects. */
    UFUNCTION(BlueprintCallable, Category="RPG|Save")
    bool RestoreStats(const FRPGStatsSnapshot& Snapshot);

    UPROPERTY(BlueprintAssignable, Category="RPG|Events")
    FRPGResourceChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category="RPG|Events")
    FRPGResourceChanged OnStaminaChanged;

    UPROPERTY(BlueprintAssignable, Category="RPG|Events")
    FRPGExperienceChanged OnExperienceChanged;

    /** One notification per award, reporting the complete level change. */
    UPROPERTY(BlueprintAssignable, Category="RPG|Events")
    FRPGLevelChanged OnLevelChanged;

    UPROPERTY(BlueprintAssignable, Category="RPG|Events")
    FRPGDepleted OnDeath;

    UPROPERTY(BlueprintAssignable, Category="RPG|Events")
    FRPGDepleted OnStaminaDepleted;

private:
    // UPROPERTY keeps values visible to UE's reflection system.
    // Private state makes the functions above the only route for changing it.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="RPG|Health", meta=(AllowPrivateAccess="true"))
    float CurrentHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="RPG|Health", meta=(AllowPrivateAccess="true"))
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="RPG|Stamina", meta=(AllowPrivateAccess="true"))
    float CurrentStamina = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="RPG|Stamina", meta=(AllowPrivateAccess="true"))
    float MaxStamina = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="RPG|Experience", meta=(AllowPrivateAccess="true"))
    double XP = 0.0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="RPG|Experience", meta=(AllowPrivateAccess="true"))
    double MaxXP = 100.0;

    // Starting level is an explicit provisional choice, not recovered BP evidence.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="RPG|Experience", meta=(AllowPrivateAccess="true"))
    int32 Level = 1;

    static constexpr double XPThresholdIncrease = 150.0;
};
