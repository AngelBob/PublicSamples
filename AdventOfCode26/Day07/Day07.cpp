// DayNN.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <fstream>
#include <iostream>
#include <map>
#include <string>

#include "NodeTree.hpp"

static bool read_input( NodeTree& node_map )
{
    // Open the input file and read the data.
    // Step 1: open the input file.
    // Assumes the input file present in the same folder as the executable.
#if defined(__linux__)
    std::ifstream file( "./Data/Input_test.txt" );
#else
    std::ifstream file( ".\\Data\\Input.txt" );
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
        node_map.insert_node( line );
    }

    // Step 3: return success or failure.
    return true;
}

int main()
{
    NodeTree tree;
    // Read the raw data from the input file.
    if( !read_input( tree ) )
    {
        return -1;
    }

    std::pair<int32_t, int32_t> location( 0, 0 );
    tree.get_node_location( "SHOVEL", location );
    std::cout << "SHOVEL is at: " << location.first << "," << location.second << std::endl;
}
