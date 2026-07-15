#include <filesystem>
#include <iostream>
#include <limits>
#include <string>

#include "RawJsonViewer.h"

namespace {

constexpr int kMenuSamples = 1;
constexpr int kMenuOrders = 2;
constexpr int kMenuExit = 0;

void ShowMenu() {
    std::cout << "\n============== DataMonitor — raw 데이터 조회 도구 ==============\n";
    std::cout << "[1] Sample 레코드 조회   [2] Order 레코드 조회   [0] 종료\n";
    std::cout << "(메뉴를 다시 선택하면 파일을 다시 읽어 최신 상태를 보여줍니다)\n";
    std::cout << "선택 > ";
}

int ReadMenuChoice() {
    int choice = -1;
    std::cin >> choice;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }
    return choice;
}

// 스키마를 가정하지 않고 각 레코드의 모든 필드를 key=value 형태로 그대로 출력한다.
// (이 도구는 raw 데이터 확인이 목적이므로 도메인 구조체에 의존하지 않는다.)
void PrintRecords(const std::string& label, const nlohmann::json& records) {
    if (records.empty()) {
        std::cout << label << ": 데이터 없음\n";
        return;
    }

    std::cout << label << " 총 " << records.size() << "건\n";
    std::size_t index = 1;
    for (const auto& record : records) {
        std::cout << "  [" << index++ << "] ";
        bool first = true;
        for (auto it = record.begin(); it != record.end(); ++it) {
            if (!first) {
                std::cout << ", ";
            }
            std::cout << it.key() << "=" << it.value().dump();
            first = false;
        }
        std::cout << "\n";
    }
}

}  // namespace

int main() {
    const std::filesystem::path samplesPath = "data/samples.json";
    const std::filesystem::path ordersPath = "data/orders.json";

    bool running = true;
    while (running) {
        ShowMenu();
        switch (ReadMenuChoice()) {
            case kMenuSamples:
                PrintRecords("Sample", RawJsonViewer::LoadArray(samplesPath));
                break;
            case kMenuOrders:
                PrintRecords("Order", RawJsonViewer::LoadArray(ordersPath));
                break;
            case kMenuExit:
                running = false;
                break;
            default:
                std::cerr << "[오류] 올바르지 않은 메뉴 선택입니다.\n";
                break;
        }
    }

    return 0;
}
