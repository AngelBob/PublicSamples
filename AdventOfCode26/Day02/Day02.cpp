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

static const std::map<int, char> index_path =
{
    { 1, 'o' },
    { 2, 'y' },
    { 3, 'g' },
    { 4, 'b' },
    { 5, 'v' },
    { 6, 'r' }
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

static size_t rearrange_path( const std::string& input )
{
    // Rearrange the path to maximize the total path length.
    // The maximum path length is achieved by rearranging the path such that the
    // next step is either to the same color or to the color that is furthest away.

    // The path always starts on red, so the longest possible path would traverse
    // red -> violet -> blue -> green -> yellow -> orange.
    // If one of the colors doesn't appear, then the longest path proceeds to the
    // next color in the sequence.

    // Simply count the number of each color in the input and then calculate the
    // maximum path length.
    std::map<char, int> color_count;
    std::string::const_iterator next = input.cbegin();
    while( next != input.cend() )
    {
        ++color_count[*next];
        ++next;
    }

    const size_t wrap_count = path_index.size();

    size_t max_path_length = 0;
    int current_index = path_index.size();
    for( int index = index_path.size(); index > 0; --index )
    {
        char color = index_path.at( index );
        if( color_count[ color ] > 0 )
        {
            max_path_length += wrap_count - ( current_index - index );
            max_path_length += wrap_count * ( color_count[ color ] - 1 );
            current_index = index;
        }
    }

    return max_path_length;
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

    size_t max_path_length = rearrange_path( input );
    std::cout << "max path length: " << max_path_length << std::endl;
}
