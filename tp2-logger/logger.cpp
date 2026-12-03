#include "logger.hpp"

#include <stdexcept>

logger::logger()
{
    this->src = "";
    this->outputFile = nullptr;
}

logger::~logger()
{
    if (this->outputFile != nullptr)
    {
        std::fclose(this->outputFile);
    }
}

std::string logger::type_to_string(TYPE type) const
{
    switch (type)
    {
        case SILENT:
            return "";

        case INFO:
            return "[INFO] ";

        case WARNING:
            return "[WARNING] ";

        case ERROR:
            return "[ERROR] ";
    }

    return "";
}

void logger::set_src(const std::string &src)
{
    if (this->outputFile != nullptr)
    {
        std::fclose(this->outputFile);
        this->outputFile = nullptr;
    }

    this->src = src;

    if (src == "cmd")
    {
        return;
    }

    this->outputFile = std::fopen(src.c_str(), "a");

    if (this->outputFile == nullptr)
    {
        throw std::runtime_error("impossible d'ouvrir le fichier de log");
    }
}

void logger::log(const std::string &msg, TYPE type)
{
    std::string message = type_to_string(type) + msg;

    this->history.push(message);

    if (this->history.size() > 1000)
    {
        this->history.rem_first();
    }

    if (this->src == "cmd")
    {
        std::fprintf(stdout, "%s", message.c_str());
    }
    else if (this->outputFile != nullptr)
    {
        std::fprintf(this->outputFile, "%s", message.c_str());
        std::fflush(this->outputFile);
    }
}

void logger::print_history() const
{
    this->history.print_file();
}
