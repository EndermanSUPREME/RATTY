#include <ratgenerate.hpp>

RatGenerator::RatGenerator(){}
RatGenerator& RatGenerator::getInstance() {
    static RatGenerator instance;
    return instance;
}

bool RatGenerator::Generate(std::string LHOST, int LPORT) {
    std::cout << "[*] Generating ratty.exe. . ." << std::endl;

    // create config.hpp
    std::ofstream rat_config_file("config.hpp");
    if (!rat_config_file) {
        std::cerr << "[-] Error: could not create config.hpp\n";
        return false;
    }

    rat_config_file << "#include <iostream>\n";
    rat_config_file << "#include <string>\n";
    rat_config_file << "std::string LHOST_CONF = \"" << LHOST << "\";\n";
    rat_config_file << "int LPORT_CONF = " << LPORT << ";\n";

    rat_config_file.close();
    std::cout << "[+] Created config.hpp successfully!" << std::endl;

    std::cout << "[*] Compiling. . ." << std::endl;
    // attempt to compile windows exe
    std::string cmd =
    "x86_64-w64-mingw32-g++ " // g++ compiler for windows (unix package compiler)
    "../../src/rat/cpp/main.cpp " // for multiple cpp includes might be better to create a function to pull them instead of leaving it static
    "../../src/rat/cpp/rat.cpp "
    "../../src/rat/cpp/draw.cpp "
    "../../src/rat/cpp/prochandler.cpp "
    "../../src/utilities/cpp/ratsignal.cpp "
    "../../src/server/cpp/socketserver.cpp "
    "config.hpp "
    "-o ratty "
    "-I . "
    "-I ../../src/rat/hpp "
    "-I ../../src/utilities/hpp "
    "-I ../../src/server/hpp "
    "-static-libgcc "
    "-static-libstdc++ "
    "-mthreads "
    "-lgdi32 "
    "-lws2_32";
    // cmd += " -mwindows"; // optional

    int result = std::system(cmd.c_str());
    return result == 0;
}