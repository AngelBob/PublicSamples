#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

class Corners
{
    // Only three corners since the fourth corner is the current tree.
    using CornersArray = std::array<std::pair<int16_t, int16_t>, 3>;

    Corners() = delete;

public:
    Corners( const int16_t row, const int16_t col, const int16_t max )
        : m_row( row )
        , m_col( col )
        , m_max( max )
    {
        build_squares();
    }

    std::vector<CornersArray>::iterator begin()
    {
        return m_corners.begin();
    }

    std::vector<CornersArray>::iterator end()
    {
        return m_corners.end();
    }

private:

    void build_squares()
    {
        int16_t offset_base = std::max( m_col, m_row );

        // Calculate the other 3 corners of each possible square with the given
        // tree as the top-left corner.
        for( int16_t offset = 1; offset_base + offset < m_max; ++offset )
        {
            int16_t bl_row  = m_row + offset;
            int16_t bl_col  = m_col;

            int16_t br_row = m_row + offset;
            int16_t br_col = m_col + offset;

            int16_t tr_row = m_row;
            int16_t tr_col = m_col + offset;

            CornersArray corners = { {
                { bl_row, bl_col },
                { br_row, br_col },
                { tr_row, tr_col } } };
            m_corners.emplace_back( corners );
        }
    }

    int16_t m_row;
    int16_t m_col;
    int16_t m_max;

    std::vector<CornersArray> m_corners;
};

class Tree
{
    Tree() = delete;

public:
    Tree( const int16_t row, const int16_t col,
          const std::vector<std::string>& map )
        : m_map( map )
        , m_row( row )
        , m_col( col )
        , m_max( 0 ) /* Square map guaranteed by caller. */
        , m_squares( 0 )
    {
        m_max = static_cast<int16_t>( m_map.size() );

        count_squares();
    }

    size_t get_count() const
    {
        return m_squares;
    }

private:
    bool inline is_tree( const int16_t row, const int16_t col ) const
    {
        return ( m_map[ row ][ col ] == '#' );
    }

    void count_squares()
    {
        // Create all possible squares with the current tree as the top-left corner.
        Corners corners( m_row, m_col, m_max );

        for( const auto& corner_set : corners )
        {
            // Count the square if the other three corners are trees.
            if( is_tree( corner_set[ 0 ].first, corner_set[ 0 ].second ) &&
                is_tree( corner_set[ 1 ].first, corner_set[ 1 ].second ) &&
                is_tree( corner_set[ 2 ].first, corner_set[ 2 ].second )
            )
            {
                ++m_squares;
            }
        }
    }

    const std::vector<std::string>& m_map;
    int16_t m_row;
    int16_t m_col;
    int16_t m_max;

    size_t m_squares;
};