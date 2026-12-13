// Day01.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <fstream>
#include <iostream>
#include <string>

static bool read_input( void )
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
    }

    // Step 3: return success or failure.
    return true;
}


int main()
{
    // Read the raw data from the input file.
    if( !read_input() )
    {
        return -1;
    }
}
