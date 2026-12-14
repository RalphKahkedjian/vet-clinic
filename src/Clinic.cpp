#include "vet/Clinic.h"
#include <stdexcept>
#include <utility>

namespace vet 
{
  std::shared_ptr<Owner> Clinic::addOwner(std::string name)
  {
    std::shared_ptr<Owner> owner = std::make_shared<Owner>(std::move(name));
    owners_.push_back(owner);
    
    Owner* raw = owner.get();
    subscribe(raw);
    return owner;
  }

  const Pet& Clinic::registerPet(std::unique_ptr<Pet> pet, const std::shared_ptr<Owner>& owner)
  {
    if (pet == nullptr) {
      throw std::invalid_argument("registerPet: null pet");
    }

    if (findPet(pet->id())) {
      throw std::invalid_argument("registerPet: duplicate id");
    }

    std::shared_ptr<Pet> sharedPet = std::move(pet);

    if (owner != nullptr) {
      owner->adopt(sharedPet);
    }

    pets_.push_back(sharedPet);

    return *pets_.back();
  }

  const Vet& Clinic::hireVet(std::string name, std::string speciality)
  {
    vets_.push_back(std::make_unique<Vet>(std::move(name), std::move(speciality)));
    return *vets_.back();
  }

  const Appointment& Clinic::schedule(int petId, const std::string& vetName, std::string slot)
  {

    const Pet* pet = findPet(petId);
    if(pet == nullptr) {
      throw std::invalid_argument("schedule: unknown pet");
    }

    const Vet* vet = findVet(vetName);
    if (vet == nullptr) {
      throw std::invalid_argument("schedule: unknown vet");
    }

    if (!vet->canTreat(*pet)) {
      throw std::invalid_argument(vet->name() + " cannot treat " + pet->species());
    }

    std::unique_ptr<Appointment> appointment = std::make_unique<Appointment>(nextAppointmentId_++, pet, vet, std::move(slot));

    appointments_.push_back(std::move(appointment));

    const Appointment& appt = *appointments_.back();

    for (AppointmentListener* listener: listeners_)
    {
      listener->onScheduled(appt);
    }

    return appt;
  }


  void Clinic::subscribe(AppointmentListener* listener)
  {
    listeners_.push_back(listener);
  }

  const Pet* Clinic::findPet(int id) const
  {
    for (const auto& p: pets_) {
      if (p->id() == id) {
        return p.get();
      }
    }

    return nullptr;
  }

  const Vet* Clinic::findVet(const std::string& name) const
  {
    for (const auto& v: vets_) {
      if (v->name() == name) {
        return v.get();
      }
    }

    return nullptr;
  }
} // namespace vet

