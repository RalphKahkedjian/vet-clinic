#include "vet/Pet.h"
#include <utility>

namespace vet
{

  // Pet Base class constructor and methods
  Pet::Pet(int id, std::string name, double weightKg):
    id_(id), name_(std::move(name)), weightKg_(weightKg) {}

  Pet::~Pet() = default;

  std::string Pet::species() const {
    return "unknown";
  }

  double Pet::dosageFor(const Medication& med) const {
    return weightKg_ * med.mgPerKg;
  }

  void Pet::setOwner(std::weak_ptr<Owner> owner) {
    owner_ = std::move(owner);
  }

  std::shared_ptr<Owner> Pet::owner() const {
      return owner_.lock();
  }

  // Dog constructor and methods
  Dog::Dog(int id, std::string name, double weightKg, std::string breed) : Pet(id, std::move(name), weightKg), breed_(std::move(breed)) {}


  std::string Dog::species() const {
    return "dog";
  }

  double Dog::dosageFor(const Medication& med) const {
    return weightKg() * med.mgPerKg;
  }

  // Cat constructor and methods
  Cat::Cat(int id, std::string name, double weightKg, bool indoor):
    Pet(id, std::move(name), weightKg), indoor_(indoor) {}

  std::string Cat::species() const {
    return "cat";
  }

  double Cat::dosageFor(const Medication& med) const {
    return (weightKg() * med.mgPerKg) / 2;
  }
  
  // Bird constructor and methods
  Bird::Bird(int id, std::string name, double weightKg, std::string wingspan) : Pet(id, std::move(name), weightKg), wingspan_(std::move(wingspan)) {}

  std::string Bird::species() const {
    return "bird";
  }

  double Bird::dosageFor(const Medication& med) const {
    return (weightKg() * med.mgPerKg) / 10;
  }

  
} // namespace vet