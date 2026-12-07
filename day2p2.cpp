#include <iostream>
#include <fstream>
#include <string>

int charToPosition(char c) {
    switch (c) {
        case 'r':
            return 1;
        case 'o':
            return 2;
        case 'y':
            return 3;
        case 'g':
            return 4;
        case 'b':
            return 5;
        case 'v':
            return 6;
        default:
            std::cerr << "Invalid character: " << c << std::endl;
            exit(1);
    }
}

int main()
{
    std::ifstream file("../inputs/day2.txt");
    std::string str;

    // Create a vector with (id, counts) as values.
    std::getline(file, str);
    std::cout << "Program read:\n" << str << std::endl;

    // We first need to parse the program to count the occurrence of each color
    std::vector<int> data(6, 0);

    for (char c : str) {
        //std::cout << "Processing character: " << c;
        int pos = charToPosition(c);
        //std::cout << "=" << pos << std::endl;
        data[pos - 1]++;
    }

    for (int i = 0; i < data.size(); i++) {
        std::cout << "Position " << i + 1 << " has " << data[i] << " occurrences." << std::endl;
    }

    // The farthest position is the same position (travel=6) or the previous position (trvael=5)
    // If both positions are empty, we keep traveling backwards until we find a position with a color.
    std::vector<int> priority = {0, 5, 4, 3, 2, 1};

    int currentPos = 1; // Robot starts at position 1 (red)
    int nextPosition = -1;
    int distance = 0;


    while (true) {

        for (int p : priority) {
            if (data[p] > 0) {
                nextPosition = p + 1; // Convert to 1-based index
                data[p]--;
                break;
            }
        }
        if (nextPosition == -1)
            break;


        int travel_distance = nextPosition - currentPos;
        int deltaD = travel_distance > 0 ? travel_distance : 6 + travel_distance;
        distance += deltaD;

        // Prepare for the next iteration
        currentPos = nextPosition;
        nextPosition = -1;
    }

    std::cout << "The robot traveled a total distance of: " << distance << std::endl;
    return 0;
}