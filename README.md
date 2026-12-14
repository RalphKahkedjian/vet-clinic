# VetClinic

A veterinary clinic system in modern C++17, built to practice object-oriented design, smart-pointer ownership and a Jenkins CI/CD pipeline with sanitizers.

Owners register their dogs, cats and birds. The clinic hires vets by speciality and only books a pet with a vet who can treat its species. Owners are notified when their pet is booked, each species gets its own medication dose, and every visit is billed with a consult fee plus the medication cost.

**Status:** complete. All 14 tests pass in Release and under AddressSanitizer, UBSan and LeakSanitizer in Jenkins.

## Concepts practiced

| Concept | Where |
|---|---|
| Inheritance and runtime polymorphism (`virtual`, `override`) | `Pet` → `Dog`, `Cat`, `Bird` |
| Virtual destructor in a polymorphic base | `Pet`, `AppointmentListener` |
| Factory pattern | `PetFactory::fromCsv` returns `std::unique_ptr<Pet>` |
| Observer pattern / abstract interface | `AppointmentListener`, implemented by `Owner` |
| Multiple inheritance | `Owner` : `AppointmentListener`, `enable_shared_from_this` |
| Shared ownership | `std::shared_ptr` for owners and pets |
| Exclusive ownership | `std::unique_ptr` for vets, appointments and factory output |
| Observing without owning | `std::weak_ptr` from a pet back to its owner |
| Non-owning raw pointers | `const T*` in `Appointment` and the clinic's listener list |
| `enable_shared_from_this` | `Owner::adopt` hands a pet a `shared_ptr` to its owner |
| Forward declarations vs includes | `Pet.h`, `Appointment.h`, `AppointmentListener.h` |
| Encapsulation and const-correctness | private state, `const` getters, `const&` returns |
| Input validation | `PetFactory` and `Clinic` reject bad records with exceptions |

## Design

| Class | Responsibility | Owns | Refers to (non-owning) |
|---|---|---|---|
| `Medication` | plain data: name, mg/kg, price/mg | – | – |
| `Pet` (base) | identity, weight, species-specific dosage | – | its owner (`weak_ptr`) |
| `Dog` / `Cat` / `Bird` | species rules (full, ½, ⅒ dose) | – | – |
| `PetFactory` | builds the right subclass from a CSV line | – | – |
| `AppointmentListener` | observer interface | – | – |
| `Owner` | adopts pets, receives booking notifications | its pets (`shared_ptr`) | – |
| `Vet` | name, speciality, `canTreat(pet)` | – | – |
| `Appointment` | who sees whom, and when | – | pet, vet (raw pointers) |
| `Clinic` | registers, hires, schedules, notifies | owners and pets (`shared_ptr`), vets and appointments (`unique_ptr`) | listeners |
| `Billing` | consult fee plus medication cost | – | – |

## Project layout

```
vet-clinic/
├── CMakeLists.txt
├── Jenkinsfile
├── .gitattributes     # forces LF line endings in the repo
├── include/vet/       # public headers
├── src/               # implementations + main.cpp
├── tests/             # GoogleTest suites
├── data/              # sample intake file
└── ci/                # Jenkins image with the C++ toolchain
```

## Build and run

Requirements: a C++17 compiler (GCC, Clang or MinGW), CMake 3.21+, and GoogleTest. On Windows, build from the MSYS2 **UCRT64** shell.

```bash
cmake -S . -B build
cmake --build build
./build/vetclinic data/intake.txt              # run the CLI
cd build && ctest --output-on-failure          # run the 14 tests
```

Sanitizer build (AddressSanitizer, UBSan and LeakSanitizer). It needs Linux, so it runs in CI:

```bash
cmake -S . -B build/asan -DCMAKE_BUILD_TYPE=Debug -DVET_SANITIZE=ON
cmake --build build/asan && (cd build/asan && ctest --output-on-failure)
```

### Sample output

```
== Schedule ==
09:00    Rex       with Dr. Karam  est. $36.96
09:30    Mishmish  with Dr. Karam  est. $35.17
10:00    Kiwi      with Dr. Fares  est. $35.00
10:30    Mishmish  with Dr. Nassar  est. $35.17

3 patients, 4 appointments
```

## Intake file format

One record per line; lines starting with `#` are comments.

```
owner,Lina Haddad               # the pets that follow belong to this owner
dog,1,Rex,24.5,Labrador         # species,id,name,kg,extra
cat,2,Mishmish,4.2,indoor
bird,3,Kiwi,0.09,22cm
vet,Dr. Karam,any               # name,speciality (or "any")
appt,1,Dr. Karam,09:00          # petId,vetName,slot
```

## CI/CD pipeline

The Jenkins pipeline (`Jenkinsfile`) runs on a Linux agent:

1. **Checkout** gets the code and prints the toolchain versions.
2. **Build (Release)** makes an optimized build.
3. **Unit Tests** runs all 14 tests and publishes a JUnit report to Jenkins.
4. **Sanitizers** rebuilds with ASan, UBSan and LSan and runs every test again. Any sanitizer finding fails the build.
5. **Package** puts the binary and the sample data into a `.tar.gz`.
6. **Archive** attaches that file to the build page.

## Bugs I found and fixed

The code compiled cleanly with `-Wall -Wextra` from the start, so none of these showed up as warnings. Each one was only visible at a specific layer: running the program, reading its output, a unit test, cross-platform CI or a sanitizer.

| # | Bug | Kind | Caught by |
|---|---|---|---|
| 1 | Used a pet's `unique_ptr` after `std::move` | use-after-move | running the CLI (segfault) |
| 2 | Appointments pointed into a vector that reallocated | dangling pointer | reading the output |
| 3 | `Billing` copied a `Cat` into a plain `Pet` | object slicing | checking the math by hand |
| 4 | Owner and pet kept each other alive | `shared_ptr` reference cycle (leak) | a unit test |
| 5 | Windows `\r\n` line endings broke parsing on Linux | platform difference | CI on Linux |
| 6 | Jenkins looked for test reports in the wrong folder | pipeline config | reading the CI log |
| 7 | `\|\| echo` turned failed sanitizer runs green | pipeline config | reading the CI log |
| 8 | `Pet` had no virtual destructor | undefined behavior | AddressSanitizer |

1. **Use-after-move.** `main` moved the pet's `unique_ptr` into `registerPet`, then printed through it. A moved-from `unique_ptr` is null, so the program crashed. **Fix:** use the `const Pet&` that `registerPet` returns.
2. **Dangling pointer after reallocation.** Vets were stored by value in a `std::vector<Vet>`, and appointments kept raw pointers to them. Hiring more vets grew the vector, which moved every `Vet` to a new memory block, so early appointments pointed into freed memory and printed empty names. **Fix:** store `std::unique_ptr<Vet>`, so each vet keeps a stable heap address no matter how the vector grows.
3. **Object slicing.** `Billing::medicationCost` took a `Pet` by value. Passing a `Cat` copied only its `Pet` part, so `Pet::dosageFor` ran instead of `Cat::dosageFor`, and cats and birds were billed at the full dog dose. **Fix:** take `const Pet&`. Virtual dispatch only works through references and pointers.
4. **Reference cycle.** `Owner` held `shared_ptr<Pet>` and `Pet` held `shared_ptr<Owner>`, so neither reference count could reach zero and both leaked when the clinic closed. A test using `weak_ptr::expired()` caught it. **Fix:** the pet only observes its owner through a `std::weak_ptr`, and `owner()` uses `lock()`.
5. **CRLF line endings.** `intake.txt` was committed with Windows line endings. On Linux, `std::getline` leaves the `\r`, so `"any\r" != "any"` and the clinic refused valid bookings. It passed on Windows and failed only in CI. **Fix:** strip a trailing `\r` after each `getline`, and add `.gitattributes` with `* text=auto eol=lf`.
6. **Missing test report.** ctest wrote `build/release/test-results/junit.xml`, but the `junit` step searched `build/**/reports/`, and `allowEmptyResults: true` hid the mismatch. **Fix:** point the step at the real path and drop `allowEmptyResults`, so a missing report fails the build.
7. **A pipeline that lied.** `ctest ... || echo "..."` replaced ctest's failing exit code with `echo`'s success. Jenkins reported SUCCESS while 13 of 14 tests were crashing under the sanitizers, and it still shipped the artifact. **Fix:** remove `|| echo`, so a failing test fails the stage.
8. **Missing virtual destructor.** Pets are created as `Dog`, `Cat` or `Bird` but deleted through `Pet*`. Without `virtual ~Pet()`, only the `Pet` part was destroyed, which is undefined behavior. It passed silently in every normal build. ASan reported `new-delete-type-mismatch` (a 104-byte `Bird` freed as a 72-byte `Pet`). **Fix:** `virtual ~Pet();`.
