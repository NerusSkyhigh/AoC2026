#include <iostream>
#include <fstream>
#include <string>


int main()
{
    std::ifstream file("../inputs/day2.txt");
    std::string str;

    // Create a vector with (id, counts) as values.
    std::getline(file, str);
    std::cout << "Program read:\n" << str << std::endl;

    // Parse the str one character at a time
    int distance = 0;
    int currentPos = 1; // Start at red (r=1)

    for (char c : str) {
        int nextPos = 0;
        switch (c) {
            case 'r':
                nextPos = 1;
                break;
            case 'o':
                nextPos = 2;
                break;
            case 'y':
                nextPos = 3;
                break;
            case 'g':
                nextPos = 4;
                break;
            case 'b':
                nextPos = 5;
                break;
            case 'v':
                nextPos = 6;
                break;
            default:
                std::cout << "Invalid character: " << c << std::endl;
                return 1;
        }

        int travel_distance = nextPos - currentPos;
        int deltaD = travel_distance > 0 ? travel_distance : 6 + travel_distance;
        distance += deltaD;


        std::cout << "Traveling from " << currentPos << " to " << nextPos << " distance: " << travel_distance << " which corresponds to an increment of " << deltaD << std::endl;
        currentPos = nextPos;
    }

    std::cout << "The robot traveled a total distance of: " << distance << std::endl;
    return 0;
}