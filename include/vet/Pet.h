#pragma once

#include <memory>
#include <string>
#include "vet/Medication.h"

namespace vet
{
  
  class Owner;
  
  class Pet
  {
    private:
      int id_;
      std::string name_;
      double weightKg_;
      std::shared_ptr<Owner> owner_;

    public:
      Pet(int id, std::string name, double weightKg);
      ~Pet();

      int id() const {
        return id_;
      }

      const std::string& name() const {
        return name_;
      }

      double weightKg() const {
        return weightKg_;
      }

      virtual std::string species() const;
      virtual double dosageFor(const Medication& med) const;
      void setOwner(std::shared_ptr<Owner> owner);
      std::shared_ptr<Owner> owner() const;
  };

} // namespace vet