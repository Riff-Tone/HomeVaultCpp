cmake_minimum_required(VERSION 4.0)
project(HomeVaultCpp)

set(CMAKE_CXX_STANDARD 20)

add_executable(HomeVaultCpp main.cpp
        Database.h
        users_t.h
        files_t.h
        HomeVaultAPI.cpp
        HomeVaultAPI.h
        UserRepository.cpp
        UserRepository.h)

add_subdirectory(/Library/ProgramingDependencies/libpqxx libpqxx-build)
target_link_libraries(HomeVaultCpp PRIVATE pqxx)

add_subdirectory(/Library/ProgramingDependencies/json nlohmann-build)
target_link_libraries(HomeVaultCpp PRIVATE nlohmann_json::nlohmann_json)

include_directories(/Library/ProgramingDependencies/hash-library)
target_sources(HomeVaultCpp PRIVATE /Library/ProgramingDependencies/hash-library/sha256.cpp)
