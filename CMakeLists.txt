cmake_minimum_required(VERSION 3.21)
project(VetClinic LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

option(VET_SANITIZE "Build with AddressSanitizer + UBSan (LeakSanitizer included)" OFF)

if(VET_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
  add_link_options(-fsanitize=address,undefined)
endif()

# library
add_library(vetcore STATIC 
  src/Pet.cpp 
  src/PetFactory.cpp 
  src/Owner.cpp 
  src/Clinic.cpp 
  src/Billing.cpp
)
target_include_directories(vetcore PUBLIC include)

# CLI
add_executable(vetclinic src/main.cpp)
target_link_libraries(vetclinic PRIVATE vetcore)

# tests
enable_testing()
find_package(GTest REQUIRED)

add_executable(vet_tests
  tests/test_pets.cpp
  tests/test_billing.cpp
  tests/test_clinic.cpp
  tests/test_ownership.cpp
)
target_link_libraries(vet_tests PRIVATE vetcore GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(vet_tests)

add_test(NAME smoke_intake COMMAND vetclinic ${CMAKE_SOURCE_DIR}/data/intake.txt)