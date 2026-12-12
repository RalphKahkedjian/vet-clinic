# VetClinic

A small veterinary clinic domain model in modern C++17. It's built to practice object-oriented design, smart-pointer ownership and a Jenkins CI/CD pipeline with sanitizers.

Owners register their pets (dogs, cats, birds), vets are hired with a speciality, and appointments are scheduled and broadcast to the owners. Each species doses medication differently, and billing prices the visit.

> 🚧 Work in progress. The project is built ticket by ticket (see the roadmap below).

## Concepts practiced

| Concept | Where |
|---|---|
| Inheritance and runtime polymorphism (`virtual`, `override`) | `Pet` → `Dog`, `Cat`, `Bird` |
| Factory pattern | `PetFactory::fromCsv` returns `std::unique_ptr<Pet>` |
| Observer pattern / abstract interface | `AppointmentListener`, implemented by `Owner` |
| Multiple inheritance | `Owner` : `AppointmentListener`, `enable_shared_from_this` |
| Shared ownership | `std::shared_ptr` for owners and pets |
| Exclusive ownership | `std::unique_ptr` for appointments and factory output |
| Non-owning references | raw `const T*` in `Appointment` and the clinic's listener list |
| `enable_shared_from_this` | `Owner::adopt` links a pet back to its owner |
| Forward declarations vs includes | `Pet.h`, `Appointment.h`, `AppointmentListener.h` |
| Encapsulation and const-correctness | private state, `const` getters, `const&` returns |
| Input validation | `PetFactory` rejects malformed records |

## Design

| Class | Responsibility | Owns | Refers to (non-owning) |
|---|---|---|---|
| `Medication` | plain data: name, mg/kg, price/mg | – | – |
| `Pet` (base) | identity, weight, species-specific dosage | – | its owner |
| `Dog` / `Cat` / `Bird` | species rules (full, ½, ⅒ dose) | – | – |
| `PetFactory` | builds the right subclass from a CSV line | – | – |
| `AppointmentListener` | observer interface | – | – |
| `Owner` | adopts pets, receives booking notifications | its pets | – |
| `Vet` | name, speciality, `canTreat(pet)` | – | – |
| `Appointment` | who sees whom, when | – | pet, vet |
| `Clinic` | registers, hires, schedules, notifies | owners, pets, vets, appointments | listeners |
| `Billing` | consult fee plus medication cost | – | – |

## Project layout

```
vetclinic/
├── CMakeLists.txt
├── include/vet/      # public headers
├── src/              # implementations + main.cpp
├── tests/            # GoogleTest suites
├── data/             # sample intake file
└── ci/               # Jenkins image
```

## Build

Requirements: a C++17 compiler (GCC, Clang or MinGW), CMake 3.21+ and Ninja or Make.

```bash
cmake -S . -B build
cmake --build build
```

On Windows, this builds from the MSYS2 **UCRT64** shell.

Once the tests and CLI tickets are done:

```bash
cd build && ctest --output-on-failure       # run tests
./build/vetclinic data/intake.txt           # run the CLI
```

Sanitizer build (ASan, UBSan and LeakSanitizer; Linux/CI):

```bash
cmake -S . -B build/asan -DCMAKE_BUILD_TYPE=Debug -DVET_SANITIZE=ON
cmake --build build/asan && (cd build/asan && ctest)
```

## Intake file format

```
owner,Lina Haddad
dog,1,Rex,24.5,Labrador
cat,2,Mishmish,4.2,indoor
bird,3,Kiwi,0.09,22cm
vet,Dr. Karam,any
appt,1,Dr. Karam,09:00
```

## Roadmap

- [x] VET-1 Project skeleton
- [x] VET-2 `Medication`
- [x] VET-3 `Pet` base class
- [x] VET-4 `Dog`, `Cat`, `Bird`
- [x] VET-5 `PetFactory`
- [x] VET-6 `AppointmentListener`
- [x] VET-7 `Vet` + `Appointment`
- [x] VET-8 `Owner`
- [ ] VET-9 `Clinic`
- [ ] VET-10 `Billing`
- [ ] VET-11 CLI (`main.cpp`) + sample data
- [ ] VET-12 GoogleTest suite
- [ ] VET-13 Jenkins pipeline: Build → Test → Sanitizers → Package → Archive
- [ ] VET-14 Debug until the pipeline is green with zero sanitizer findings

## CI/CD

The Jenkins pipeline will build in Release, run the unit tests with JUnit reporting, rebuild with AddressSanitizer, UBSan and LeakSanitizer, then package and archive the binary. The goal is a pipeline that is *actually* green: every test passes, and the sanitizer log contains no errors.
