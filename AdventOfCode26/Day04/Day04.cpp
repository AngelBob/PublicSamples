// Day01.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <fstream>
#include <iostream>
#include <vector>

#include "BarCodeBuilder.hpp"

static bool read_input( std::vector<std::string>& bar_codes )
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
        bar_codes.push_back( line );
    }

    // Step 3: return success or failure.
    return true;
}


int main()
{
    std::vector<std::string> bar_codes;

    // Read the raw data from the input file.
    if( !read_input( bar_codes ) )
    {
        return -1;
    }

    size_t total_instructions = 0;
    for( const auto& code : bar_codes )
    {
        BarCodeBuilder bar_code( code );
        total_instructions += bar_code.get_instruction_count();
    }

    std::cout << "Total instructions: " << total_instructions << std::endl;

    total_instructions = 0;
    std::string appended_code;
    for( const auto& code : bar_codes )
    {
        appended_code += code;
    }

    BarCodeBuilder bar_code_long( appended_code );
    std::cout << "Total instructions: " << bar_code_long.get_instruction_count() << std::endl;
}
