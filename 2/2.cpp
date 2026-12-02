#include <fstream>
#include <iostream>
#include <string>

int main() {

    std::ifstream programFile("input.txt");
    if (!programFile) {
        std::cerr << "cannot open input.txt\n";
        return 1;
    }

    // The waypoints repeat this color pattern, so a waypoint index has the
    // color colors[index % colors.size()].
    const std::string colors = "roygbv";
    const int period = static_cast<int>(colors.size());

    std::string program;
    programFile >> program;

    // Index of the waypoint below the robot. The robot starts on the first
    // waypoint, which is colors[0] == 'r'.
    int position = 0;

    for (char c : program) {
        const std::size_t colorIndex = colors.find(c);
        if (colorIndex == std::string::npos) {
            continue;
        }

        // Distance to the next waypoint of that color. Strictly forward, so
        // a move of 6 is possible when the robot is already on that color.
        const int step =
            ((static_cast<int>(colorIndex) - position - 1) % period + period) % period + 1;

        position += step;
    }

    // The robot starts at index 0, so the final index is the total distance.
    std::cout << position << "\n";

    return 0;
}
