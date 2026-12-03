#include "logger.hpp"

int main()
{
    logger l;

    l.set_src("cmd");

    l.log("test\n", SILENT);
    l.log("programme lance\n", INFO);
    l.log("attention\n", WARNING);
    l.log("ca a explose\n", ERROR);

    return 0;
}
