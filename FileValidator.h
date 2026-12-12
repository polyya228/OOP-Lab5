#pragma once
#include <string>
#include <istream>
#include <cstdint>

class FileValidator {
private:
    static std::string unquote(const std::string& s);

public:
    static constexpr const char* EXPECTED_SIGNATURE = "GAME_SAVE_V1";
    static constexpr int CURRENT_VERSION = 1;

    static uint32_t computeCRC32(const std::string& data);

    static bool validate(const std::string& filename);
    static bool validateSignature(std::istream& file);
    static bool validateVersion(std::istream& file);
    static bool validateChecksum(std::istream& file);

    // Перегрузки для обратной совместимости (используются в GameEngine::restore)
    static bool validateSignature(const std::string& signature);
    static bool validateVersion(int version);
    static bool validateChecksum(const std::string& payload, uint32_t expectedChecksum);
};