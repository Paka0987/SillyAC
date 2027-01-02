#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace Silly::ModChecker {
    struct Sign {
        std::string mod;
        std::string proof;
        bool sure = true;

        std::string Label() const { return sure ? mod : "Maybe " + mod; }
    };

    struct Person {
        std::uint32_t id = 0;
        std::string name;
        std::vector<Sign> signs;

        std::string Summary() const;
    };

    bool Running();
    std::vector<Person> People();
    void Open(std::uint32_t id);
    std::uint32_t Opened();
    void Register();
}
