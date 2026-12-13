#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "vet/Billing.h"
#include "vet/Clinic.h"
#include "vet/PetFactory.h"

using namespace vet;

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: vetclinic <intake-file>\n";
        return 2;
    }

    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "cannot open " << argv[1] << "\n";
        return 2;
    }

    Clinic clinic;
    std::shared_ptr<Owner> currentOwner;
    std::string line;
    int lineNo = 0;

    while (std::getline(in, line)) {
        ++lineNo;
        if (line.empty() || line[0] == '#') continue;

        const std::string kind = line.substr(0, line.find(','));

        try {
            if (kind == "owner") {
                currentOwner = clinic.addOwner(line.substr(6));
                std::cout << "owner  " << currentOwner->name() << "\n";
            } else if (kind == "vet") {
                const std::string rest = line.substr(4);
                const auto comma = rest.find(',');
                clinic.hireVet(rest.substr(0, comma), rest.substr(comma + 1));
                std::cout << "hired  " << rest.substr(0, comma) << "\n";
            } else if (kind == "appt") {
                const std::string rest = line.substr(5);
                const auto c1 = rest.find(',');
                const auto c2 = rest.find(',', c1 + 1);
                const int petId = std::stoi(rest.substr(0, c1));
                clinic.schedule(petId, rest.substr(c1 + 1, c2 - c1 - 1),
                                rest.substr(c2 + 1));
            } else {
                const Pet& pet =
                    clinic.registerPet(PetFactory::fromCsv(line), currentOwner);
                std::cout << "admit  " << pet.species() << " '" << pet.name()
                          << "'\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "line " << lineNo << ": " << e.what() << "\n";
            return 1;
        }
    }

    const Medication meloxicam{"meloxicam", 0.1, 0.80};

    std::cout << "\n== Schedule ==\n";
    for (const auto& a : clinic.appointments()) {
        std::cout << std::left << std::setw(8) << a->slot() << " "
                  << std::setw(9) << a->pet()->name() << " with "
                  << a->vet()->name() << "  est. $" << std::fixed
                  << std::setprecision(2)
                  << Billing::visitTotal(*a->pet(), meloxicam) << "\n";
    }

    std::cout << "\n" << clinic.petCount() << " patients, "
              << clinic.appointments().size() << " appointments\n";
    return 0;
}