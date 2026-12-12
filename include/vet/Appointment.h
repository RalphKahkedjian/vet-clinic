#pragma once

#include <string>
#include <utility>

namespace vet
{

  class Pet;
  class Vet;

  class Appointment
  {
    private:
      int id_;
      const Pet* pet_;
      const Vet* vet_;
      std::string slot_;
    
    public:
      Appointment(int id, const Pet* pet, const Vet* vet, std::string slot) : id_(id), pet_(pet), vet_(vet), slot_(std::move(slot)) {}

      int id() const {
        return id_;
      }
      
      const std::string& slot() const {
        return slot_;
      }

      const Pet* pet() const {
        return pet_;
      }

      const Vet* vet() const {
        return vet_;
      }
  };

} // namespace vet