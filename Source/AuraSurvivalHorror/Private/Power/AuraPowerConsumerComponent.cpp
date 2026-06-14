#include "Power/AuraPowerConsumerComponent.h"

#include "Power/AuraPowerSubsystem.h"

UAuraPowerConsumerComponent::UAuraPowerConsumerComponent() {
  PrimaryComponentTick.bCanEverTick = false;
}

void UAuraPowerConsumerComponent::BeginPlay() {
  Super::BeginPlay();

  if (UAuraPowerSubsystem *PowerSubsystem =
          GetWorld()->GetSubsystem<UAuraPowerSubsystem>()) {
    PowerSubsystem->RegisterConsumer(this);
  }
}

void UAuraPowerConsumerComponent::EndPlay(
    const EEndPlayReason::Type EndPlayReason) {
  if (UAuraPowerSubsystem *PowerSubsystem =
          GetWorld()->GetSubsystem<UAuraPowerSubsystem>()) {
    PowerSubsystem->UnregisterConsumer(this);
  }

  Super::EndPlay(EndPlayReason);
}

void UAuraPowerConsumerComponent::SetPowered(const bool bInPowered) {
  if (bPowered == bInPowered) {
    return;
  }

  bPowered = bInPowered;

  OnPowerStateChanged.Broadcast(bPowered);
}
