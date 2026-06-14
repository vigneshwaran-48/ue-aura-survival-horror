#pragma once

#include "GameplayTagContainer.h"
#include "Subsystems/WorldSubsystem.h"

#include "Power/AuraPowerTypes.h"

#include "AuraPowerSubsystem.generated.h"

class UAuraPowerConsumerComponent;
class UAuraPowerProviderComponent;

UCLASS()
class AURASURVIVALHORROR_API UAuraPowerSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  void RegisterProvider(UAuraPowerProviderComponent *Provider);

  void UnregisterProvider(UAuraPowerProviderComponent *Provider);

  void RegisterConsumer(UAuraPowerConsumerComponent *Consumer);

  void UnregisterConsumer(UAuraPowerConsumerComponent *Consumer);

  void RefreshCircuit(const FGameplayTag &CircuitTag);

  bool IsCircuitPowered(const FGameplayTag &CircuitTag) const;

private:
  UPROPERTY()
  TMap<FGameplayTag, FAuraPowerCircuit> Circuits;
};
