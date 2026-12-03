// Day01.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

static const std::map<char, int> path_index =
{
    { 'r', 0 },
    { 'o', 1 },
    { 'y', 2 },
    { 'g', 3 },
    { 'b', 4 },
    { 'v', 5 }
};

static bool read_input( std::string& input )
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
    input.clear();
    std::string line;
    while( std::getline( file, line ) )
    {
        input += line;
    }

    // Step 3: return success or failure.
    return true;
}

static size_t calc_path( const std::string& input )
{
    size_t total_path_length = 0;
    int first_index = 0;

    std::string::const_iterator next = input.cbegin();
    while( next != input.cend() )
    {
        int next_index = path_index.at( *next );

        if( first_index == next_index )
        {
            total_path_length += path_index.size();
        }
        else if( first_index < next_index )
        {
            total_path_length += next_index - first_index;
        }
        else
        {
            total_path_length += next_index - first_index + path_index.size();
        }

        first_index = next_index;
        ++next;
    }

    return total_path_length;
}

int main()
{
    std::string input;

    // Read the raw data from the input file.
    if( !read_input( input ) )
    {
        return -1;
    }

    size_t total_path_length = calc_path( input );
    std::cout << "total path length: " << total_path_length << std::endl;
}
