#pragma once

#include <memory>
#include <string>
#include "vet/Pet.h"

namespace vet 
{

  class PetFactory
  {
    public:
      PetFactory() = delete;
      static std::unique_ptr<Pet> fromCsv(const std::string& line);
  };

} // namespace vet