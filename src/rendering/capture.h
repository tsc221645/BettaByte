#pragma once
#include <filesystem>
#include <string>
namespace bettabyte::rendering {
bool save_capture(const std::filesystem::path &destination, std::string &error);
std::filesystem::path personal_capture_path();
} // namespace bettabyte::rendering
