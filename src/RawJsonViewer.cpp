#include "RawJsonViewer.h"

#include <fstream>
#include <iostream>

namespace RawJsonViewer {

nlohmann::json LoadArray(const std::filesystem::path& filePath) {
    if (!std::filesystem::exists(filePath)) {
        return nlohmann::json::array();
    }

    std::ifstream in(filePath);
    if (!in.is_open()) {
        return nlohmann::json::array();
    }

    try {
        nlohmann::json root;
        in >> root;
        if (!root.is_array()) {
            std::cerr << "[경고] " << filePath.string() << " 내용이 배열 형식이 아니어서 빈 목록으로 표시합니다.\n";
            return nlohmann::json::array();
        }
        return root;
    } catch (const nlohmann::json::exception& e) {
        std::cerr << "[경고] " << filePath.string()
                  << " 파일을 읽는 중 오류가 발생해 빈 목록으로 표시합니다: " << e.what() << "\n";
        return nlohmann::json::array();
    }
}

}  // namespace RawJsonViewer
