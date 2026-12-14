#include <gtest/gtest.h>

#include "vet/Clinic.h"
#include "vet/PetFactory.h"

using namespace vet;

// When the Clinic goes away, nothing it registered should outlive it.
TEST(Ownership, ClinicTeardownReleasesPetsAndOwners) {
    std::weak_ptr<Owner> watchOwner;
    std::weak_ptr<Pet> watchPet;
    {
        Clinic clinic;
        auto omar = clinic.addOwner("Omar Saleh");
        clinic.registerPet(PetFactory::fromCsv("bird,3,Kiwi,0.09,22cm"), omar);
        watchOwner = omar;
        watchPet = omar->pets().front();
    }
    EXPECT_TRUE(watchPet.expired()) << "Pet leaked after Clinic destruction";
    EXPECT_TRUE(watchOwner.expired()) << "Owner leaked after Clinic destruction";
}

TEST(Ownership, PetKnowsItsOwner) {
    Clinic clinic;
    auto omar = clinic.addOwner("Omar Saleh");
    const Pet& kiwi =
        clinic.registerPet(PetFactory::fromCsv("bird,3,Kiwi,0.09,22cm"), omar);
    ASSERT_TRUE(kiwi.owner());
    EXPECT_EQ(kiwi.owner()->name(), "Omar Saleh");
}

TEST(Ownership, FactoryPetCanBeDiscarded) {
    // Built, inspected, thrown away - e.g. a rejected intake record.
    std::unique_ptr<Pet> p = PetFactory::fromCsv("dog,7,Bruno,30,Rottweiler");
    EXPECT_EQ(p->name(), "Bruno");
}