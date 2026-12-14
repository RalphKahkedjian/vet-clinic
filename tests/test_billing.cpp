#include <gtest/gtest.h>

#include "vet/Billing.h"
#include "vet/PetFactory.h"

using namespace vet;

TEST(Billing, DogMedicationCost) {
    const Medication med{"amoxicillin", 10.0, 0.25};
    auto dog = PetFactory::fromCsv("dog,1,Rex,20,Labrador");
    EXPECT_DOUBLE_EQ(Billing::medicationCost(*dog, med), 50.0);
}

TEST(Billing, CatMedicationCost) {
    const Medication med{"amoxicillin", 10.0, 0.25};
    auto cat = PetFactory::fromCsv("cat,2,Mishmish,4,indoor");
    // 4kg * 10mg/kg * 0.5 (feline) = 20mg -> $5.00
    EXPECT_DOUBLE_EQ(Billing::medicationCost(*cat, med), 5.0);
}

TEST(Billing, VisitTotalIncludesConsultFee) {
    const Medication med{"amoxicillin", 10.0, 0.25};
    auto bird = PetFactory::fromCsv("bird,3,Kiwi,0.4,22cm");
    // 0.4 * 10 * 0.1 = 0.4mg -> $0.10 + $35 consult
    EXPECT_DOUBLE_EQ(Billing::visitTotal(*bird, med), 35.10);
}