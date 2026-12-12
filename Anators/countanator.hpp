#include <cmath>
#include <cstdint>
#include <vector>

class countanator
{
    using count_container = std::vector<std::vector<int32_t>>;

    countanator() = delete;

public:
    typedef enum _count_type
    {
        NO_LEADING_ZEROS = 0,
        INCLUDE_LEADING_ZEROS,
        ONLY_LEADING_ZEROS
    } COUNT_TYPE;

    countanator( COUNT_TYPE t )
        : m_count_type( t )
    {
    }

    void init( const int32_t base, const int32_t exp )
    {
        m_count.clear();
        m_base = base;
        m_exp = exp;

        std::vector<int32_t> c;
        build_counter( c, 0, 0 );

        fixup_counter();
    }

    typename count_container::iterator begin ( void )
    {
        return m_count.begin();
    }

    typename count_container::iterator end( void )
    {
        return m_count.end();
    }

private:
    inline void build_counter(
        std::vector<int32_t>& c,
        const int32_t start,
        const int32_t exp )
    {
        for( int32_t val = 0; val < m_base; ++val )
        {
            c.emplace_back( val );

            if( 0 != start || 0 != val )
            {
                if( exp + 1 <= m_exp )
                {
                    build_counter( c, start + val, exp + 1 );
                }
            }

            m_count.emplace_back( c.begin(), c.end() );
            c.pop_back();
        }
    }

    inline void add_leading_zero_entries( void )
    {
        const size_t max_length = m_exp + 1;
        count_container inserts;

        for( const auto& entry : m_count )
        {
            // Make a copy of this entry, add leading zeros and append it
            // to the inserts vector
            for( int32_t i = 1; i <= ( max_length - entry.size() ); ++i )
            {
                std::vector<int32_t> new_entry;
                for( int32_t j = 0; j < i; ++j )
                {
                    new_entry.emplace_back( 0 );
                }
                new_entry.insert( new_entry.end(), entry.begin(), entry.end() );

                inserts.emplace_back( std::move( new_entry ) );
            }
        }

        m_count.insert( m_count.end(), inserts.begin(), inserts.end() );
    }

    inline void remove_short_entries( void )
    {
        const size_t expected_length = m_exp + 1;

        count_container::iterator pos = m_count.begin();
        while( m_count.end() != pos )
        {
            if( (*pos).size() != expected_length )
            {
                pos = m_count.erase( pos );
            }
            else
            {
                ++pos;
            }
        }
    }

    inline void fixup_counter( void )
    {
        if( INCLUDE_LEADING_ZEROS == m_count_type ||
            ONLY_LEADING_ZEROS == m_count_type )
        {
            add_leading_zero_entries();
        }

        if( ONLY_LEADING_ZEROS == m_count_type )
        {
            remove_short_entries();
        }
    }

    int32_t m_base;
    int32_t m_exp;
    COUNT_TYPE m_count_type;

    count_container m_count;
};