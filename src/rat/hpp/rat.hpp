#ifndef RAT
#define RAT

#include <ratsignal.hpp>
#include <prochandler.hpp>

#include <iostream>
#include <string>
#include <cstring>

enum class RatState { PINGING, ESTAB, LOST };
class Rat {
public:
    Rat();
    RatState GetState() const;
private:
    void Ping();
    bool EstablishConnection();
    void Listen();

    std::string lhost;
    RatState ratState;
    SOCKET mother;
    int lport;
};

#endif