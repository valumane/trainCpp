#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <cstdio>
#include <string>

#include "file/file.hpp"

enum TYPE
{
    SILENT,
    INFO,
    WARNING,
    ERROR
};

class logger
{
private:
    std::string src;
    FILE *outputFile;
    file history;

    std::string type_to_string(TYPE type) const;

public:
    logger();
    ~logger();

    logger(const logger &) = delete;
    logger &operator=(const logger &) = delete;

    void set_src(const std::string &src);
    void log(const std::string &msg, TYPE type);
    void print_history() const;
};

#endif
