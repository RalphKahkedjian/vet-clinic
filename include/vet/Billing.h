#pragma once
#include "vet/Medication.h"
#include "vet/Pet.h"

namespace vet
{

  class Billing
  {
    public:
      Billing() = delete;
      static constexpr double kConsultFee = 35.0;
      static double medicationCost(const Pet& pet, const Medication& med);
      static double visitTotal(const Pet& pet, const Medication& med);
  };

} // namespace vet