#pragma once

#include "conversion.hpp"
#include "types.hpp"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

class InsMem {
public:
    InsMem(const std::string& name, const std::string& ioDir);

    std::string readInstr(int readAddress);

private:
    std::string id_;
    std::vector<std::string> IMem_;
};

class DataMem {
public:
    DataMem(const std::string& name, const std::string& ioDir);

    int readDataMem(int readAddress);
    void writeDataMem(int address, int writeData);
    void outputDataMem();

private:
    std::string id_;
    std::string ioDir_;
    std::vector<std::string> DMem_;
};

class RegisterFile {
public:
    explicit RegisterFile(const std::string& ioDir);

    int readRF(int regAddr);
    void writeRF(int regAddr, int wrtRegData);
    void outputRF(int cycle);

private:
    std::string outputFile_;
    std::vector<int> registers_;
};
