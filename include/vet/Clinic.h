#pragma once

#include <memory>
#include <string>
#include <vector>

#include "vet/Appointment.h"
#include "vet/AppointmentListener.h"
#include "vet/Owner.h"
#include "vet/Pet.h"
#include "vet/Vet.h"

namespace vet
{

  class Clinic
  {
    private:
      std::vector<std::shared_ptr<Owner>> owners_;
      std::vector<std::shared_ptr<Pet>> pets_;
      std::vector<std::unique_ptr<Vet>> vets_;
      std::vector<std::unique_ptr<Appointment>> appointments_;
      std::vector<AppointmentListener*> listeners_;
      int nextAppointmentId_ = 1;

    public:
      std::shared_ptr<Owner> addOwner(std::string name);

      const Pet& registerPet(std::unique_ptr<Pet> pet, const std::shared_ptr<Owner>& owner);

      const Vet& hireVet(std::string name, std::string speciality);

      const Appointment& schedule(int petId, const std::string& vetName, std::string slot);

      void subscribe(AppointmentListener* listener);

      const Pet* findPet(int id) const;

      const Vet* findVet(const std::string& name) const;

      const std::vector<std::unique_ptr<Appointment>>& appointments() const {
        return appointments_;
      }

      std::size_t petCount() const {
        return pets_.size();
      }
  };

} // namespace vet