#pragma once
#include <vector>
#include <fstream>
#include <filesystem>
struct ReadFile {
	static std::vector<char> readFile(const char* filename) {
		std::ifstream file(filename, std::ios::ate | std::ios::binary);
		if (!file) throw std::runtime_error("Failed to open file");
		std::streamsize fileSize = file.tellg();
		if (fileSize < 0) throw std::runtime_error("Failed to get file size");
		std::vector<char> buffer(fileSize);
		file.seekg(0);
		file.read(buffer.data(), fileSize);
		file.close();
		return buffer;
	}
};