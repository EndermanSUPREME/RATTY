#ifndef RAT_GENERATOR
#define RAT_GENERATOR

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>

class RatGenerator {
public:
    // thread safe singleton
    static RatGenerator& getInstance();
    bool Generate(std::string LHOST, int LPORT);
private:
    RatGenerator();
    RatGenerator(const RatGenerator&) = delete;
    RatGenerator& operator=(const RatGenerator&) = delete;
};

#endif