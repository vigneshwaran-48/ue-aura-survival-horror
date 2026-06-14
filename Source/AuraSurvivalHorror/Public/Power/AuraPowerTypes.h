#pragma once

#include "CoreMinimal.h"
#include "AuraPowerTypes.generated.h"

class UAuraPowerConsumerComponent;
class UAuraPowerProviderComponent;

USTRUCT()
struct AURASURVIVALHORROR_API FAuraPowerCircuit {
  GENERATED_BODY()

  UPROPERTY()
  TArray<TObjectPtr<UAuraPowerProviderComponent>> Providers;

  UPROPERTY()
  TArray<TObjectPtr<UAuraPowerConsumerComponent>> Consumers;

  bool bPowered = false;
};
