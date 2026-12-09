#include "chaos/vm/disk.hpp"

namespace Chaos {

Disk::Disk(const std::string &path_) : path(path_) {}

std::expected<void, Error> Disk::init() {
	file.open(path, std::ios::binary | std::ios::in | std::ios::out);

	if (!file.is_open()) {
		std::ofstream create(path, std::ios::binary);

		if (!create) {
			return std::unexpected(Error{DiskError::FileNotFound, path});
		}

		create.seekp(DiskSize - 1);
		create.put('\0');
		create.close();

		file.open(path, std::ios::binary | std::ios::in | std::ios::out);
	}

	if (!file.is_open()) {
		return std::unexpected(Error{DiskError::FileNotFound, path});
	}

	return {};
}

} // namespace Chaos