#ifndef CAFEMOI_CSV_H
#define CAFEMOI_CSV_H

#include <filesystem>
#include <map>
#include <vector>

class data_file
{
public:

    data_file();

    void load_from_file(const std::filesystem::path& path);

    bool load_success();

    const std::string& error_message();

    const std::string& get_string(const std::string& key);

    const int& get_int(const std::string& key);

private:

    bool m_has_error;

    std::string m_error_message;

    std::map<std::string, std::string> m_string_map;
    std::map<std::string, int> m_int_map;

    void error(const std::string &error_message);

    void initialize_data_file(std::ifstream& f);

    std::vector<std::string> split(const std::string& s, char delimiter);

    std::string str_without_quotes(const std::string& s);

};

#endif