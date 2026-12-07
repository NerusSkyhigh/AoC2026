#include <iostream>
#include <fstream>
#include <string>


int main()
{
    int L = 141;
    std::ifstream file("../inputs/day3.txt");
    std::string str;



    // Create a vector with (row, col) as values.
    // idx = col + row * L
    std::vector<bool> data(L*L, false);
    //data.reserve(L*L);

    int idx = 0;
    while (std::getline(file, str))
    {
        // Process str
        std::cout << "Line: " << str << std::endl;

        for (char c : str) {
            if (c == '.') {
                data.at(idx) = false;
            } else if (c == '#') {
                data.at(idx) = true;
            } else {
                std::cerr << "Unexpected character: " << c << std::endl;
                exit(1);
            }
            idx++;
        }
    }

    // Now that we have the data, we start looking for the squares
    int nsquares = 0;

    // The procedure is the following:
    // - We iterate over all possible top-left corners of the squares (col, row)
    // - We then iterate over all possible top-right corners via (colS, row)
    // - If we find a possible top-right corner, we also check if the bottom-left and bottom-right corners are also filled.
    // - If all four corners are filled, we increment the counter of squares.
    for (int rowTL=0; rowTL < L; rowTL++) {
        for (int colTL=0; colTL < L; colTL++) {
            int idxTL = rowTL * L + colTL;
            if ( !data.at(idxTL) ) {
                continue; // If the top-left corner is not filled, we skip this iteration
            }
            std::cout << "Top-left corner found at: (" << rowTL << ", " << colTL << ")";

            // Iterate over all possible top-right corners
            for (int colTR=colTL+1; colTR < L; colTR++) {
                int idxTR = colTR + rowTL * L;

                // If top right corner is found, we check the other two
                if ( data.at(idxTR) ) {
                    std::cout << "Top-right corner found at: (" << rowTL << ", " << colTR << ")";
                    // If the square exists, it has a side length of colTR - colTL
                    int squareL = colTR - colTL;
                    int idxBL = colTL + (rowTL + squareL) * L; // Bottom-left corner
                    int idxBR = colTR + (rowTL + squareL) * L; // Bottom-right corner

                    // Check if the bottom-left and bottom-right corners are also filled
                    if ( idxBL < L*L && idxBR < L*L && data.at(idxBL) && data.at(idxBR) ) {
                        std::cout << "Found square with corners: (" << rowTL << ", " << colTL << "), (" << rowTL << ", " << colTR << "), (" << (rowTL + squareL) << ", " << colTL << "), (" << (rowTL + squareL) << ", " << colTR << ")";
                        nsquares++;
                    }
                }
            }
            std::cout << std::endl;
        }
    }

    std::cout << "Number of squares: " << nsquares << std::endl;

    return 0;
}