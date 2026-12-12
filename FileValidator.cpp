#include "FileValidator.h"
#include <fstream>
#include <sstream>

std::string FileValidator::unquote(const std::string& s) {
    if (s.size() < 2 || s.front() != '"' || s.back() != '"') return "";
    return s.substr(1, s.size() - 2);
}

uint32_t FileValidator::computeCRC32(const std::string& data) {
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char byte : data) {
        crc ^= static_cast<uint32_t>(byte);
        for (int i = 0; i < 8; ++i) {
            if (crc & 1u) {
                crc = (crc >> 1) ^ 0xEDB88320u;
            }
            else {
                crc >>= 1;
            }
        }
    }
    return ~crc;
}

bool FileValidator::validateSignature(const std::string& signature) {
    return signature == EXPECTED_SIGNATURE;
}

bool FileValidator::validateVersion(int version) {
    return version == CURRENT_VERSION;
}

bool FileValidator::validateChecksum(const std::string& payload, uint32_t expectedChecksum) {
    return computeCRC32(payload) == expectedChecksum;
}

bool FileValidator::validateSignature(std::istream& file) {
    if (!file.good()) return false;

    std::string line;
    if (!std::getline(file, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "{") return false;

    if (!std::getline(file, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();

    std::istringstream iss(line);
    std::string key, valRaw;
    if (!(iss >> key >> valRaw)) return false;
    if (key != "\"signature\":" || valRaw.size() < 3 || valRaw.back() != ',') return false;

    valRaw.pop_back();
    return validateSignature(unquote(valRaw));
}

bool FileValidator::validateVersion(std::istream& file) {
    if (!file.good()) return false;

    std::string line;
    if (!std::getline(file, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();

    std::istringstream iss(line);
    std::string key, verRaw;
    if (!(iss >> key >> verRaw)) return false;
    if (key != "\"version\":" || verRaw.size() < 2 || verRaw.back() != ',') return false;

    verRaw.pop_back();
    try {
        size_t idx = 0;
        int version = std::stoi(verRaw, &idx);
        if (idx != verRaw.size()) return false;
        return validateVersion(version);
    }
    catch (...) {
        return false;
    }
}

bool FileValidator::validateChecksum(std::istream& file) {
    if (!file.good()) return false;

    std::string line;
    if (!std::getline(file, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();

    std::istringstream iss(line);
    std::string key, crcRaw;
    if (!(iss >> key >> crcRaw)) return false;
    if (key != "\"checksum\":" || crcRaw.size() < 2 || crcRaw.back() != ',') return false;

    crcRaw.pop_back();
    if (crcRaw.empty() || crcRaw[0] == '-') return false;

    uint32_t expectedCrc = 0;
    try {
        size_t idx = 0;
        unsigned long val = std::stoul(crcRaw, &idx);
        if (idx != crcRaw.size()) return false;
        expectedCrc = static_cast<uint32_t>(val);
    }
    catch (...) {
        return false;
    }

    std::ostringstream payloadBuf;
    bool closed = false;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "}") {
            closed = true;
            break;
        }
        payloadBuf << line << '\n';
    }

    if (!closed) return false;
    return validateChecksum(payloadBuf.str(), expectedCrc);
}

bool FileValidator::validate(const std::string& filename) {
    if (filename.empty()) return false;

    std::ifstream file(filename, std::ios::in | std::ios::binary);
    if (!file.is_open()) return false;

    return validateSignature(file) && validateVersion(file) && validateChecksum(file);
}