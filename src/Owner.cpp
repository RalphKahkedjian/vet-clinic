#include "vet/Owner.h"
#include "vet/Appointment.h"
#include "vet/Pet.h"
#include "vet/Vet.h"
#include <utility>

namespace vet
{
  Owner::Owner(std::string name) :
    name_(std::move(name)) {}

  void Owner::adopt(std::shared_ptr<Pet> pet) {
    pet->setOwner(shared_from_this());
    pets_.push_back(std::move(pet));
  }

  void Owner::onScheduled(const Appointment& appt) {

    for (const auto& p: pets_) {
      if (p.get() == appt.pet()) {
        inbox_.push_back(appt.pet()->name() + " booked with " + appt.vet()->name() + " at " + appt.slot());
      }
    }
  }

} // namespace vet