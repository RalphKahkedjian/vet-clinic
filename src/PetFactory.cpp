#include "vet/PetFactory.h"
#include <sstream>
#include <stdexcept>
#include <vector>

namespace vet
{
  namespace
  {
    // helper split function
    std::vector<std::string> split(const std::string& line, char sep) {

      std::stringstream ss(line);
      std::string field;
      std::vector<std::string> out;

      while (std::getline(ss, field, sep)) {
        out.push_back(field);
      }

      return out;
    }

  }

  std::unique_ptr<Pet> PetFactory::fromCsv(const std::string& line) {
    
    std::vector<std::string> f = split(line, ',');

    if (f.size() != 5) {
      throw std::invalid_argument("bad pet record: " + line);
    }

    const std::string& kind = f[0];
    const int id = std::stoi(f[1]);
    const std::string& name = f[2];
    const double kg = std::stod(f[3]);

    if (kind == "dog") {
      return std::make_unique<Dog>(id, name, kg, f[4]);
    }

    if (kind == "cat") {
      return std::make_unique<Cat>(id, name, kg, f[4] == "indoor"); 
    }

    if (kind == "bird") {
      return std::make_unique<Bird>(id, name, kg, f[4]); 
    }

    throw std::invalid_argument("unknown species: " + kind);
  }

} // namespace vet