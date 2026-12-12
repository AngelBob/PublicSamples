#pragma once

template<typename T>
class permutationanator
{
    using perm_container = std::vector<std::vector<T>>;

public:
    permutationanator()
    {
    };

    void init(
        const std::vector<T>& items,
        size_t n,
        size_t m
    )
    {
        m_permutations.clear();
        if( n > m || m > items.size() )
            return;
        std::vector<T> p = items;
        build_permutations( p, 0, n, m );
    }

    typename perm_container::iterator begin ( void )
    {
        return m_permutations.begin();
    }

    typename perm_container::iterator end( void )
    {
        return m_permutations.end();
    }

private:
    void build_permutations(
        std::vector<T>& p,
        size_t i,
        size_t n,
        size_t m
    )
    {
        if( i >= n )
        {
            m_permutations.emplace_back( p.begin(), p.begin() + i );
        }

        if( i == m )
        {
            return;
        }

        for( size_t j = i; j < p.size(); ++j )
        {
            std::swap( p[ i ], p[ j ] );
            build_permutations( p, i + 1, n, m );
            std::swap( p[ i ], p[ j ] );
        }
    }

    perm_container m_permutations;
};