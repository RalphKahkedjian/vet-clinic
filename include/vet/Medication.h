#pragma once
#include <string>

namespace vet
{

  struct Medication
  {
    std::string name;
    double mgPerKg;
    double pricePerMg;
  };

} // namespace vet