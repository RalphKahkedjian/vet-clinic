#pragma once

namespace vet
{

  class Appointment;

  class AppointmentListener
  {
    public:
      virtual ~AppointmentListener() = default;
      virtual void onScheduled(const Appointment& appt) = 0;
  };

} // namespace vet