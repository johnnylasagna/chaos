#include "chaos/vm/bus.hpp"

namespace Chaos {

Bus::Bus(Memory &ram_, Memory &video_, Memory &chars_, Disk &disk_) : ram(ram_), video(video_), chars(chars_), disk(disk_) {};

std::expected<size_t, Error> Bus::copyFromDisk(std::uint64_t diskAddress, std::uint64_t memoryAddress, std::size_t size) {
	if (diskAddress > DiskSize || size > DiskSize - diskAddress) {
		return std::unexpected(Error{DiskError::ReadOutOfBounds, std::to_string(diskAddress)});
	}

	if (memoryAddress > MemorySize || size > MemorySize - memoryAddress) {
		return std::unexpected(Error{MemoryError::WriteOutOfBounds, std::to_string(memoryAddress)});
	}

	for (std::size_t i = 0; i < size; ++i) {
		auto readResult = disk.read<std::uint8_t>(diskAddress + i);

		if (!readResult) {
			return std::unexpected(readResult.error());
		}

		auto writeResult = write<std::uint8_t>(memoryAddress + i, readResult.value());

		if (!writeResult) {
			return std::unexpected(writeResult.error());
		}
	}

	return size;
}

std::expected<size_t, Error> Bus::copyToDisk(std::uint64_t memoryAddress, std::uint64_t diskAddress, std::size_t size) {
	if (diskAddress > DiskSize || size > DiskSize - diskAddress) {
		return std::unexpected(Error{DiskError::WriteOutOfBounds, std::to_string(diskAddress)});
	}

	if (memoryAddress > MemorySize || size > MemorySize - memoryAddress) {
		return std::unexpected(Error{MemoryError::ReadOutOfBounds, std::to_string(memoryAddress)});
	}

	for (std::size_t i = 0; i < size; ++i) {
		auto readResult = read<std::uint8_t>(memoryAddress + i);

		if (!readResult) {
			return std::unexpected(readResult.error());
		}

		auto writeResult = disk.write<std::uint8_t>(diskAddress + i, readResult.value());

		if (!writeResult) {
			return std::unexpected(writeResult.error());
		}
	}

	return size;
}

} // namespace Chaos