#include "reader.h"
#define DEFAULT_SPEED 1
#define SPEED_FILENAME "speed.txt"
/* read first line from <SPEED_FILENAME> and convert to integer */
int readSpeed() {
    /* open file */
    std::ifstream file(SPEED_FILENAME);

    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << SPEED_FILENAME << std::endl;
        return DEFAULT_SPEED;
    }

    /* read the first line */
    std::string line;
    std::getline(file, line);
    file.close();

    /* catch eexception when line could'nt be parsed to integer and return a default speed */
    try {
        return std::stoi(line);
    } catch(const std::invalid_argument err) {
        return -1;
    }
    
}
