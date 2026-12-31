#pragma once
// Dual-path read-only asset & ROM resolver for Nintendo Switch native RomFS (romfs:/) + SD overrides.
// Priority order for relative paths (e.g. "sf2hd/...", "roms/sf2ce.zip"):
//   1. Existing file/dir in cwd (sdmc:/switch/sf2hd/<rel>) — user overrides & dev files ALWAYS win!
//   2. Native RomFS inside installed .NSP/.NSZ ("romfs:/" + <rel>) — zero SD extraction, zero 2 GB limit!
//   3. Fallback to original relative path.
#include <string>
#include <sys/stat.h>

static inline std::string Sf2hdResolvePath(const std::string& path) {
	if (path.empty()) return path;
	if (path[0] == '/' || path.find(":/") != std::string::npos) return path;
	struct stat st{};
	if (stat(path.c_str(), &st) == 0) return path;
	std::string rf = "romfs:/" + path;
	if (stat(rf.c_str(), &st) == 0) return rf;
	return path;
}

static inline std::string Sf2hdResolvePath(const char* path) {
	if (!path || !*path) return std::string();
	return Sf2hdResolvePath(std::string(path));
}
