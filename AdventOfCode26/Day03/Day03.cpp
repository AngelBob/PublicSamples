// Day01.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <cstdint>
#include <fstream>
#include <iostream>

#include "Tree.hpp"

static bool read_input( std::vector<std::string>& map )
{
    // Open the input file and read the data.
    // Step 1: open the input file.
    // Assumes the input file present in the same folder as the executable.
#if defined(__linux__)
    std::ifstream file( "./Data/Input_test.txt" );
#else
    std::ifstream file( ".\\Data\\Input_test.txt" );
#endif
    if( !file.is_open() )
    {
        std::cerr << "Failed to open the input file." << std::endl;
        return false;
    }

    // Step 2: read each line and create the data map.
    std::string line;
    while( std::getline( file, line ) )
    {
        map.push_back( line );
    }

    // Step 3: return success or failure.
    return ( map[0].size() == map.size() );
}


int main()
{
    std::vector<std::string> map;

    // Read the raw data from the input file.
    if( !read_input( map ) )
    {
        return -1;
    }

    size_t squares = 0;
    size_t rotations = 0;
    uint16_t row = 0;
    for( const std::string& row_text : map )
    {
        uint16_t col = 0;
        for( const char& c : row_text )
        {
            if( c == '#' )
            {
                Tree tree( row, col, map );
                squares += tree.get_count();
                rotations += tree.get_count( true );
            }
            ++col;
        }
        ++row;
    }

    std::cout << "Pure squares: " << squares << std::endl;
    std::cout << "All squares: " << rotations << std::endl;
}
