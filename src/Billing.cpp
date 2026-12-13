// Now src/Billing.cpp:

// Include "vet/Billing.h".
// Open namespace vet.
// medicationCost: return the pet's dosageFor(med) times med.pricePerMg. Here pet is an object (not a pointer), so use ..
// visitTotal: return kConsultFee plus a call to medicationCost with the same pet and med.
// Use the Billing:: prefix on both methods, without static.
// Add src/Billing.cpp to add_library(vetcore ...).

#include "vet/Billing.h"

namespace vet
{
  double Billing::medicationCost(Pet pet, const Medication& med)
  {
    return pet.dosageFor(med) * med.pricePerMg;
  }

  double Billing::visitTotal(const Pet& pet, const Medication& med)
  {
    return medicationCost(pet, med) + kConsultFee;
  }


} // namespace vet