#include "main.h"
int main(int argc, char **argv)
{
    return TestCuda(argc, argv);
    return TestMath(argc, argv);
    return TestGSockets(argc, argv);
    return TestHttpServer(argc, argv);
}
