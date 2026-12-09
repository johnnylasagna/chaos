#pragma once

#include <expected>
#include <cstdint>
#include <fstream>
#include <vector>

#include "chaos/common/errors.hpp"

namespace Chaos {

inline constexpr size_t DiskSize = 4 * 1024 * 1024; // 4 MB

enum class DiskError { FileNotFound, ReadOutOfBounds, WriteOutOfBounds, ReadError, WriteError };

class Disk {
  public:
	Disk(const std::string &path_);

	std::expected<void, Error> init();

	template <typename T> std::expected<T, Error> read(uint64_t address);
	template <typename T> std::expected<void, Error> write(uint64_t address, T value);

  private:
	std::fstream file;
	std::string path;
};

template <typename T> std::expected<T, Error> Disk::read(uint64_t address) {
	size_t numBytes = sizeof(T);

	if (address > DiskSize || numBytes > DiskSize - address) {
		return std::unexpected(Error{DiskError::ReadOutOfBounds, std::to_string(address)});
	}

	char buffer[numBytes];

	file.clear();

	file.seekg(static_cast<std::streamoff>(address), std::ios::beg);

	if (!file) {
		return std::unexpected(Error{DiskError::ReadError, "seekg failed: " + std::to_string(address)});
	}

	file.read(buffer, static_cast<std::streamsize>(numBytes));

	if (!file) {
		return std::unexpected(Error{DiskError::ReadError, "read failed: " + std::to_string(address)});
	}

	using U = std::make_unsigned_t<T>;
	U result = 0;

	for (size_t i = 0; i < numBytes; i++) {
		result = (result << 8) | static_cast<unsigned char>(buffer[i]);
	}

	return static_cast<T>(result);
}

template <typename T> std::expected<void, Error> Disk::write(uint64_t address, T value) {
	size_t numBytes = sizeof(T);

	if (address > DiskSize || numBytes > DiskSize - address) {
		return std::unexpected(Error{DiskError::WriteOutOfBounds, std::to_string(address)});
	}

	using U = std::make_unsigned_t<T>;
	U v = static_cast<U>(value);
	char buffer[numBytes];

	for (size_t i = 0; i < numBytes; i++) {
		buffer[numBytes - 1 - i] = static_cast<char>(v & 0xFF);
		v >>= 8;
	}

	file.clear();
	file.seekp(static_cast<std::streamoff>(address), std::ios::beg);

	if (!file) {
		return std::unexpected(Error{DiskError::WriteError, "seekp failed: " + std::to_string(address)});
	}

	file.write(buffer, static_cast<std::streamsize>(numBytes));

	if (!file) {
		return std::unexpected(Error{DiskError::WriteError, "write failed: " + std::to_string(address)});
	}

	return {};
}

} // namespace Chaos