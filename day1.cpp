#include <iostream>
#include <fstream>
#include <string>


int main()
{
    std::ifstream file("../inputs/day1.txt");
    std::string str;

    // Create a vector with (id, counts) as values.
    std::vector<std::vector<int>> data;
    while (std::getline(file, str))
    {
        // Process str
        std::cout << str << std::endl;

        // Transform str to integer
        int number = std::stoi(str);
        bool found = false;

        for(int i = 0; i < data.size(); i++) {
            if(data[i][0] == number) {
                data[i][1]++;
                found = true;
                break;
            }
        }

        if(!found) {
            data.push_back({number, 1});
        }
    }

    // Sort the vector based on the frequency (second element of the inner vector) in descending order
    std::sort(data.begin(), data.end(),[](const std::vector<int>& a, const std::vector<int>& b) {
        return a[1] > b[1];
    });

    std::cout << "Top 3 most frequent numbers:" << std::endl;
    for(int i = 0; i < std::min(3, (int)data.size()); i++) {
        std::cout << "Number: " << data[i][0] << ", Frequency: " << data[i][1] << std::endl;
    }

    if (data.size()>=3) {
        int productTop3 = data[0][0] * data[1][0] * data[2][0];
        std::cout << "Product of the top 3 most frequent numbers: " << productTop3 << std::endl;

        int size = data.size();
        int productBottom3 = data[size-1][0] * data[size-2][0] * data[size-3][0];
        std::cout << "Product of the bottom 3 least frequent numbers: " << productBottom3 << std::endl;
    }



    return 0;
}