#include "memory.hpp"

#include <iostream>

InsMem::InsMem(const std::string& name, const std::string& ioDir) : id_(name) {
    const std::filesystem::path path = std::filesystem::path(ioDir) / "imem.txt";
    std::ifstream im(path);
    if (!im) {
        std::cerr << "Failed to open " << path << std::endl;
        return;
    }
    std::string line;
    while (std::getline(im, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        IMem_.push_back(line);
    }
}

std::string InsMem::readInstr(int readAddress) {
    std::string instruction;
    for (int i = readAddress; i < readAddress + 4; ++i) {
        instruction += IMem_[static_cast<size_t>(i)];
    }
    return instruction;
}

DataMem::DataMem(const std::string& name, const std::string& ioDir) : id_(name), ioDir_(ioDir) {
    const std::filesystem::path path = std::filesystem::path(ioDir) / "dmem.txt";
    std::ifstream dm(path);
    if (!dm) {
        std::cerr << "Failed to open " << path << std::endl;
        return;
    }
    std::string line;
    while (std::getline(dm, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        DMem_.push_back(line);
    }
    if (static_cast<int>(DMem_.size()) < MemSize) {
        DMem_.insert(DMem_.end(), static_cast<size_t>(MemSize - DMem_.size()), "00000000");
    }
}

int DataMem::readDataMem(int readAddress) {
    std::string data;
    for (int i = readAddress; i < readAddress + 4; ++i) {
        data += DMem_[static_cast<size_t>(i)];
    }
    return twosCompliment(data);
}

void DataMem::writeDataMem(int address, int writeData) {
    const std::string writeDataBin = decimalToBinary(writeData);
    for (size_t i = 0; i < writeDataBin.size(); i += 8) {
        DMem_[static_cast<size_t>(address) + i / 8] = writeDataBin.substr(i, 8);
    }
}

void DataMem::outputDataMem() {
    const std::filesystem::path resPath =
        std::filesystem::path(ioDir_) / (id_ + "_DMEMResult.txt");
    std::ofstream rp(resPath);
    for (const auto& data : DMem_) {
        rp << data << '\n';
    }
}

RegisterFile::RegisterFile(const std::string& ioDir)
    : outputFile_(ioDir + "RFResult.txt"), registers_(32, 0) {}

int RegisterFile::readRF(int regAddr) {
    return registers_[static_cast<size_t>(regAddr)];
}

void RegisterFile::writeRF(int regAddr, int wrtRegData) {
    if (regAddr != 0) {
        registers_[static_cast<size_t>(regAddr)] = wrtRegData;
    }
}

void RegisterFile::outputRF(int cycle) {
    std::ofstream file(outputFile_, cycle == 0 ? std::ios::trunc : std::ios::app);
    file << std::string(70, '-') << '\n';
    file << "State of RF after executing cycle:" << cycle << '\n';
    for (const int val : registers_) {
        file << decimalToBinary(val) << '\n';
    }
}
