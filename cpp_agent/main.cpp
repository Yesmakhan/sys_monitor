#include <iostream>
#include <fstream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>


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
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        std::cerr << "Ошибка создания сокета" << std::endl;
        return 1;
    }

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address)); 
    address.sin_family = AF_INET;         
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Ошибка привязки (bind). Возможно, порт занят." << std::endl;
        return 1;
    }

    if (listen(server_fd, 3) < 0) {
        std::cerr << "Ошибка listen" << std::endl;
        return 1;
    }

    std::cout << "Sys-Agent запущен и слушает порт 8080..." << std::endl;

    while (true) {
        int client_socket = accept(server_fd, nullptr, nullptr);
        if (client_socket < 0) {
            std::cerr << "Ошибка accept" << std::endl;
            continue;
        }

        std::string memData = getMemoryInfo();
        std::string uptimeData = getUptimeInfo();
        
        std::string full_response = memData + uptimeData;

        send(client_socket, full_response.c_str(), full_response.length(), 0);

        close(client_socket);
    }
    
    close(server_fd);
    return 0;
}