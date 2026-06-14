#include "Power/AuraPowerSubsystem.h"

#include "Power/AuraPowerConsumerComponent.h"
#include "Power/AuraPowerProviderComponent.h"

void UAuraPowerSubsystem::RegisterProvider(
    UAuraPowerProviderComponent *Provider) {
  if (!IsValid(Provider)) {
    return;
  }

  FAuraPowerCircuit &Circuit = Circuits.FindOrAdd(Provider->CircuitTag);

  Circuit.Providers.AddUnique(Provider);

  RefreshCircuit(Provider->CircuitTag);
}

void UAuraPowerSubsystem::UnregisterProvider(
    UAuraPowerProviderComponent *Provider) {
  if (!IsValid(Provider)) {
    return;
  }

  if (FAuraPowerCircuit *Circuit = Circuits.Find(Provider->CircuitTag)) {
    Circuit->Providers.Remove(Provider);

    RefreshCircuit(Provider->CircuitTag);
  }
}

void UAuraPowerSubsystem::RegisterConsumer(
    UAuraPowerConsumerComponent *Consumer) {
  if (!IsValid(Consumer)) {
    return;
  }

  FAuraPowerCircuit &Circuit = Circuits.FindOrAdd(Consumer->CircuitTag);

  Circuit.Consumers.AddUnique(Consumer);

  Consumer->SetPowered(Circuit.bPowered);
}

void UAuraPowerSubsystem::UnregisterConsumer(
    UAuraPowerConsumerComponent *Consumer) {
  if (!IsValid(Consumer)) {
    return;
  }

  if (FAuraPowerCircuit *Circuit = Circuits.Find(Consumer->CircuitTag)) {
    Circuit->Consumers.Remove(Consumer);
  }
}

void UAuraPowerSubsystem::RefreshCircuit(const FGameplayTag &CircuitTag) {
  FAuraPowerCircuit *Circuit = Circuits.Find(CircuitTag);

  if (!Circuit) {
    return;
  }

  bool bPowered = false;

  for (UAuraPowerProviderComponent *Provider : Circuit->Providers) {
    if (!IsValid(Provider)) {
      continue;
    }

    if (Provider->IsProvidingPower()) {
      bPowered = true;
      break;
    }
  }

  Circuit->bPowered = bPowered;

  for (UAuraPowerConsumerComponent *Consumer : Circuit->Consumers) {
    if (!IsValid(Consumer)) {
      continue;
    }

    Consumer->SetPowered(bPowered);
  }
}

bool UAuraPowerSubsystem::IsCircuitPowered(
    const FGameplayTag &CircuitTag) const {
  const FAuraPowerCircuit *Circuit = Circuits.Find(CircuitTag);

  return Circuit ? Circuit->bPowered : false;
}
