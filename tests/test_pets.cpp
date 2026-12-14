#include <gtest/gtest.h>

#include "vet/PetFactory.h"

using namespace vet;

TEST(PetFactory, BuildsTheRightSubclass) {
    auto dog = PetFactory::fromCsv("dog,1,Rex,24.5,Labrador");
    auto cat = PetFactory::fromCsv("cat,2,Mishmish,4.2,indoor");
    auto bird = PetFactory::fromCsv("bird,3,Kiwi,0.09,22cm");

    EXPECT_EQ(dog->species(), "dog");
    EXPECT_EQ(cat->species(), "cat");
    EXPECT_EQ(bird->species(), "bird");
    EXPECT_EQ(dynamic_cast<Dog&>(*dog).breed(), "Labrador");
    EXPECT_TRUE(dynamic_cast<Cat&>(*cat).indoor());
}

TEST(PetFactory, RejectsGarbage) {
    EXPECT_THROW(PetFactory::fromCsv("hamster,9,Bob,0.1,x"), std::invalid_argument);
    EXPECT_THROW(PetFactory::fromCsv("dog,1,Rex"), std::invalid_argument);
}

TEST(Dosage, SpeciesSpecificScaling) {
    const Medication med{"meloxicam", 0.1, 0.80};
    auto dog = PetFactory::fromCsv("dog,1,Rex,20,Labrador");
    auto cat = PetFactory::fromCsv("cat,2,Mishmish,4,indoor");
    auto bird = PetFactory::fromCsv("bird,3,Kiwi,0.5,22cm");

    EXPECT_DOUBLE_EQ(dog->dosageFor(med), 2.0);
    EXPECT_DOUBLE_EQ(cat->dosageFor(med), 0.2);
    EXPECT_DOUBLE_EQ(bird->dosageFor(med), 0.005);
}