#pragma once
#include <string>
#include <cstdint>
class Base64
{
public:
    static void Encode(const std::string& input, std::string& output)
    {
        const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        output.clear();
        std::uint8_t take = 6, carry = 0;
        for (const char n : input)
        {
            output += chars.at(static_cast<std::uint8_t>(n & (0xFF << (8 - take))) >> (8 - take) | ((carry << take) & 0x3F));
            carry = n & (0xFF >> take);
            take -= 2;
            if (take == 0)
            {
                output += chars.at(carry);
                take = 6;
            }
        }
        if (take != 6)
            output += chars.at(carry << take);
        if (take == 4)
            output += "==";
        else if (take == 2)
            output += '=';
    }
    static void Decode(const std::string& input, std::string& output)
    {
        const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        output.clear();
        std::uint8_t buff = 0, skip = 0, i;
        for (const char n : input)
        {
            for (i = 0; i < chars.size(); i++)
                if (n == chars.at(i))
                    break;
            if (n == '=')
                i = 0;
            if (skip)
            {
                buff |= (i >> (6 - skip));
                if (!(n == '=' && buff == '\0'))
                    output += buff;
                buff = 0;
                if (skip == 6)
                {
                    skip = 0;
                    continue;
                }
            }
            skip += 2;
            buff |= (i & 0x3F) << skip;
        }
    }
};