#include <gtest/gtest.h>

#include "vet/Clinic.h"
#include "vet/PetFactory.h"

using namespace vet;

class ClinicTest : public ::testing::Test {
protected:
    Clinic clinic;
    std::shared_ptr<Owner> lina;

    void SetUp() override {
        lina = clinic.addOwner("Lina Haddad");
        clinic.registerPet(PetFactory::fromCsv("dog,1,Rex,24.5,Labrador"), lina);
        clinic.registerPet(PetFactory::fromCsv("cat,2,Mishmish,4.2,indoor"), lina);
    }
};

TEST_F(ClinicTest, SchedulesAndNotifiesOwner) {
    clinic.hireVet("Dr. Karam", "any");
    clinic.schedule(1, "Dr. Karam", "09:00");

    ASSERT_EQ(lina->inbox().size(), 1u);
    EXPECT_EQ(lina->inbox()[0], "Rex booked with Dr. Karam at 09:00");
}

TEST_F(ClinicTest, RefusesWrongSpeciality) {
    clinic.hireVet("Dr. Nassar", "cat");
    EXPECT_THROW(clinic.schedule(1, "Dr. Nassar", "09:00"), std::invalid_argument);
}

TEST_F(ClinicTest, RejectsDuplicatePetId) {
    EXPECT_THROW(
        clinic.registerPet(PetFactory::fromCsv("dog,1,Clone,10,Mutt"), lina),
        std::invalid_argument);
}

TEST_F(ClinicTest, AppointmentStillPointsAtItsVetAfterHiring) {
    clinic.hireVet("Dr. Karam", "any");
    const Appointment& appt = clinic.schedule(1, "Dr. Karam", "09:00");

    for (const char* n : {"Dr. Nassar", "Dr. Aoun", "Dr. Fares", "Dr. Khoury",
                          "Dr. Matar", "Dr. Saad", "Dr. Rizk"})
        clinic.hireVet(n, "any");

    EXPECT_EQ(appt.vet()->name(), "Dr. Karam");
}