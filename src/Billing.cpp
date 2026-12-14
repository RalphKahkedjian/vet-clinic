#include "vet/Billing.h"

namespace vet
{
  double Billing::medicationCost(const Pet& pet, const Medication& med)
  {
    return pet.dosageFor(med) * med.pricePerMg;
  }

  double Billing::visitTotal(const Pet& pet, const Medication& med)
  {
    return medicationCost(pet, med) + kConsultFee;
  }


} // namespace vet