#pragma once

#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"

#include "AuraPowerConsumerComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAuraPowerStateChangedSignature,
                                            bool, bPowered);

UCLASS(ClassGroup = (AuraSurvivalHorror), meta = (BlueprintSpawnableComponent))
class AURASURVIVALHORROR_API UAuraPowerConsumerComponent
    : public UActorComponent {
  GENERATED_BODY()

public:
  UAuraPowerConsumerComponent();

  UFUNCTION(BlueprintCallable)
  bool IsPowered() const { return bPowered; }

  UFUNCTION(BlueprintCallable)
  void SetPowered(bool bInPowered);

  UPROPERTY(BlueprintAssignable)
  FAuraPowerStateChangedSignature OnPowerStateChanged;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Power")
  FGameplayTag CircuitTag;

protected:
  virtual void BeginPlay() override;

  virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
  bool bPowered = false;
};
