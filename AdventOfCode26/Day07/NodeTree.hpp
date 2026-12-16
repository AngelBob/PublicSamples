#include<cstdint>
#include<cstdlib>
#include<map>
#include<string>
#include<utility>
#include<vector>

class Node
{

    Node() = delete;

public:
    typedef enum _node_op
    {
        OP_OFFSET = 0,
        OP_MIDDLE,
        OP_POSITION
    } node_op;

    Node( const std::pair<int32_t, int32_t>& pos )
    {
        set_position( pos );
    }

    Node( const std::vector<std::string>& rel_nodes )
    {
        m_ref_nodes.insert( m_ref_nodes.end(), rel_nodes.begin(), rel_nodes.end() );
        m_op = OP_MIDDLE;
    }

    Node( const std::vector<std::string>& rel_nodes,
          const std::pair<int32_t, int32_t>& offset )
    {
        m_position = offset;
        m_ref_nodes.insert( m_ref_nodes.end(), rel_nodes.begin(), rel_nodes.end() );
        m_op = OP_OFFSET;
    }

    inline node_op get_op( void ) const
    {
        return m_op;
    }

    inline const std::vector<std::string>& get_ref_nodes( void ) const
    {
        return m_ref_nodes;
    }

    inline std::tuple<bool, int32_t, int32_t> get_position( void ) const
    {
        return std::make_tuple( m_have_pos, m_position.first, m_position.second );
    }

    inline void set_position( const std::pair<int32_t, int32_t>& pos )
    {
        m_position = pos;
        m_have_pos = true;
        m_op = OP_POSITION;
    }

private:
    std::pair<int32_t, int32_t> m_position{ 0, 0 };
    std::vector<std::string> m_ref_nodes;
    node_op m_op;
    bool m_have_pos{ false };
};

enum class parse_stage
{
    PS_NODE_BEGIN = 0,
    PS_NODE_NAME = PS_NODE_BEGIN,
    PS_NODE_IS,
    PS_NODE_OP,
    PS_NODE_AT,
    PS_NODE_OFFSET,
    PS_NODE_REL_NODES_1,
    PS_NODE_REL_NODES_2,
    PS_NODE_END
};

parse_stage& operator++ (parse_stage& ps )
{
    ps = static_cast<parse_stage>( static_cast<int>( ps ) + 1 );
    if( ps > parse_stage::PS_NODE_END )
    {
        ps = parse_stage::PS_NODE_BEGIN;
    }

    return ps;
}

class NodeTree
{
public:

    NodeTree()
    {
    }

    inline void insert_node( const std::string& node_descriptor )
    {
        parse_position_ref( node_descriptor );
    }

    void get_node_location( const std::string& name, std::pair<int32_t, int32_t>& pos )
    {
        const Node& node = m_nodes.at( name );
        std::tuple<bool, int32_t, int32_t> valid_pos = node.get_position();

        if( std::get<0>( valid_pos ) )
        {
            pos.first  += std::get<1>( valid_pos );
            pos.second += std::get<2>( valid_pos );
        }
        else if( Node::OP_OFFSET == node.get_op() )
        {
            pos.first  += std::get<1>( valid_pos );
            pos.second += std::get<2>( valid_pos );
            get_node_location( node.get_ref_nodes().front(), pos );
        }
        else if( Node::OP_MIDDLE == node.get_op() )
        {
            std::pair<int32_t, int32_t> pos_a( 0, 0 );
            get_node_location( node.get_ref_nodes().front(), pos_a );

            std::pair<int32_t, int32_t> pos_b( 0, 0 );
            get_node_location( node.get_ref_nodes().back(), pos_b );

            pos.first  += ( ( pos_a.first  + pos_b.first  ) / 2 );
            pos.second += ( ( pos_a.second + pos_b.second ) / 2 );
        }
    }

private:
    inline void parse_position_ref( const std::string& ref )
    {
        size_t last_pos = 0;
        size_t pos = ref.find( ' ', 0 );

        std::string node_name;
        std::pair<int32_t, int32_t> pos_or_offset( 0, 0 );
        std::vector<std::string> rel_nodes;

        parse_stage stage = parse_stage::PS_NODE_NAME;
        bool do_advance = true;
        while( stage != parse_stage::PS_NODE_END )
        {
            std::string data = ref.substr( last_pos, pos - last_pos );
            switch( stage )
            {
            case parse_stage::PS_NODE_NAME:
                node_name = data;
                stage = parse_stage::PS_NODE_IS;
                break;
            case parse_stage::PS_NODE_IS:
                if( "is" == data )
                {
                    stage = parse_stage::PS_NODE_OP;
                }
                else
                {
                    stage = parse_stage::PS_NODE_END;
                }
                do_advance = true;
                break;
            case parse_stage::PS_NODE_OP:
                if( "at" == data )
                {
                    stage = parse_stage::PS_NODE_AT;
                    do_advance = true;
                }
                else if( "between" == data )
                {
                    stage = parse_stage::PS_NODE_REL_NODES_2;
                    do_advance = true;
                }
                else
                {
                    stage = parse_stage::PS_NODE_OFFSET;
                    do_advance = false;
                }
                break;
            case parse_stage::PS_NODE_AT:
                {
                    size_t comma_pos = data.find( ',', 0 );
                    if( data.npos != comma_pos )
                    {
                        pos_or_offset = std::make_pair(
                            std::atoi( data.substr( 0, comma_pos ).data() ),
                            std::atoi( data.substr( comma_pos + 1 ).data() ) );
                    }

                    stage = parse_stage::PS_NODE_END;
                    do_advance = false;
                }
                break;
            case parse_stage::PS_NODE_OFFSET:
                {
                    size_t comma_pos = data.find( ',', 0 );
                    if( data.npos != comma_pos )
                    {
                        pos_or_offset = std::make_pair(
                            std::atoi( data.substr( 0, comma_pos ).data() ),
                            std::atoi( data.substr( comma_pos + 1 ).data() ) );
                    }

                    stage = parse_stage::PS_NODE_REL_NODES_1;
                    do_advance = true;
                }
                break;
            case parse_stage::PS_NODE_REL_NODES_1:
                {
                    if( "from" != data )
                    {
                        rel_nodes.emplace_back( data );
                        stage = parse_stage::PS_NODE_END;
                        do_advance = false;
                    }
                    else
                    {
                        do_advance = true;
                    }
                }
                break;
            case parse_stage::PS_NODE_REL_NODES_2:
                {
                    if( "and" != data )
                    {
                        rel_nodes.emplace_back( data );
                    }

                    if( 2 == rel_nodes.size() )
                    {
                        stage = parse_stage::PS_NODE_END;
                        do_advance = false;
                    }
                    else
                    {
                        do_advance = true;
                    }
                }
                break;
            }

            if( do_advance )
            {
                last_pos = pos + 1;
                pos = ref.find( ' ', last_pos );
            }
        };

        if( 2 == rel_nodes.size() )
        {
            Node node_between( rel_nodes );
            m_nodes.emplace( node_name, std::move( node_between ) );
        }
        else if( 1 == rel_nodes.size() )
        {
            Node node_with_offset( rel_nodes, pos_or_offset );
            m_nodes.emplace( node_name, std::move( node_with_offset ) );
        }
        else
        {
            Node node_at( pos_or_offset );
            m_nodes.emplace( node_name, node_at );
        }
    }

    std::map<std::string, Node> m_nodes;
};