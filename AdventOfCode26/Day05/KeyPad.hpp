#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <list>
#include <map>
#include <string>
#include <vector>

class Button
{
    Button() = delete;

public:
    Button( const std::string& button )
        : m_init_value( 0 )
        , m_final_value( 0 )
        , m_op ( '+' )
    {
        // The button text may consist of:
        // a single number:
        //     append the number to the current value.
        // a multiply or divide op followed by a number
        //     execute the multiplication or division on the current value.
        // two numbers separated by '->':
        //     convert all instances of the first number to the second.
        // 'oct' string:
        //     convert the current value to it's octal representation.
        // 'bksp' string:
        //     remove the right-most digit from the current value.

        if( button == "oct" )
        {
            m_op = '8';
            return;
        }
        else if( button == "bksp" )
        {
            m_op = '-';
            return;
        }
        else if( button.find( "->") != button.npos )
        {
            m_op = '>';
            m_init_value = std::atoi( button.c_str() );
            m_final_value = std::atoi( button.c_str() + 3 );
            return;
        }

        switch( button[ 0 ] )
        {
        case '*':
        case '/':
            m_op = button[ 0 ];
            m_final_value = std::atoi( button.c_str() + 1 );
            break;

        default:
            // This should just be a digit
            m_final_value = std::atoi( button.c_str() );
            break;
        }
    }

    int64_t do_op( const int64_t cur_value )
    {
        int64_t new_value = cur_value;
        switch( m_op )
        {
        case '+':
            // Append case: multiply by 10 and add value.
            new_value *= 10;
            new_value += m_final_value;
            break;
        case '-':
            // Removal case: integer divide by 10.
            new_value /= 10;
            break;

            case '*':
            // Multiplication case.
            new_value *= m_final_value;
            break;

        case '/':
            // Division case: divide by final value.
            new_value /= m_final_value;
            break;

        case '8':
            // Convert to octal.
            new_value = convert_to_octal( new_value );
            break;

        case '>':
            // Convert instances to another value.
            new_value = modify_instances( new_value );
            break;
        }

        return new_value;
    }

private:
    inline int32_t get_max_exponent( const int64_t& value, const int32_t base )
    {
        int32_t exp = 1;
        while( value >= std::pow( base, exp ) )
        {
            ++exp;
        }
        --exp;

        return exp;
    }

    inline int64_t convert_to_octal( const int64_t& value )
    {
        int32_t exp = get_max_exponent( value, 8 );
        int64_t converted_value = 0;
        int64_t next_val = value;
        while( exp >= 0 )
        {
            int32_t divisor = std::pow( 8, exp );
            int64_t result = next_val / divisor;
            next_val = next_val % divisor;

            converted_value = ( converted_value * 10 ) + result;

            --exp;
        }

        return converted_value;
    }

    inline int64_t modify_instances( const int64_t& value )
    {
        int32_t exp = get_max_exponent( value, 10 );
        int64_t converted_value = 0;
        int64_t next_val = value;
        while( exp >= 0 )
        {
            int32_t divisor = std::pow( 10, exp );
            int64_t result = next_val / divisor;
            next_val = next_val % divisor;

            converted_value *= 10;
            if( result != m_init_value )
            {
                converted_value += result;
            }
            else
            {
                converted_value += m_final_value;
            }

            --exp;
        }

        return converted_value;
    }

    int8_t m_init_value;
    int8_t m_final_value;

    char   m_op;
};

template<size_t op_limit, bool is_max_presses = true>
class KeyPad
{
    KeyPad() = delete;

public:
    KeyPad( const std::string& buttons )
    {
        parse_buttons( buttons );

        execute_button_presses();
    }

    int64_t get_sum( void ) const
    {
        int64_t sum = 0;
        for( const auto& [ val, b ] : m_values )
        {
            sum += val;
        }

        return sum;
    }

private:
    void parse_buttons( const std::string& buttons )
    {
        // Split the string into buttons. Buttons are delineated by square
        // brackets: [...].
        // Send the contents of the brackets to the Button constructor for
        // further handling.
        std::string button_val;
        bool in_button = false;
        for( const auto& c : buttons )
        {
            // State machine:
            // '[' begins a button
            // ']' ends a button
            // Any character outside of a button is ignored
            // Any character inside a button is passed to the Button ctor.
            switch( c )
            {
            case '[':
                in_button = true;
                break;

            case ']':
                in_button = false;
                m_buttons.emplace_back( Button( button_val ) );
                button_val.clear();
                break;

            default:
                if( in_button )
                {
                    button_val += c;
                }
                break;
            }
        }
    }

    void execute_button_presses( void )
    {
        std::list<std::pair<int64_t, size_t>> queue;
        queue.emplace_back( std::make_pair<int64_t, size_t>( 0, 0 ) );
        m_values.emplace( 0, true );

        size_t press = 1;
        int64_t max_value = std::numeric_limits<int64_t>::max();
        if constexpr ( !is_max_presses )
        {
            max_value = std::pow( 10, op_limit );
        }

        while( !queue.empty() )
        {
            std::pair<int64_t, size_t> current = queue.front();
            if( current.second < op_limit || !is_max_presses )
            {
                // Calculate and store the final value (keep only unique entries).
                // And move to the next button permutation.
                for( auto& button : m_buttons )
                {
                    // Reset the keypad value at each attempt.
                    int64_t keypad_value = current.first;

                    keypad_value = button.do_op( keypad_value );
                    if( !m_values.contains( keypad_value ) &&
                        keypad_value < max_value )
                    {
                        m_values.emplace( keypad_value, true );
                        queue.emplace_back( keypad_value, current.second + 1 );
                    }
                }
            }

            queue.pop_front();
        }
    }

    std::vector<Button> m_buttons;
    std::map<int64_t, bool> m_values;
};