#include "libraries.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

ifstream openInput(const char* path) {
    ifstream input(path);
    if (!input || filesystem::is_directory(path)) {
        throw runtime_error(string("cannot open ") + path);
    }
    input.exceptions(ios::badbit);
    return input;
}


int main(int argc, char* argv[]) {
    const bool listMode = argc == 3 && string(argv[1]) == "list";
    const bool checkMode = argc == 4 && string(argv[1]) == "check";
    if (!listMode && !checkMode) {
        cerr << "Usage:\n"
             << "  sec2 list <Makefile>\n"
             << "  sec2 check <Makefile> <allowed.txt>\n";
        return 2;
    }

    try {
        ifstream makefile = openInput(argv[2]);
        const auto libraries = readLibraries(makefile);

        if (listMode) {
            set<string> printed;
            for (const Library& library : libraries) {
                if (printed.insert(library.name).second) {
                    cout << library.name << '\n';
                }
            }
            return 0;
        }
 
        ifstream allowedFile = openInput(argv[3]);

        return 0;
    } catch (const exception& error) {
        cerr << "sec2: " << error.what() << '\n';
        return 2;
    }

}