#pragma once

#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"

#include "AuraPowerProviderComponent.generated.h"

UCLASS(ClassGroup = (AuraSurvivalHorror), meta = (BlueprintSpawnableComponent))
class AURASURVIVALHORROR_API UAuraPowerProviderComponent
    : public UActorComponent {
  GENERATED_BODY()

public:
  UAuraPowerProviderComponent();

  UFUNCTION(BlueprintCallable)
  bool IsProvidingPower() const { return bProvidingPower; }

  UFUNCTION(BlueprintCallable)
  void SetProvidingPower(bool bInProvidingPower);

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power")
  FGameplayTag CircuitTag;

protected:
  virtual void BeginPlay() override;

  virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
  bool bProvidingPower = true;
};
