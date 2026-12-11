#include <cstdint>
#include <cstring>
#include <list>
#include <map>
#include <string>

class BarCodeBuilder
{
    BarCodeBuilder() = delete;

public:
    BarCodeBuilder( const std::string& code )
     : m_barcode( code )
    {
        // Strip the trailing '?' any code symbol, it's not relevant to
        // calculating the step value that replicates the pattern.
        strip_trailing_any( m_barcode );
        if( 0 == m_barcode.size() )
        {
            m_instructions.emplace_back( 'b' );
            return;
        }
        else if( 1 == m_barcode.size() )
        {
            m_instructions.emplace_back( m_barcode[ 0 ] );
            return;
        }

        // Create a vector of code symbols for accessing as an array.
        for( const auto& c : m_barcode )
        {
            m_pattern.emplace_back( c );
        }

        // Build the shortest set of instructions via a step calculating loop.
        build_instructions();
    }

    size_t get_instruction_count( void ) const
    {
        return m_instructions.size();
    }

private:
    template<typename T>
    inline void strip_trailing_any( T& container )
    {
        typename T::iterator remove = container.end();
        std::advance( remove, -1 );
        while( container.begin() != remove &&
               '?' == *remove )
        {
            std::advance( remove, -1 );
        }

        if( '?' != *remove )
        {
            std::advance( remove, 1 );
        }

        container.erase( remove, container.end() );
    }

    void build_instructions( void )
    {
        // Build the shortest set of instructions by using a step value and
        // finding the step value that fits the supplied pattern.
        for( size_t step = 1; step <= m_pattern.size(); ++step )
        {
            bool pattern_match = true;
            m_instructions.clear();

            for( size_t start = 0; start < step && pattern_match; ++start )
            {
                char last_char = m_pattern[ start ];
                for( size_t idx = start + step; idx < m_pattern.size(); idx += step )
                {
                    if( last_char != m_pattern[ idx ] &&
                        '?' != m_pattern[ idx ] &&
                        '?' != last_char )
                    {
                        pattern_match = false;
                        break;
                    }
                    else if( '?' == last_char &&
                             '?' != m_pattern[ idx ] )
                    {
                        last_char = m_pattern[ idx ];
                    }
                }

                m_instructions.emplace_back( last_char );
            }

            if( pattern_match )
            {
                break;
            }
        }
    }

    std::string m_barcode;
    std::vector<char> m_pattern;
    std::vector<char> m_instructions;
};