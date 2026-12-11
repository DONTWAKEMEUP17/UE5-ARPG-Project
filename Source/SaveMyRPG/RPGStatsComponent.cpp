#include "RPGStatsComponent.h"

URPGStatsComponent::URPGStatsComponent()
{
    // Values change only when a function is called; there is no per-frame work.
    PrimaryComponentTick.bCanEverTick = false;
}

bool URPGStatsComponent::DecreaseHealth(float Damage)
{
    if (!FMath::IsFinite(Damage) || Damage <= 0.0f || IsDead())
    {
        return IsDead();
    }

    CurrentHealth = FMath::Max(0.0f, CurrentHealth - Damage);
    const bool bDied = IsDead();
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
    if (bDied)
    {
        OnDeath.Broadcast();
    }
    return bDied;
}

void URPGStatsComponent::IncreaseHealth(float Amount)
{
    if (!FMath::IsFinite(Amount) || Amount <= 0.0f || CurrentHealth >= MaxHealth)
    {
        return;
    }

    // Add no more than the available room, also avoiding addition overflow.
    CurrentHealth += FMath::Min(Amount, MaxHealth - CurrentHealth);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void URPGStatsComponent::IncreaseMaxHealth(float Amount)
{
    if (!FMath::IsFinite(Amount) || Amount <= 0.0f || !FMath::IsFinite(MaxHealth + Amount))
    {
        return;
    }

    const float PreviousMax = MaxHealth;
    MaxHealth += Amount;
    if (MaxHealth != PreviousMax)
    {
        OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
    }
}

bool URPGStatsComponent::DecreaseStamina(float Amount)
{
    if (!FMath::IsFinite(Amount) || Amount <= 0.0f || CurrentStamina <= 0.0f)
    {
        return CurrentStamina <= 0.0f;
    }

    CurrentStamina = FMath::Max(0.0f, CurrentStamina - Amount);
    const bool bDepleted = CurrentStamina <= 0.0f;
    OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
    if (bDepleted)
    {
        OnStaminaDepleted.Broadcast();
    }
    return bDepleted;
}

void URPGStatsComponent::IncreaseStamina(float Amount)
{
    if (!FMath::IsFinite(Amount) || Amount <= 0.0f || CurrentStamina >= MaxStamina)
    {
        return;
    }

    CurrentStamina += FMath::Min(Amount, MaxStamina - CurrentStamina);
    OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
}

void URPGStatsComponent::IncreaseMaxStamina(float Amount)
{
    if (!FMath::IsFinite(Amount) || Amount <= 0.0f || !FMath::IsFinite(MaxStamina + Amount))
    {
        return;
    }

    const float PreviousMax = MaxStamina;
    MaxStamina += Amount;
    if (MaxStamina != PreviousMax)
    {
        OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
    }
}

int32 URPGStatsComponent::IncreaseXP(double Amount)
{
    if (!FMath::IsFinite(Amount) || Amount <= 0.0 || !FMath::IsFinite(XP + Amount))
    {
        return 0;
    }

    const double AvailableXP = XP + Amount;
    const int32 PreviousLevel = Level;

    // Find how many growing thresholds this award can cross. Binary search
    // keeps even an exceptionally large award from running billions of iterations.
    // Cost(n) = n * MaxXP + 150 * n * (n - 1) / 2.
    int64 Low = 0;
    int64 High = static_cast<int64>(MAX_int32) - Level;
    while (Low < High)
    {
        const int64 Middle = Low + (High - Low + 1) / 2;
        const double N = static_cast<double>(Middle);
        const double Cost = N * MaxXP + XPThresholdIncrease * N * (N - 1.0) / 2.0;
        if (Cost <= AvailableXP)
        {
            Low = Middle;
        }
        else
        {
            High = Middle - 1;
        }
    }

    const int32 LevelsGained = static_cast<int32>(Low);
    const double N = static_cast<double>(LevelsGained);
    const double SpentXP = N * MaxXP + XPThresholdIncrease * N * (N - 1.0) / 2.0;
    XP = FMath::Max(0.0, AvailableXP - SpentXP);
    MaxXP += XPThresholdIncrease * N;
    Level += LevelsGained;

    // Final values are established before notifying listeners. A multi-level
    // award produces one level event, so UI can decide how to present it.
    if (Level != PreviousLevel)
    {
        OnLevelChanged.Broadcast(PreviousLevel, Level);
    }
    OnExperienceChanged.Broadcast(XP, MaxXP);
    return LevelsGained;
}

FRPGStatsSnapshot URPGStatsComponent::GetStatsSnapshot() const
{
    FRPGStatsSnapshot Snapshot;
    Snapshot.CurrentHealth = CurrentHealth;
    Snapshot.MaxHealth = MaxHealth;
    Snapshot.CurrentStamina = CurrentStamina;
    Snapshot.MaxStamina = MaxStamina;
    Snapshot.XP = XP;
    Snapshot.MaxXP = MaxXP;
    Snapshot.Level = Level;
    return Snapshot;
}

bool URPGStatsComponent::RestoreStats(const FRPGStatsSnapshot& Snapshot)
{
    if (!Snapshot.IsValid())
    {
        return false;
    }

    CurrentHealth = Snapshot.CurrentHealth;
    MaxHealth = Snapshot.MaxHealth;
    CurrentStamina = Snapshot.CurrentStamina;
    MaxStamina = Snapshot.MaxStamina;
    XP = Snapshot.XP;
    MaxXP = Snapshot.MaxXP;
    Level = Snapshot.Level;

    // Loading establishes state, not a new gameplay death, depletion or level-up.
    // Consumers can read GetLevel() when processing the experience refresh.
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
    OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
    OnExperienceChanged.Broadcast(XP, MaxXP);
    return true;
}
