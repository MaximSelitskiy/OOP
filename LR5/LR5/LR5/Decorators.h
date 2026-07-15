#pragma once
#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

class IDataSaver {
public:
    virtual void save(const std::string& data, const std::string& filename) = 0;
    virtual ~IDataSaver() = default;
};

class FileSaver : public IDataSaver {
public:
    void save(const std::string& data, const std::string& filename) override {
        std::ofstream out(filename);
        if (out.is_open()) {
            out << data;
            out.close();
            std::cout << "-> File saved to disk: " << filename << "\n";
        }
    }
};

class SaverDecorator : public IDataSaver {
protected:
    IDataSaver* wrapper;
public:
    SaverDecorator(IDataSaver* s) : wrapper(s) {}
    void save(const std::string& data, const std::string& filename) override {
        wrapper->save(data, filename);
    }
    virtual ~SaverDecorator() { delete wrapper; }
};

class EncryptionDecorator : public SaverDecorator {
public:
    EncryptionDecorator(IDataSaver* s) : SaverDecorator(s) {}
    void save(const std::string& data, const std::string& filename) override {
        std::string encrypted = "[ENCRYPTED_DATA]\n" + data;
        std::cout << "-> Applied encryption\n";
        wrapper->save(encrypted, filename);
    }
};

class CompressionDecorator : public SaverDecorator {
public:
    CompressionDecorator(IDataSaver* s) : SaverDecorator(s) {}
    void save(const std::string& data, const std::string& filename) override {
        wrapper->save(data, filename);
        std::cout << "-> Applying ZIP compression...\n";
        std::string zipName = filename + ".zip";
        std::string command = "tar -a -c -f " + zipName + " " + filename;

        if (system(command.c_str()) == 0) {
            std::cout << "-> Archive created successfully: " << zipName << "\n";
        }
        else {
            std::cout << "-> Error creating archive.\n";
        }
    }
};