#include "data_file.h"
#include <fstream>
#include <iostream>
#include <sstream>

data_file::data_file()
    : m_has_error(false)
{
}

void data_file::load_from_file(const std::filesystem::path& path)
{
    // Load file from system
    // If error, set error to true, and update message.
    std::ifstream f;
    f.open(path, std::ios::out);

    if (!f.is_open())
    {
        error("[ data_file::load_from_file() ] Failed to open file!");
        return;
    }

    // Parse file
    // If error, set error to true, and update message.
    initialize_data_file(f);


    // Store data in key-values.
    // If error, set error to true, and update message.

    // Set has_error to false, if successfull.
}


bool data_file::load_success()
{
    return !m_has_error;
}

const std::string& data_file::error_message()
{
    return m_error_message;
}

void data_file::error(const std::string& error_message)
{
    m_has_error = true;
    m_error_message = error_message;
}

void data_file::initialize_data_file(std::ifstream& f)
{
    if (!f.is_open()) return;

    std::string line;
    int line_nr = 0;
    while (getline(f, line))
    {
        ++line_nr;
        const char& first_char = line[0];
        if (first_char == '#')
        {
            // Comment
            continue;
        }

        auto key_value_vec = split(line, '=');
        if (key_value_vec.size() != 2)
        {
            error("[ data_file::initialize_data_file() ] Syntax error, there can only be one equal sign per line!");
            break;
        }

        const std::string& key = key_value_vec[0];
        const std::string& value = key_value_vec[1];

        if (value[0] == '"')
        {
            m_string_map[key] = str_without_quotes(value);
        } else if (std::isdigit(value[0]))
        {
            m_int_map[key] = std::stoi(value);
        } else
        {
            error("[ data_file::initialize_data_file() ] Unknown data type at line " + std::to_string(line_nr) + "\n");
        }

    }

    f.close();
}

std::vector<std::string> data_file::split(const std::string& s, char delimiter)
{
    std::vector<std::string> str_vec;
    std::stringstream ss(s);
    std::string temp;
    while (getline(ss, temp, delimiter))
    {
        str_vec.push_back(temp);
    }

    return str_vec;
}

std::string data_file::str_without_quotes(const std::string& s)
{
    std::string new_str;

    // Assumes that quotes is in the beginning and the end of the given string.
    for (unsigned int i = 1; i < s.length() - 1; i++)
    {
        new_str += s[i];
    }

    return new_str;
}

const std::string& data_file::get_string(const std::string& key)
{
    if (m_string_map.find(key) == m_string_map.end())
    {
        error("[ data_file::get_string() ] Unknown key '" + key + "'.");
        throw;
    }
    return m_string_map[key];
}

const int& data_file::get_int(const std::string& key)
{
    if (m_int_map.find(key) == m_int_map.end())
    {
        error("[ data_file::get_int() ] Unknown key '" + key + "'.");
        throw;
    }
    return m_int_map[key];
}
