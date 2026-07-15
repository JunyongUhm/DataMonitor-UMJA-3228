#pragma once

#include <filesystem>

#include <nlohmann/json.hpp>

namespace RawJsonViewer {

// 지정한 경로의 JSON 배열 파일을 읽어 반환한다.
// 파일이 없거나, 배열이 아니거나, 파싱에 실패하면 빈 배열을 반환한다 (크래시하지 않음).
nlohmann::json LoadArray(const std::filesystem::path& filePath);

}  // namespace RawJsonViewer
