// DayNN.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <list>
#include <map>
#include <string>

#include "GridBuilder.hpp"

static bool read_input( std::map<int32_t, std::list<int32_t>>& node_map )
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
        // line format: d-d,d[,d...]
        // first digit is a node ID, other digits are node IDs connected to
        // this node.

        // Get the node ID
        size_t pos = line.find( '-', 0 );
        int32_t this_node = std::atoi( line.substr( 0, pos ).data() );

        // Extract all of the connected nodes.
        do
        {
            size_t last_pos = pos + 1;
            pos = line.find( ',', last_pos );

            int32_t connected_node = std::atoi( line.substr( last_pos, pos ).data() );

            // Insert the mapping nodes
            node_map[ this_node ].emplace_back( connected_node );
            node_map[ connected_node ].emplace_back( this_node );
        } while( pos != line.npos );
    }

    // Sort the node id lists - this will be needed later
    for( auto& [ id, connections ] : node_map )
    {
        connections.sort();
    }

    // Step 3: return success or failure.
    return true;
}


int main()
{
    std::map<int32_t, std::list<int32_t>> node_map;

    // Read the raw data from the input file.
    if( !read_input( node_map ) )
    {
        return -1;
    }

    GridBuilder gb( node_map );
    std::cout << "The id in the middle is: " << gb.get_central_node() << std::endl;

    const std::array<std::pair<size_t, size_t>, 3> orientation = {{
        { 47, 30 },
        { 29, 59 },
        { 56, 35 }
    }};
    std::pair<size_t, size_t> coords = gb.orient_grid( orientation );
    std::cout << "The coordinates of id 2026 are: " << coords.first << "," << coords.second << std::endl;
}
