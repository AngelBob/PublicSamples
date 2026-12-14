#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <list>
#include <map>
#include <vector>

enum class walk_direction
{
    WALK_EAST = 0,
    WALK_SOUTH,
    WALK_WEST,
    WALK_NORTH,
    WALK_END
};

walk_direction& operator++( walk_direction &d )
{
    d = static_cast<walk_direction>( static_cast<int>( d ) + 1 );
    if( d > walk_direction::WALK_END )
    {
        d = walk_direction::WALK_EAST;
    }

    return d;
}

walk_direction& operator- ( walk_direction &d, const int i )
{
    int res = static_cast<int>( d );
    res -= i;
    res %= ( static_cast<int>( walk_direction::WALK_END ) + 1 );

    if( res >= 0 )
    {
        d = static_cast<walk_direction>( res );
    }
    else
    {
        int end = static_cast<int>( walk_direction::WALK_END ) + 1;
        d = static_cast<walk_direction>( end + res );
    }

    return d;
}

class GridBuilder
{

    using Grid = std::vector<std::vector<int32_t>>;

    GridBuilder() = delete;

public:
    GridBuilder( const std::map<int32_t, std::list<int32_t>>& node_map )
    {
        // The grid is square, so find the size of the edges.
        double dim = std::sqrt( node_map.size() );
        m_dimension = static_cast<size_t>( dim );

        m_grid.reserve( m_dimension );
        for( size_t idx = 0; idx < m_dimension; ++idx )
        {
            std::vector<int32_t> row;
            row.reserve( m_dimension );
            for( size_t col = 0; col < m_dimension; ++col )
            {
                row.emplace_back( -1 );
            }
            m_grid.emplace_back( std::move( row ) );
        }

        build_grid( node_map );
    }

    int32_t get_central_node( void )
    {
        size_t middle = ( m_dimension / 2 ); // zero-based indices.

        return m_grid[ middle ][ middle ];
    }

    private:
    inline void get_nodes_with_link_size(
        const std::map<int32_t, std::list<int32_t>>& node_map,
        const size_t link_size,
        const size_t max_nodes,
        std::list<int32_t>& container
    )
    {
        for( const auto& [ id, links ] : node_map )
        {
            if( link_size == links.size() )
            {
                container.emplace_back( id );
            }

            if( max_nodes <= container.size() )
            {
                break;
            }
        }
    }

    inline void get_corners(
        const std::map<int32_t, std::list<int32_t>>& node_map
    )
    {
        get_nodes_with_link_size( node_map, 2, 4, m_corners );
    }

    inline void get_edges(
        const std::map<int32_t, std::list<int32_t>>& node_map
    )
    {
        size_t max_edge_nodes = 4 * ( m_dimension - 1 ); // Includes corners!
        get_nodes_with_link_size( node_map, 3, max_edge_nodes, m_edge_nodes );
    }

    inline void get_interior(
        const std::map<int32_t, std::list<int32_t>>& node_map
    )
    {
        size_t max_interior_nodes = ( m_dimension - 2 ) * ( m_dimension - 2 );
        get_nodes_with_link_size( node_map, 4, max_interior_nodes, m_interior_nodes );
    }

    inline void walk_edges(
        const std::map<int32_t, std::list<int32_t>>& node_map
    )
    {
        // Starting at the corner node, find the next edge node, find that
        // node in the edge list, then find the only connection from that edge
        // that leads to the next edge in the chain. When the next corner is
        // hit, recurse for the next edge walk.
        size_t start_row = 0;
        size_t start_col = 0;
        walk_direction walk = walk_direction::WALK_EAST;

        int32_t next_id = m_grid[ start_row ][ start_col ];
        while( !m_edge_nodes.empty() )
        {
            for( const auto& id : node_map.at( next_id ) )
            {
                std::list<int32_t>::iterator pos =
                    std::find( m_edge_nodes.begin(), m_edge_nodes.end(), id );

                if( next_id != id && m_edge_nodes.end() != pos )
                {
                    next_id = id;
                    m_edge_nodes.erase( pos );
                    break;
                }
            }

            switch( walk )
            {
                case walk_direction::WALK_EAST:
                    m_grid[ start_row ][ ++start_col ] = next_id;
                    break;
                case walk_direction::WALK_SOUTH:
                    m_grid[ ++start_row ][ start_col ] = next_id;
                    break;
                case walk_direction::WALK_WEST:
                    m_grid[ start_row ][ --start_col ] = next_id;
                    break;
                case walk_direction::WALK_NORTH:
                    m_grid[ --start_row ][ start_col ] = next_id;
                    break;
            }

            if( 2 == node_map.at( next_id ).size() )
            {
                // Found the next corner, move to the next walk.
                ++walk;
                if( walk_direction::WALK_END == walk )
                {
                    return;
                }
            }
        }
    }

    inline void fill_interior(
        const std::map<int32_t, std::list<int32_t>>& node_map
    )
    {
        // With the edge fully filled in, start at the top left most interior
        // grid location and find the node id that goes there. To find the node
        // id, look at the grid positions above and to the left, those two
        // nodes will have exactly two common node ids, only one of them will
        // be present in the interior node list.
        for( size_t row = 1; row <= m_dimension - 2; ++row )
        {
            size_t row_above = row - 1;
            for( size_t col = 1; col <= m_dimension - 2; ++col )
            {
                size_t col_left = col - 1;
                size_t id_above = m_grid[ row_above ][ col ];
                size_t id_left  = m_grid[ row ][ col_left ];

                std::vector<int32_t> common;
                std::set_intersection( node_map.at( id_above ).begin(), node_map.at( id_above ).end(),
                                       node_map.at( id_left ).begin(), node_map.at( id_left ).end(),
                                       std::back_inserter( common ) );

                for( const auto& id : common )
                {
                    std::list<int32_t>::iterator pos =
                        std::find( m_interior_nodes.begin(), m_interior_nodes.end(), id );
                    if( m_interior_nodes.end() != pos )
                    {
                        m_grid[ row ][ col ] = id;
                        m_interior_nodes.erase( pos );
                        break;
                    }
                }
            }
        }
    }

    inline void build_edges(
        const std::map<int32_t, std::list<int32_t>>& node_map
    )
    {
        // Add the remaining corner nodes to the edge piece list as well.
        m_edge_nodes.insert( m_edge_nodes.end(), m_corners.begin(), m_corners.end() );
        get_edges( node_map );


        // Start walking from the upper left across the top to find the
        // upper right corner, the continue clockwise around the square.
        walk_edges( node_map );
    }

    inline void build_interior(
        const std::map<int32_t, std::list<int32_t>>& node_map
    )
    {
        get_interior( node_map );

        fill_interior( node_map );
    }

    inline void build_grid(
        const std::map<int32_t, std::list<int32_t>>& node_map
    )
    {
        // Get the corners.
        // Corner nodes have exactly two connections.
        get_corners( node_map );

        // Pick a random corner and assign to the upper left.
        m_grid[ 0 ][ 0 ] = m_corners.front();
        m_corners.pop_front();

        // Build the edges.
        // Edges have exactly three connections.
        build_edges( node_map );

        // Fill in the grid.
        // Interior nodes have exactly four connections.
        build_interior( node_map );
    }

    size_t m_dimension;
    std::list<int32_t> m_corners;
    std::list<int32_t> m_edge_nodes;
    std::list<int32_t> m_interior_nodes;

    Grid m_grid;
};