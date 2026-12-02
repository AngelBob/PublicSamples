// Day01.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

static bool read_input( std::map<uint32_t, size_t>& input )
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
    uint32_t number;
    std::string line;
    while( file >> number )
    {
        if( input.contains( number ) )
        {
            ++input[ number ];
        }
        else
        {
            input[ number ] = 1;
        }
    }

    // Step 3: return success or failure.
    return true;
}

template<typename mmapT>
int multiply_top_three( mmapT& inverted_map )
{
    // Calculate the result.
    size_t count = 0;
    uint64_t result = 1;
    while( count < 3 && !inverted_map.empty() )
    {
        const auto& [number_count, number] = *inverted_map.begin();
        result *= number;
        ++count;
        inverted_map.erase( inverted_map.begin() );
    }

    return result;
}

template<bool is_most_often>
int calculate_result( const std::map<uint32_t, size_t>& input )
{
    int result = 0;

    // Invert the map to get a count of each number.
    if constexpr( is_most_often )
    {
        std::multimap<size_t, uint32_t, std::greater<size_t>> inverted_map;
        for( const auto& [number, number_count] : input )
        {
            inverted_map.insert( { number_count, number } );
        }

        result = multiply_top_three( inverted_map );
    }
    else
    {
        std::multimap<size_t, uint32_t, std::less<size_t>> inverted_map;
        for( const auto& [number, number_count] : input )
        {
            inverted_map.insert( { number_count, number } );
        }

        result = multiply_top_three( inverted_map );
    }

    return result;
}

int main()
{
    std::map<uint32_t, size_t> input;

    // Read the raw data from the input file.
    if( !read_input( input ) )
    {
        return -1;
    }

    int result = calculate_result<true>( input );
    std::cout << "Product of three most frequent numbers: " << result << std::endl;

    result = calculate_result<false>( input );
    std::cout << "Product of three least frequent numbers: " << result << std::endl;
}
