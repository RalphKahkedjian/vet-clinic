#include "vet/Pet.h"
#include <utility>

namespace vet
{
  Pet::Pet(int id, std::string name, double weightKg):
    id_(id), name_(std::move(name)), weightKg_(weightKg) {}

  Pet::~Pet() = default;

  std::string Pet::species() const {
    return "unknown";
  }

  double Pet::dosageFor(const Medication& med) const {
    return weightKg_ * med.mgPerKg;
  }

  void Pet::setOwner(std::shared_ptr<Owner> owner) {
    owner_ = std::move(owner);
  }

  std::shared_ptr<Owner> Pet::owner() const {
    return owner_;
  }
} // namespace vet