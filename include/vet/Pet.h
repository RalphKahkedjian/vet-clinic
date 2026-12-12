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

  class Dog: public Pet
  {
    private:
      std::string breed_;
    
    public:

      Dog(int id, std::string name, double weightKg, std::string breed);

      const std::string& breed() const {
        return breed_;
      }

      std::string species() const override;

      double dosageFor(const Medication& med) const override;
  };

  class Cat: public Pet
  {
    private:
      bool indoor_;
    
    public:

      Cat(int id, std::string name, double weightKg, bool indoor);

      bool indoor() const {
        return indoor_;
      }

      std::string species() const override;

      double dosageFor(const Medication& med) const override;
  };

  class Bird: public Pet
  {
    private:
      std::string wingspan_;
    
    public:
    
      Bird(int id, std::string name, double weightKg, std::string wingspan);

      std::string species() const override;

      double dosageFor(const Medication& med) const override;
  };

} // namespace vet