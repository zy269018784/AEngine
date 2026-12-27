#include <iostream>
#include <GMultiMedia/GRemuxer.h>
int Remux(int argc, char **argv)
{
    const char *src_filename = argv[1];
    int stream_index = 0;

    GRemuxer *Remuxer = new GRemuxer();
    printf("debug 1\n");
    Remuxer->OpenInput(src_filename, NULL, NULL);

    Remuxer->Init();

    delete Remuxer;
    return 0;
}