#include "Power/AuraPowerProviderComponent.h"

#include "Power/AuraPowerSubsystem.h"

UAuraPowerProviderComponent::UAuraPowerProviderComponent() {
  PrimaryComponentTick.bCanEverTick = false;
}

void UAuraPowerProviderComponent::BeginPlay() {
  Super::BeginPlay();

  if (UAuraPowerSubsystem *PowerSubsystem =
          GetWorld()->GetSubsystem<UAuraPowerSubsystem>()) {
    PowerSubsystem->RegisterProvider(this);
  }
}

void UAuraPowerProviderComponent::EndPlay(
    const EEndPlayReason::Type EndPlayReason) {
  if (UAuraPowerSubsystem *PowerSubsystem =
          GetWorld()->GetSubsystem<UAuraPowerSubsystem>()) {
    PowerSubsystem->UnregisterProvider(this);
  }

  Super::EndPlay(EndPlayReason);
}

void UAuraPowerProviderComponent::SetProvidingPower(
    const bool bInProvidingPower) {
  if (bProvidingPower == bInProvidingPower) {
    return;
  }

  bProvidingPower = bInProvidingPower;

  if (UAuraPowerSubsystem *PowerSubsystem =
          GetWorld()->GetSubsystem<UAuraPowerSubsystem>()) {
    PowerSubsystem->RefreshCircuit(CircuitTag);
  }
}
