#include <cstddef>
#include <istream>
#include <set>
#include <string>
#include <vector>

using namespace std;

struct Library {
    string name;
    size_t line;
};

vector<Library> readLibraries(istream& input);