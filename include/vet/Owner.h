#pragma once 

#include <memory>
#include <string>
#include <vector>

#include "vet/AppointmentListener.h"

namespace vet
{

  class Pet;

  class Owner: public AppointmentListener, public std::enable_shared_from_this<Owner>
  {
    private:
      std::string name_;
      std::vector<std::shared_ptr<Pet>> pets_;
      std::vector<std::string> inbox_;

    public:
      explicit Owner(std::string name);
      
      const std::string& name() const {
        return name_;
      }

      void adopt(std::shared_ptr<Pet> pet);

      const std::vector<std::shared_ptr<Pet>>& pets() const {
        return pets_;
      }

      void onScheduled(const Appointment& appt) override;
      
      const std::vector<std::string>& inbox() const {
        return inbox_;
      }
  };
} // namespace vet