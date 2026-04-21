#include <iostream>
#include <fstream>
#include <string>

std::string getMemoryInfo() {
    std::ifstream memFile("/proc/meminfo");
    std::string line;
    std::string answer = "";

    if (memFile.is_open()) {
        bool find_MemTotal = false;
        bool find_MemFree = false;
        while(std::getline(memFile, line)) {
            if (line.find("MemTotal:") != std::string::npos) {
                answer += line;
                answer += ";"; 
            }
            if (line.find("MemFree:") != std::string::npos) {
                answer += line;
                answer += ";";
            }
        }
    } else {
        return "Error in getMemoryInfo()";
    }

    return answer;
}

std::string getUptimeInfo() {
    std::ifstream upTimeFile("/proc/uptime");
    std::string line;
    std::string answer = "Uptime: ";

    if (upTimeFile.is_open()) {
        std::getline(upTimeFile, line);
        answer += line;

    } else{
        return "Error in getUptimeInfo()";
    }

    return answer;
}

int main() {
    std::string MemoryInfo, UptimeInfo;

    MemoryInfo = getMemoryInfo();
    UptimeInfo = getUptimeInfo();

    if (MemoryInfo == "Error in getMemoryInfo()") {
        std::cerr << "Не удалось открыть /proc/meminfo. Ты точно в Linux/Docker?" << std::endl;
    }
    if (UptimeInfo == "Error in getUptimeInfo()") {
        std::cerr << "Не удалось открыть /proc/uptime. Ты точно в Linux/Docker?" << std::endl;
    }

    std::cout << MemoryInfo << UptimeInfo << std::endl;
    return 0;
}