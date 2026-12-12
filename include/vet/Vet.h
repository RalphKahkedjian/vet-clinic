#pragma once

#include <string>
#include <utility>
#include "vet/Pet.h"

namespace vet
{

  class Vet
  {
    private:
      std::string name_;
      std::string speciality_;
    
    public:
      Vet(std::string name, std::string speciality) :
        name_(std::move(name)), speciality_(std::move(speciality)) {}

      const std::string& name() const {
        return name_;
      }

      const std::string& speciality() const {
        return speciality_;
      }

      bool canTreat(const Pet& pet) const {
        return speciality_ == "any" || speciality_ == pet.species();
      }
  };

} // namespace vet